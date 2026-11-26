#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    QString connStr = "DRIVER={MySQL ODBC 26.10 Unicode Driver};SERVER=127.0.0.1;PORT=3306;DATABASE=hospital_db;UID=root;PWD=123456;CHARSET=utf8mb4;";

    db.setDatabaseName(connStr);

    if(db.open())
    {
        qDebug() << "✅ ODBC连接MySQL成功";
    }
    else
    {
        qDebug() << "❌ 失败：" << db.lastError().text();
    }
}

