#include "mainwindow.h"
#include "ui_mainwindow.h"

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
    ui->textLog->append(text);
}

void MainWindow::onStartStopClicked()
{
    // 第3部分：QTcpServer 监听 / 停止；此处仅做界面占位
    if (ui->btnStartStop->text() == "启动服务器") {
        ui->btnStartStop->setText("停止服务器");
        appendLog("服务器已启动（占位，第3部分接入监听）");
    } else {
        ui->btnStartStop->setText("启动服务器");
        appendLog("服务器已停止");
    }
}
