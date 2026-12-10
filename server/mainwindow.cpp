#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "clientworker.h"
#include "logwriter.h"

#include <QDateTime>
#include <QMetaType>
#include <QHostAddress>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonArray>
#include <QStringList>
#include <QTcpSocket>
#include <QTcpServer>
#include <QThread>
#include <QPushButton>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_clientSlots(MaxClients)
{
    ui->setupUi(this);
    // 跨线程 queued 信号的参数类型必须先注册，否则信号会被 Qt 静默丢弃
    qRegisterMetaType<qintptr>("qintptr");
    qRegisterMetaType<QJsonObject>("QJsonObject");
    connect(ui->btnStartStop, &QPushButton::clicked, this, &MainWindow::onStartStopClicked);
    updateStatusLabels();
    appendLog("服务器界面已就绪，等待启动…日志同步写入 server.log");
}

MainWindow::~MainWindow()
{
    stopServer();
    delete ui;
}

// ——————————————————— 共享状态与日志 ———————————————————

void MainWindow::registerClient(qintptr id, const ClientEntry &entry)
{
    QMutexLocker locker(&m_stateMutex);
    m_clients.insert(id, entry);
}

void MainWindow::unregisterClient(qintptr id, ClientEntry *removed)
{
    QMutexLocker locker(&m_stateMutex);
    if (m_clients.contains(id)) {
        ClientEntry entry = m_clients.value(id);
        entry.active = false;
        if (removed) {
            *removed = entry;
        }
        m_clients.remove(id);
    }
}

QStringList MainWindow::currentNickList() const
{
    QMutexLocker locker(&m_stateMutex);
    QStringList names;
    for (auto it = m_clients.constBegin(); it != m_clients.constEnd(); ++it) {
        if (!it.value().nick.isEmpty()) {
            names << it.value().nick;
        }
    }
    names.sort(Qt::CaseInsensitive);
    return names;
}

void MainWindow::appendLog(const QString &text)
{
    QString line = QString("[%1] %2")
            .arg(QDateTime::currentDateTime().toString("HH:mm:ss"), text);
    ui->textLog->append(line);
    // QRunnable 丢进线程池写文件，日志落盘不阻塞界面与网络线程
    m_logPool.start(new LogWriter(line));
}

void MainWindow::updateStatusLabels()
{
    bool running = m_server && m_server->isListening();
    ui->btnStartStop->setText(running ? "停止服务器" : "启动服务器");
    if (ui->labelStatus) {
        ui->labelStatus->setText(running ? "状态：运行中（端口 8888）" : "状态：未启动");
        ui->labelStatus->setStyleSheet(running ? "color:#208020;font-weight:bold;"
                                               : "color:#999999;font-weight:bold;");
    }
    if (ui->labelOnline) {
        QMutexLocker locker(&m_stateMutex);
        ui->labelOnline->setText(QString("在线客户端：%1 / %2")
                                 .arg(m_clients.size()).arg(MaxClients));
    }
}

// ——————————————————— 报文发送（跨线程安全） ———————————————————

void MainWindow::sendJson(qintptr id, const QString &type, const QJsonObject &fields)
{
    QPointer<ClientWorker> worker;
    QString nick;
    {
        QMutexLocker locker(&m_stateMutex);
        if (!m_clients.contains(id)) {
            return;
        }
        ClientEntry entry = m_clients.value(id);
        worker = entry.worker;
        nick = entry.nick;
    }
    if (!worker) {
        return;   // 该连接的工作线程已销毁
    }

    QJsonObject obj = fields;
    obj["type"] = type;
    QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact) + '\n';

    // 与老师示例一致：记录每个下发目标的昵称和完整报文
    appendLog(QString("Sending to %1 - %2")
              .arg(nick.isEmpty() ? QString::number(id) : nick,
                   QString::fromUtf8(data.trimmed())));

    // 只把数据排队给工作线程，真正的 write 在 socket 所属线程执行。
    // QPointer 保证对象销毁后自动置空，不会因为异常断线产生悬空指针。
    QMetaObject::invokeMethod(worker.data(), "sendData", Qt::QueuedConnection,
                              Q_ARG(QByteArray, data));
}

void MainWindow::broadcast(const QJsonObject &message, qintptr exceptId)
{
    appendLog("broadcast received");
    QList<qintptr> ids;
    {
        QMutexLocker locker(&m_stateMutex);
        ids = m_clients.keys();
    }
    for (qintptr id : ids) {
        if (id != exceptId) {
            sendJson(id, message.value("type").toString(), message);
        }
    }
}

