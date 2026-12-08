#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 信号槽连接（第2部分补全槽函数实现）
    connect(ui->btnLogin, &QPushButton::clicked, this, &MainWindow::onLoginClicked);
    connect(ui->btnSend,  &QPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(ui->btnQuit,  &QPushButton::clicked, this, &MainWindow::onQuitClicked);

    // 启动先显示登录页
    showLoginPage();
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

void MainWindow::onLoginClicked()
{
    // 第3、4部分：连接服务器；界面先切换到聊天页占位
    showChatPage();
}

void MainWindow::onSendClicked()
{
    // 第4部分：发送输入框文本
}

void MainWindow::onQuitClicked()
{
    // 第7部分：断开连接并返回登录页
    showLoginPage();
}
