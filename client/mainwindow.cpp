#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QMessageBox>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonObject>
#include <QJsonArray>
#include <QtNetwork>

namespace {
// 从缓冲区中取出一个完整 JSON 对象（兼容半包 / 粘包 / 尾部换行）
bool takeOneJson(QByteArray &buffer, QJsonObject *out)
{
    int start = buffer.indexOf('{');
    if (start < 0) {
        buffer.clear();
        return false;
    }
    if (start > 0) {
        buffer.remove(0, start);
    }

    int depth = 0;
    bool inString = false;
    bool escaped = false;
    int end = -1;
    for (int i = 0; i < buffer.size(); ++i) {
        const char c = buffer.at(i);
        if (inString) {
            if (escaped) {
                escaped = false;
            } else if (c == '\\') {
                escaped = true;
            } else if (c == '"') {
                inString = false;
            }
            continue;
        }
        if (c == '"') {
            inString = true;
        } else if (c == '{') {
            ++depth;
        } else if (c == '}') {
            if (--depth == 0) {
                end = i;
                break;
            }
        }
    }
    if (end < 0) {
        return false;   // 还没收完整，等下一次 readyRead
    }

    QByteArray packet = buffer.left(end + 1);
    buffer.remove(0, end + 1);
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(packet, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        return false;
    }
    *out = doc.object();
    return true;
}
} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->btnLogin, &QPushButton::clicked, this, &MainWindow::onLoginClicked);
    connect(ui->btnSend,  &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(ui->btnQuit,  &QPushButton::clicked, this, &MainWindow::onQuitClicked);
    connect(ui->editMsg,  &QLineEdit::returnPressed, this, &MainWindow::onReturnPressed);

    showLoginPage();
}

void MainWindow::autoLogin(const QString &ip, const QString &nick)
{
    ui->editIp->setText(ip);
    ui->editNick->setText(nick);
    onLoginClicked();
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
    resize(560, 420);
}

void MainWindow::showChatPage()
{
    ui->stackedWidget->setCurrentWidget(ui->pageChat);
    resize(880, 560);
}

void MainWindow::appendMessage(const QString &nick, const QString &text)
{
    ui->textChat->append(QString("%1 : %2").arg(nick, text));
}

void MainWindow::appendSystem(const QString &text)
{
    // 系统提示带时间戳，且明确以 [系统] 开头，不会和聊天消息混淆
    ui->textChat->append(QString("[%1] [系统] %2")
                         .arg(QDateTime::currentDateTime().toString("HH:mm:ss"), text));
}

void MainWindow::appendLog(const QString &text)
{
    ui->statusbar->showMessage(text);
}

void MainWindow::refreshUserList(const QStringList &names)
{
    // 保留已显示的用户：把服务器下发的名单合并进本地集合，而不是整表覆盖。
    // 这样像老师示例那样，linye、王五先后顺序登录时两边都会留在列表里。
    for (const QString &name : names) {
        if (name.isEmpty() || name == m_nick) {
            continue;   // 自己单独用带 * 的形式显示
        }
        if (!m_users.contains(name)) {
            m_users.append(name);
        }
    }
    repaintUserList();
}

void MainWindow::repaintUserList()
{
    ui->listUsers->clear();
    // 自己排在最前并带 *（与老师示例 wliu* / wliu1 一致）
    if (!m_nick.isEmpty()) {
        ui->listUsers->addItem(m_nick + "*");
    }
    for (const QString &name : m_users) {
        ui->listUsers->addItem(name);
    }
}

void MainWindow::addUser(const QString &nick)
{
    if (nick.isEmpty() || nick == m_nick) {
        return;
    }
    if (!m_users.contains(nick)) {
        m_users.append(nick);
    }
    repaintUserList();
}

void MainWindow::removeUser(const QString &nick)
{
    if (m_users.contains(nick)) {
        m_users.removeAll(nick);
        repaintUserList();
    }
}