void MainWindow::sendUserListToAll()
{
    QJsonObject fields;
    fields["type"] = "userlist";
    fields["userlist"] = QJsonArray::fromStringList(currentNickList());
    broadcast(fields, -2); // -2 不可能等于任何 socketDescriptor，即不排除任何人
}

// ——————————————————— 服务器生命周期 ———————————————————

void MainWindow::startServer()
{
    if (m_server && m_server->isListening()) {
        return;
    }
    if (!m_server) {
        m_server = new QTcpServer(this);
        connect(m_server, &QTcpServer::newConnection, this, [this]() {
            while (m_server->hasPendingConnections()) {
                QTcpSocket *socket = m_server->nextPendingConnection();

                // QSemaphore 限制并发工作线程数量；超限的连接给提示后立即关闭，
                // 不让异常流量把服务器拖垮。
                if (m_stopping || !m_clientSlots.tryAcquire()) {
                    appendLog(QString("并发连接已达上限（%1），拒绝新连接 %2:%3")
                              .arg(MaxClients)
                              .arg(socket->peerAddress().toString())
                              .arg(socket->peerPort()));
                    socket->disconnectFromHost();
                    socket->deleteLater();
                    continue;
                }

                qintptr id = socket->socketDescriptor();
                socket->setParent(nullptr);   // moveToThread 要求对象没有父对象

                QThread *thread = new QThread(this);
                ClientWorker *worker = new ClientWorker(socket);
                worker->moveToThread(thread);
                socket->moveToThread(thread);

                // 跨线程信号一律用队列连接，槽在主线程执行
                connect(thread, &QThread::started, worker, &ClientWorker::init);
                connect(worker, &ClientWorker::ready, this, &MainWindow::onClientReady);
                connect(worker, &ClientWorker::dataReceived, this, &MainWindow::onClientData);
                connect(worker, &ClientWorker::clientGone, this, &MainWindow::onClientGone);
                connect(worker, &ClientWorker::badPacket, this, &MainWindow::onBadPacket);
                connect(thread, &QThread::finished, this, &MainWindow::onWorkerFinished);
                connect(thread, &QThread::finished, worker, &QObject::deleteLater);
                connect(thread, &QThread::finished, thread, &QObject::deleteLater);

                ClientEntry entry;
                entry.worker = worker;
                entry.thread = thread;
                registerClient(id, entry);
                thread->start();
            }
        });
    }

    if (!m_server->listen(QHostAddress::Any, Port)) {
        appendLog(QString("启动失败：%1").arg(m_server->errorString()));
        QMessageBox::critical(this, "错误", "服务器启动失败：" + m_server->errorString());
        return;
    }

    updateStatusLabels();
    appendLog(QString("服务器已启动，监听端口 %1（%2）")
              .arg(Port).arg(m_server->serverAddress().toString()));
}

void MainWindow::stopServer()
{
    if (m_stopping) {
        return;
    }
    m_stopping = true;

    if (m_server) {
        m_server->close();
    }

    // 通知每个工作线程自行关闭 socket 并退出；不直接 delete 线程对象
    QHash<qintptr, ClientEntry> snapshot;
    {
        QMutexLocker locker(&m_stateMutex);
        snapshot = m_clients;
    }
    for (auto it = snapshot.constBegin(); it != snapshot.constEnd(); ++it) {
        if (it.value().worker) {
            QMetaObject::invokeMethod(it.value().worker, "shutdown", Qt::QueuedConnection);
        }
        if (it.value().thread) {
            it.value().thread->quit();
        }
    }
    for (auto it = snapshot.constBegin(); it != snapshot.constEnd(); ++it) {
        if (it.value().thread) {
            it.value().thread->wait(2000);
        }
    }

    {
        QMutexLocker locker(&m_stateMutex);
        m_clients.clear();
        // 工作线程若因异常未及时退出，这里把剩余名额归还，保证可重复启动
        int used = m_clientSlots.available();
        if (used < MaxClients) {
            m_clientSlots.release(MaxClients - used);
        }
    }

    m_stopping = false;
    updateStatusLabels();
    appendLog("服务器已停止，所有客户端连接已断开，工作线程已回收");
}

void MainWindow::onStartStopClicked()
{
    if (m_server && m_server->isListening()) {
        stopServer();
    } else {
        startServer();
    }
}

// ——————————————————— 工作线程送回主线程的事件 ———————————————————

