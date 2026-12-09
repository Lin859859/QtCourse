#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 界面按钮信号槽
    connect(ui->btnLogin, &QPushButton::clicked, this, &MainWindow::onLoginClicked);
    connect(ui->btnSend,  &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(ui->btnQuit, &QPushButton::clicked, this, &MainWindow::onQuitClicked);

    // 第2部分：网络事件槽原型先接好（m_socket 在第4部分创建后再连具体信号）
    // 此处先保证槽函数已实现、可被信号触发调试。

    // 启动先显示登录页
    showLoginPage();
    appendLog("客户端界面已就绪，等待登录…");
}

MainWindow::~MainWindow()
{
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

void MainWindow::onLoginClicked()
{
    QString ip = ui->editIp->text().trimmed();
    QString nick = ui->editNick->text().trimmed();

    appendLog(QString("点击登录：服务器 %1，昵称 %2").arg(ip, nick));

    if (nick.isEmpty()) {
        appendLog("提示：昵称不能为空");
        QMessageBox::warning(this, "提示", "请输入昵称");
        return;
    }

    // 第4部分：此处创建 QTcpSocket 并 connectToHost(ip, 8888)
    // 第2部分先切换到聊天页占位，验证登录槽与界面切换正常
    showChatPage();
    appendLog("已进入聊天室界面（网络连接将在第4部分实现）");
}

void MainWindow::onSendClicked()
{
    QString text = ui->editMsg->text().trimmed();
    if (text.isEmpty()) {
        appendLog("提示：消息内容为空，未发送");
        return;
    }
    appendLog(QString("点击发送：%1").arg(text));
    // 第4部分：m_socket->write(...) 把消息发给服务器
    ui->editMsg->clear();
}

void MainWindow::onQuitClicked()
{
    appendLog("点击退出：返回登录页");
    // 第7部分：断开 socket 连接、清理在线状态
    showLoginPage();
}

void MainWindow::onConnected()
{
    appendLog("调试：onConnected() —— 已与服务器建立连接");
}

void MainWindow::onDisconnected()
{
    appendLog("调试：onDisconnected() —— 与服务器断开连接");
}

void MainWindow::onReadyRead()
{
    // 第4部分：读取 m_socket 全部字节并交给 JSON 解析（第5、6部分）
    appendLog("调试：onReadyRead() —— 收到服务器数据");
}

void MainWindow::onErrorOccurred()
{
    // 第4部分：根据 m_socket->error() 给出连接失败/断线提示
    appendLog("调试：onErrorOccurred() —— 网络发生错误");
}
