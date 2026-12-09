#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QHostAddress>
#include <QMessageBox>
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

    // 第3部分：先读取原始字节并打印日志；JSON 解析与广播在第5部分
    QByteArray data = socket->readAll();
    appendLog(QString("收到 %1:%2 原始数据：%3")
                  .arg(socket->peerAddress().toString())
                  .arg(socket->peerPort())
                  .arg(QString::fromUtf8(data)));
}

void MainWindow::onSocketDisconnected()
{
    QTcpSocket *socket = senderSocket();
    if (!socket) {
        return;
    }

    appendLog(QString("客户端断开：%1:%2")
                  .arg(socket->peerAddress().toString())
                  .arg(socket->peerPort()));

    m_clients.removeAll(socket);
    appendLog(QString("当前在线 %3 人").arg(m_clients.size()));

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