void MainWindow::onClientReady(qintptr id, const QString &peer)
{
    appendLog("新的用户连接上了");
    appendLog(QString("连接来自：%1（工作线程 id=0x%2）")
              .arg(peer).arg(id, 0, 16));
    updateStatusLabels();
}

void MainWindow::onClientData(qintptr id, const QJsonObject &obj)
{
    appendLog(QString("JSON received %1")
              .arg(QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Indented))));

    QString type = obj.value("type").toString();

    if (type == "login") {
        QString nick = obj.value("text").toString().trimmed();
        if (nick.isEmpty()) {
            nick = QString("用户%1").arg(id);
        }

        // 昵称去重，避免两个客户端用同一昵称时用户列表互相覆盖
        QString finalNick = nick;
        int suffix = 2;
        while (currentNickList().contains(finalNick, Qt::CaseInsensitive)) {
            finalNick = QString("%1_%2").arg(nick).arg(suffix++);
        }
        {
            QMutexLocker locker(&m_stateMutex);
            if (m_clients.contains(id)) {
                m_clients[id].nick = finalNick;
            }
        }

        QJsonObject ack;
        ack["text"] = finalNick;
        sendJson(id, "loginok", ack);

        appendLog(QString("用户「%1」登录").arg(finalNick));

        QJsonObject newUser;
        newUser["type"] = "newuser";
        newUser["username"] = finalNick;
        broadcast(newUser, id);      // 老成员收到 newuser
        sendUserListToAll();         // 所有人重新拿一份权威列表
        updateStatusLabels();

    } else if (type == "message") {
        QString sender = obj.value("sender").toString().trimmed();
        QString text = obj.value("text").toString().trimmed();
        if (text.isEmpty()) {
            return;
        }
        if (sender.isEmpty()) {
            QMutexLocker locker(&m_stateMutex);
            sender = m_clients.value(id).nick;
        }
        appendLog(QString("「%1」说：%2").arg(sender, text));

        QJsonObject msg;
        msg["type"] = "message";
        msg["sender"] = sender;
        msg["text"] = text;
        broadcast(msg, id);          // 排除发送者，客户端本地回显，避免重复

    } else if (type == "whisper") {
        QString to = obj.value("to").toString().trimmed();
        QString text = obj.value("text").toString().trimmed();
        QString sender;
        {
            QMutexLocker locker(&m_stateMutex);
            sender = m_clients.value(id).nick;
        }
        qintptr targetId = -1;
        {
            QMutexLocker locker(&m_stateMutex);
            for (auto it = m_clients.constBegin(); it != m_clients.constEnd(); ++it) {
                if (it.value().nick == to) {
                    targetId = it.key();
                    break;
                }
            }
        }
        if (targetId >= 0) {
            QJsonObject msg;
            msg["type"] = "whisper";
            msg["sender"] = sender;
            msg["to"] = to;
            msg["text"] = text;
            sendJson(targetId, "whisper", msg);
            appendLog(QString("私聊「%1」→「%2」：%3").arg(sender, to, text));
        } else {
            QJsonObject sys;
            sys["text"] = QString("用户「%1」不在线，私聊未送达").arg(to);
            sendJson(id, "system", sys);
            appendLog(QString("私聊失败：目标「%1」不在线").arg(to));
        }

    } else if (type == "quit") {
        appendLog(QString("用户主动退出：%1").arg(obj.value("sender").toString()));

    } else {
        appendLog(QString("未知报文类型：%1").arg(type));
    }
}

void MainWindow::onClientGone(qintptr id, const QString &reason)
{
    ClientEntry removed;
    unregisterClient(id, &removed);
    if (removed.active) {
        return;   // 表里已经没有该连接，避免重复处理
    }

    QString nick = removed.nick;
    appendLog(nick.isEmpty() ? reason
               : QString("%1（%2）").arg(reason, nick));

    if (!nick.isEmpty()) {
        QJsonObject offline;
        offline["type"] = "offline";
        offline["username"] = nick;
        broadcast(offline, id);
    }
    sendUserListToAll();
    appendLog(QString("当前在线 %1 人").arg(currentNickList().size()));
    updateStatusLabels();
}

void MainWindow::onBadPacket(qintptr id, const QString &raw)
{
    appendLog(QString("客户端 0x%1 报文异常，已忽略：%2")
              .arg(id, 0, 16).arg(raw.left(120)));
}

void MainWindow::onWorkerFinished()
{
    // 工作线程退出即归还信号量名额，保证并发上限长期有效
    if (m_clientSlots.available() < MaxClients) {
        m_clientSlots.release(1);
    }
}
