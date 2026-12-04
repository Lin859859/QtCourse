#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "patientrepository.h"
#include <QMessageBox>
#include <QHeaderView>
#include <QSqlQueryModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);

    repo = new PatientRepository();
    QString dbErr;
    if(!repo->open(dbErr))
    {
        QMessageBox::warning(this, "数据库连接失败", dbErr);
    }

    ui->tablePatient->setModel(repo->model());
    ui->tablePatient->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tablePatient->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tablePatient->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

MainWindow::~MainWindow()
{
    repo->close();
    delete repo;
    delete ui;
}

// ===================== 登录 / 注册 =====================
void MainWindow::on_btnLogin_clicked()
{
    QString username = ui->leUser->text().trimmed();
    QString password = ui->lePwd->text().trimmed();

    if(username.isEmpty() || password.isEmpty())
    {
        QMessageBox::warning(this, "提示", "用户名或密码不能为空！");
        return;
    }
    if(!repo->isOpen())
    {
        QMessageBox::warning(this, "错误", "数据库未连接！");
        return;
    }

    if(repo->checkLogin(username, password))
    {
        QMessageBox::information(this, "登录成功", "欢迎进入诊疗测试系统！");
        ui->stackedWidget->setCurrentIndex(1);
    }
    else
    {
        QMessageBox::warning(this, "登录失败", "用户名或者密码错误！");
    }
}

void MainWindow::on_btnReg_clicked()
{
    QString user = ui->leUser->text().trimmed();
    QString pwd  = ui->lePwd->text().trimmed();
    if(user.isEmpty() || pwd.isEmpty())
    {
        QMessageBox::information(this, "提示", "用户名密码不能为空！");
        return;
    }
    if(!repo->isOpen())
    {
        QMessageBox::warning(this, "错误", "数据库未连接！");
        return;
    }
    if(repo->usernameExists(user))
    {
        QMessageBox::warning(this, "注册失败", "该用户名已存在，请更换！");
        return;
    }
    QString err;
    if(repo->registerUser(user, pwd, err))
    {
        QMessageBox::information(this, "注册成功", "账号注册成功，可以登录！");
    }
    else
    {
        QMessageBox::critical(this, "注册失败", err);
    }
}

// ===================== 欢迎页导航 =====================
void MainWindow::on_btnDept_clicked()
{
    QMessageBox::information(this, "提示", "科室管理模块（待开发）");
}

void MainWindow::on_btnDoc_clicked()
{
    QMessageBox::information(this, "提示", "医生管理模块（待开发）");
}

void MainWindow::on_btnPat_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
    loadPatientTable();
}

// ===================== 患者列表（Model/View） =====================
void MainWindow::loadPatientTable()
{
    repo->refreshAll();
    QSqlQueryModel *m = repo->model();
    m->setHeaderData(0, Qt::Horizontal, "ID");
    m->setHeaderData(1, Qt::Horizontal, "姓名");
    m->setHeaderData(2, Qt::Horizontal, "身份证");
    m->setHeaderData(3, Qt::Horizontal, "性别");
    m->setHeaderData(4, Qt::Horizontal, "生日");
    m->setHeaderData(5, Qt::Horizontal, "身高");
    m->setHeaderData(6, Qt::Horizontal, "体重");
    m->setHeaderData(7, Qt::Horizontal, "手机号");
}

void MainWindow::on_btnSearch_clicked()
{
    QString key = ui->leSearch->text().trimmed();
    repo->search(key);

    QSqlQueryModel *m = repo->model();
    m->setHeaderData(0, Qt::Horizontal, "ID");
    m->setHeaderData(1, Qt::Horizontal, "姓名");
    m->setHeaderData(2, Qt::Horizontal, "身份证");
    m->setHeaderData(3, Qt::Horizontal, "性别");
    m->setHeaderData(4, Qt::Horizontal, "生日");
    m->setHeaderData(5, Qt::Horizontal, "身高");
    m->setHeaderData(6, Qt::Horizontal, "体重");
    m->setHeaderData(7, Qt::Horizontal, "手机号");

    if(m->rowCount() == 0)
    {
        QMessageBox::information(this, "查询结果", "未找到符合条件的患者记录！");
    }
}

void MainWindow::on_btnDel_clicked()
{
    QModelIndex idx = ui->tablePatient->currentIndex();
    if(!idx.isValid())
    {
        QMessageBox::warning(this, "提示", "请先选中一行患者记录！");
        return;
    }
    int row = idx.row();
    QSqlQueryModel *m = repo->model();
    QString id   = m->data(m->index(row, 0)).toString();
    QString name = m->data(m->index(row, 1)).toString();

    if(QMessageBox::question(this, "确认删除",
            QString("确定删除患者【%1】吗？此操作不可恢复。").arg(name)) != QMessageBox::Yes)
    {
        return;
    }

    QString err;
    if(repo->remove(id, err))
    {
        QMessageBox::information(this, "成功", "删除成功");
        loadPatientTable();
    }
    else
    {
        QMessageBox::critical(this, "失败", err);
    }
}

// ===================== 返回 / 退出 =====================
void MainWindow::on_btnBackHome_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_btnBackPat_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_btnExitHome_clicked()
{
    close();
}

void MainWindow::on_btnExitPat_clicked()
{
    close();
}
