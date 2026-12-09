#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 界面按钮信号槽
    connect(ui->btnLogin, &QPushButton::clicked, this, &MainWindow::onLoginClicked);
    connect(ui->btnSend,  &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(ui->btnQuit, &QPushButton::clicked, this, &MainWindow::onQuitClicked);

    // 启动先显示登录页
    showLoginPage();
    appendLog("客户端界面已就绪，等待登录…");
}

MainWindow::~MainWindow()
{
    if (m_socket) {
        m_socket->disconnectFromHost();
        m_socket->deleteLater();
    }
    delete ui;
}

void MainWindow::showLoginPage()
{
    ui->stackedWidget->setCurrentWidget(ui->pageLogin);
    this->resize(560, 420);
}

void MainWindow::showChatPage()
{
    ui->stackedWidget->setCurrentWidget(ui->pageChat);
    this->resize(860, 560);
}

void MainWindow::appendLog(const QString &text)
{
    // 带时间戳的辅助调试日志，统一输出到聊天记录区
    QString stamp = QDateTime::currentDateTime().toString("HH:mm:ss");
    ui->textChat->append(QString("[%1] %2").arg(stamp, text));
}

void MainWindow::appendMessage(const QString &nick, const QString &text)
{
    // 聊天记录按「昵称：内容」显示，与报告参考界面一致
    ui->textChat->append(QString("%1：%2").arg(nick, text));
}

void MainWindow::sendJson(const QString &type, const QJsonObject &fields)
{
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        appendLog("提示：尚未连接服务器，消息未发送");
        return;
    }

    QJsonObject obj = fields;
    obj["type"] = type;
    QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact);
    m_socket->write(data);
    m_socket->flush();
}

void MainWindow::onLoginClicked()
{
    QString ip = ui->editIp->text().trimmed();
    QString nick = ui->editNick->text().trimmed();

    if (nick.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入昵称");
        return;
    }
    if (ip.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入服务器 IP 地址");
        return;
    }

    m_nick = nick;

    // 重复登录时先断开旧连接
    if (m_socket) {
        m_socket->disconnectFromHost();
        m_socket->deleteLater();
        m_socket = nullptr;
    }

    // 创建套接字并绑定网络事件信号
    m_socket = new QTcpSocket(this);
    connect(m_socket, &QTcpSocket::connected,    this, &MainWindow::onConnected);
    connect(m_socket, &QTcpSocket::disconnected,  this, &MainWindow::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead,    this, &MainWindow::onReadyRead);
    connect(m_socket, &QAbstractSocket::errorOccurred, this, &MainWindow::onErrorOccurred);

    appendLog(QString("正在连接服务器 %1:%2 …").arg(ip).arg(m_port));
    m_socket->connectToHost(QHostAddress(ip), m_port);
}

void MainWindow::onConnected()
{
    appendLog("已连接到服务器");
    // 连接建立后向服务器上报登录昵称（login 报文）
    QJsonObject fields;
    fields["text"] = m_nick;
    sendJson("login", fields);
    showChatPage();
}

void MainWindow::onSendClicked()
{
    QString text = ui->editMsg->text().trimmed();
    if (text.isEmpty()) {
        appendLog("提示：消息内容为空，未发送");
        return;
    }

    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        QMessageBox::warning(this, "提示", "尚未连接服务器，请先登录");
        return;
    }

    // 发送聊天报文，带上自己的昵称与内容
    QJsonObject fields;
    fields["sender"] = m_nick;
    fields["text"] = text;
    sendJson("message", fields);

    ui->editMsg->clear();
    ui->editMsg->setFocus();
}

void MainWindow::onQuitClicked()
{
    if (m_socket) {
        m_socket->disconnectFromHost();
    }
    showLoginPage();
}

void MainWindow::onReadyRead()
{
    // 第4部分：先读取服务器回传的原始文本并显示；JSON 解析在第5、6部分完善
    if (!m_socket) {
        return;
    }
    QByteArray data = m_socket->readAll();
    if (data.isEmpty()) {
        return;
    }
    appendLog(QString("收到服务器数据：%1").arg(QString::fromUtf8(data)));
}

void MainWindow::onDisconnected()
{
    appendLog("与服务器断开连接");
    showLoginPage();
}

void MainWindow::onErrorOccurred()
{
    if (!m_socket) {
        return;
    }
    QString err = m_socket->errorString();
    appendLog(QString("网络错误：%1").arg(err));
    QMessageBox::warning(this, "连接失败", QString("无法连接服务器：%1").arg(err));
}
