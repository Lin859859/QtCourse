#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDateTime>
#include <QPushButton>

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
    delete ui;
}

void MainWindow::appendLog(const QString &text)
{
    QString stamp = QDateTime::currentDateTime().toString("HH:mm:ss");
    ui->textLog->append(QString("[%1] %2").arg(stamp, text));
}

void MainWindow::onStartStopClicked()
{
    // 第3部分：此处创建 QTcpServer 并 listen(端口) / close()
    // 第2部分先做按钮状态切换与调试日志，验证启动/停止槽正常触发
    if (ui->btnStartStop->text() == "启动服务器") {
        ui->btnStartStop->setText("停止服务器");
        appendLog("点击启动服务器（监听功能将在第3部分实现）");
    } else {
        ui->btnStartStop->setText("启动服务器");
        appendLog("点击停止服务器");
    }
}

void MainWindow::onNewConnection()
{
    // 第3部分：m_server->nextPendingConnection() 取出新套接字，
    // 加入 m_clients 并连接 readyRead / disconnected / error 信号
    appendLog("调试：onNewConnection() —— 有新客户端接入");
}

void MainWindow::onSocketReadyRead()
{
    // 第3、5部分：读取对应套接字数据，交给 JSON 解析与广播
    appendLog("调试：onSocketReadyRead() —— 收到客户端数据");
}

void MainWindow::onSocketDisconnected()
{
    // 第7部分：从 m_clients 移除断开的套接字并清理、更新用户列表
    appendLog("调试：onSocketDisconnected() —— 有客户端断开");
}

void MainWindow::onSocketErrorOccurred()
{
    // 第7部分：记录错误并清理异常套接字，避免服务器崩溃
    appendLog("调试：onSocketErrorOccurred() —— 客户端连接发生错误");
}