void MainWindow::sendJson(const QString &type, const QJsonObject &fields)
{
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        appendLog("尚未连接服务器，消息未发送");
        return;
    }
    QJsonObject obj = fields;
    obj["type"] = type;
    QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact) + '\n';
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

    // 切换身份登录时，把原先的自己保留为普通成员，避免被"刷新掉"
    if (!m_nick.isEmpty() && !m_users.contains(m_nick)) {
        m_users.append(m_nick);
    }
    m_nick = nick;
    m_warned = false;
    m_manualQuit = false;

    if (m_socket) {
        m_socket->disconnectFromHost();
        m_socket->deleteLater();
        m_socket = nullptr;
    }
    m_recvBuffer.clear();
    refreshUserList(QStringList());

    m_socket = new QTcpSocket(this);
    connect(m_socket, &QTcpSocket::connected, this, &MainWindow::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &MainWindow::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &MainWindow::onReadyRead);
    connect(m_socket, &QAbstractSocket::errorOccurred, this, &MainWindow::onErrorOccurred);

    appendLog(QString("正在连接服务器 %1:%2 …").arg(ip).arg(m_port));
    m_socket->connectToHost(QHostAddress(ip), m_port);
}

void MainWindow::onConnected()
{
    appendLog("已连接到服务器");
    QJsonObject fields;
    fields["text"] = m_nick;
    sendJson("login", fields);
    showChatPage();
    appendSystem(QString("已以「%1」身份进入聊天室").arg(m_nick));
}

void MainWindow::onSendClicked()
{
    QString text = ui->editMsg->text().trimmed();
    if (text.isEmpty()) {
        appendLog("消息内容为空，未发送");
        return;
    }
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        QMessageBox::warning(this, "提示", "尚未连接服务器，请先登录");
        return;
    }

    // 界面只保留广播发送，聊天记录统一显示自己的昵称（不显示“我”）
    QJsonObject fields;
    fields["sender"] = m_nick;
    fields["text"] = text;
    sendJson("message", fields);
    appendMessage(m_nick, text);
    ui->editMsg->clear();
    ui->editMsg->setFocus();
}

void MainWindow::onReturnPressed()
{
    onSendClicked();
}

void MainWindow::onQuitClicked()
{
    m_manualQuit = true;
    QJsonObject fields;
    fields["sender"] = m_nick;
    sendJson("quit", fields);
    if (m_socket) {
        m_socket->disconnectFromHost();
    }
    refreshUserList(QStringList());
    showLoginPage();
}

void MainWindow::handleJson(const QJsonObject &obj)
{
    QString type = obj.value("type").toString();

    if (type == "message") {
        appendMessage(obj.value("sender").toString(), obj.value("text").toString());

    } else if (type == "whisper") {
        appendMessage(QString("[私聊] %1").arg(obj.value("sender").toString()),
                      obj.value("text").toString());

    } else if (type == "system") {
        appendSystem(obj.value("text").toString());

    } else if (type == "loginok") {
        // 服务器可能给重名用户改名，以服务器分配的结果为准
        QString assigned = obj.value("text").toString();
        if (!assigned.isEmpty() && assigned != m_nick) {
            appendSystem(QString("昵称已被占用，服务器自动改为「%1」").arg(assigned));
            m_nick = assigned;
        }

    } else if (type == "userlist") {
        QStringList names;
        for (const QJsonValue &v : obj.value("userlist").toArray()) {
            names << v.toString();
        }
        refreshUserList(names);

    } else if (type == "newuser") {
        addUser(obj.value("username").toString());

    } else if (type == "offline") {
        removeUser(obj.value("username").toString());
    }
}

void MainWindow::onReadyRead()
{
    if (!m_socket) {
        return;
    }
    m_recvBuffer += m_socket->readAll();
    QJsonObject obj;
    while (takeOneJson(m_recvBuffer, &obj)) {
        handleJson(obj);
        obj = QJsonObject();
    }
}

void MainWindow::onDisconnected()
{
    appendLog("与服务器断开连接");
    if (!m_manualQuit) {
        appendSystem("服务器已断开连接，请重新登录（可修改 IP 后重连）");
        if (!m_warned) {
            m_warned = true;
            QMessageBox::information(this, "连接已断开",
                                     "与服务器的连接已断开，请重新登录。");
        }
    }
    refreshUserList(QStringList());
    showLoginPage();
}

void MainWindow::onErrorOccurred()
{
    if (!m_socket) {
        return;
    }
    QString err = m_socket->errorString();
    appendLog(QString("网络错误：%1").arg(err));
    if (!m_warned) {
        m_warned = true;
        QMessageBox::warning(this, "连接异常",
                             QString("网络连接异常：%1\n请确认服务器已启动，然后重新登录。").arg(err));
    }
}
