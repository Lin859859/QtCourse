#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QHostAddress>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStringList>
#include <QtNetwork>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->btnStartStop, &QPushButton::clicked, this, &MainWindow::onStartStopClicked);

    appendLog("服务器界面已就绪，等待启动…");
}

MainWindow::~MainWindow()
{
    // 退出时关闭所有客户端连接与监听套接字
    if (m_server) {
        m_server->close();
        m_server->deleteLater();
    }
    qDeleteAll(m_clients);
    delete ui;
}

void MainWindow::appendLog(const QString &text)
{
    QString stamp = QDateTime::currentDateTime().toString("HH:mm:ss");
    ui->textLog->append(QString("[%1] %2").arg(stamp, text));
}

QTcpSocket *MainWindow::senderSocket() const
{
    // 槽函数由某个 socket 的信号触发，sender() 即该套接字对象
    return qobject_cast<QTcpSocket*>(sender());
}

void MainWindow::sendJson(QTcpSocket *socket, const QString &type,
                           const QJsonObject &fields)
{
    if (!socket || socket->state() != QAbstractSocket::ConnectedState) {
        return;
    }
    QJsonObject obj = fields;
    obj["type"] = type;
    QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact);
    socket->write(data);
    socket->flush();
}

QStringList MainWindow::currentNickList() const
{
    return m_nicks.values();
}

void MainWindow::sendUserList(QTcpSocket *socket)
{
    QJsonObject fields;
    fields["userlist"] = QJsonArray::fromStringList(currentNickList());
    sendJson(socket, "userlist", fields);
}

void MainWindow::broadcast(const QJsonObject &message, QTcpSocket *sender)
{
    QByteArray data = QJsonDocument(message).toJson(QJsonDocument::Compact);
    for (QTcpSocket *socket : m_clients) {
        if (socket == sender) {
            continue;   // 不回发给消息来源（sender 为空时广播给全部）
        }
        if (socket->state() == QAbstractSocket::ConnectedState) {
            socket->write(data);
            socket->flush();
        }
    }
}

void MainWindow::startServer()
{
    onStartStopClicked();
}

void MainWindow::onStartStopClicked()
{
    if (ui->btnStartStop->text() == "启动服务器") {
        // 创建 QTcpServer 并开始监听
        if (!m_server) {
            m_server = new QTcpServer(this);
            connect(m_server, &QTcpServer::newConnection,
                    this, &MainWindow::onNewConnection);
        }

        if (!m_server->listen(QHostAddress::Any, Port)) {
            appendLog(QString("启动失败：%1").arg(m_server->errorString()));
            QMessageBox::critical(this, "错误", "服务器启动失败：" + m_server->errorString());
            return;
        }

        ui->btnStartStop->setText("停止服务器");
        appendLog(QString("服务器已启动，监听端口 %1（%2）")
                      .arg(Port).arg(m_server->serverAddress().toString()));
    } else {
        // 停止服务：先断开所有客户端，再关闭监听
        if (m_server) {
            m_server->close();
        }
        for (QTcpSocket *s : m_clients) {
            s->disconnectFromHost();
        }
        m_clients.clear();
        m_nicks.clear();
        ui->btnStartStop->setText("启动服务器");
        appendLog("服务器已停止，所有客户端连接已断开");
    }
}

void MainWindow::onNewConnection()
{
    // 逐个取出新接入的套接字
    while (m_server->hasPendingConnections()) {
        QTcpSocket *socket = m_server->nextPendingConnection();

        // 关联该套接字的读写、断开、错误信号
        connect(socket, &QTcpSocket::readyRead,
                this, &MainWindow::onSocketReadyRead);
        connect(socket, &QTcpSocket::disconnected,
                this, &MainWindow::onSocketDisconnected);
        connect(socket, SIGNAL(errorOccurred(QAbstractSocket::SocketError)),
                this, SLOT(onSocketErrorOccurred()));

        m_clients.append(socket);

        appendLog(QString("新用户连接上了：%1:%2（当前在线 %3 人）")
                      .arg(socket->peerAddress().toString())
                      .arg(socket->peerPort())
                      .arg(m_clients.size()));
    }
}

void MainWindow::onSocketReadyRead()
{
    QTcpSocket *socket = senderSocket();
    if (!socket) {
        return;
    }

    // 读取本次到达的全部字节，按 JSON 报文解析
    QByteArray data = socket->readAll();
    QJsonParseError parseErr;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseErr);
    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        appendLog(QString("收到 %1:%2 无法解析的数据：%3")
                      .arg(socket->peerAddress().toString())
                      .arg(socket->peerPort())
                      .arg(QString::fromUtf8(data)));
        return;
    }

    QJsonObject obj = doc.object();
    QString type = obj.value("type").toString();

    if (type == "login") {
        // 登录：记录昵称，向新客户端推送当前在线列表，并通知其他人有新用户进入
        QString nick = obj.value("text").toString().trimmed();
        if (nick.isEmpty()) {
            nick = QString("用户%1").arg(socket->peerPort());
        }
        m_nicks[socket] = nick;

        appendLog(QString("用户「%1」登录（%2:%3）")
                      .arg(nick)
                      .arg(socket->peerAddress().toString())
                      .arg(socket->peerPort()));

        // 给新客户端一份当前用户列表
        sendUserList(socket);

        // 通知其他客户端：新用户进入（newuser 报文）
        QJsonObject newUser;
        newUser["type"] = "newuser";
        newUser["username"] = nick;
        broadcast(newUser, socket);

    } else if (type == "message") {
        // 聊天：取发送者昵称与内容，广播给其他在线客户端
        QString sender = obj.value("sender").toString().trimmed();
        QString text = obj.value("text").toString().trimmed();
        if (sender.isEmpty()) {
            sender = m_nicks.value(socket, QString("用户%1").arg(socket->peerPort()));
        }

        appendLog(QString("「%1」说：%2").arg(sender, text));

        QJsonObject message;
        message["type"] = "message";
        message["sender"] = sender;
        message["text"] = text;
        broadcast(message, socket);

    } else {
        appendLog(QString("未知报文类型：%1").arg(type));
    }
}

void MainWindow::onSocketDisconnected()
{
    QTcpSocket *socket = senderSocket();
    if (!socket) {
        return;
    }

    QString nick = m_nicks.value(socket, "");
    appendLog(QString("客户端断开：%1:%2%3")
                  .arg(socket->peerAddress().toString())
                  .arg(socket->peerPort())
                  .arg(nick.isEmpty() ? "" : QString("（%1）").arg(nick)));

    m_clients.removeAll(socket);
    m_nicks.remove(socket);

    // 通知其他客户端：该用户已下线，刷新在线列表
    QJsonObject offline;
    offline["type"] = "offline";
    offline["username"] = nick;
    broadcast(offline, socket);

    appendLog(QString("当前在线 %1 人").arg(m_clients.size()));

    socket->deleteLater();
}

void MainWindow::onSocketErrorOccurred()
{
    QTcpSocket *socket = senderSocket();
    if (!socket) {
        return;
    }

    // 记录错误但不让服务器崩溃；异常套接字交由 disconnected 槽清理
    appendLog(QString("连接出错：%1（%2）")
                  .arg(socket->peerAddress().toString())
                  .arg(socket->errorString()));
}
