#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "patientrepository.h"
#include <QMessageBox>
#include <QHeaderView>
#include <QDate>
#include <QSize>
#include <QIcon>
#include <QRegularExpression>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    applyStyle();

    // 页面索引约定：
    // 0 登录页  1 欢迎主页  2 患者列表  3 编辑患者信息
    ui->stackedWidget->setCurrentIndex(0);

    // 数据访问层（Model）：由仓库统一管理数据库连接与数据操作
    repo = new PatientRepository();
    QString dbErr;
    if(!repo->open(dbErr))
    {
        QMessageBox::warning(this, "数据库连接失败", dbErr);
    }

    // Model/View：把仓库里的数据模型绑定到患者列表视图
    ui->tablePatient->setModel(repo->model());
    ui->tablePatient->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tablePatient->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tablePatient->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 顶部返回 / 退出：自定义 SVG 纯图标按钮，无文字
    QIcon backIcon(":/icons/icons/back.svg");
    QIcon exitIcon(":/icons/icons/exit.svg");

    QList<QPushButton*> backBtns = { ui->btnBackHome, ui->btnBackPat, ui->btnBackEdit };
    for(QPushButton *b : backBtns)
    {
        b->setIcon(backIcon);
        b->setText("");
        b->setFixedSize(36, 36);
        b->setIconSize(QSize(20, 20));
        b->setFlat(true);
        b->setToolTip("返回");
    }
    QList<QPushButton*> exitBtns = { ui->btnExitHome, ui->btnExitPat, ui->btnExitEdit };
    for(QPushButton *b : exitBtns)
    {
        b->setIcon(exitIcon);
        b->setText("");
        b->setFixedSize(36, 36);
        b->setIconSize(QSize(20, 20));
        b->setFlat(true);
        b->setToolTip("退出");
    }
}

MainWindow::~MainWindow()
{
    repo->close();
    delete repo;
    delete ui;
}

// ===================== 全局样式 =====================
void MainWindow::applyStyle()
{
    this->setStyleSheet(R"(
        QMainWindow { background-color:#eeeeee; font-size:19px; }
        QWidget#page_1, QWidget#page_2, QWidget#page_3, QWidget#page_4 { background-color:#eeeeee; }

        QLabel { font-size:19px; color:#000000; }

        QLineEdit, QComboBox, QDateEdit, QDoubleSpinBox {
            border:1px solid #999999;
            padding:5px 7px; font-size:19px; background:#ffffff;
            min-height:30px;
        }

        QPushButton {
            background-color:#d9d9d9; color:#000000;
            border:1px solid #999999;
            padding:7px 20px; font-size:19px; min-width:88px;
        }
        QPushButton:hover { background-color:#cfcfcf; }
        QPushButton:pressed { background-color:#c0c0c0; }

        QPushButton#btnBackHome, QPushButton#btnBackPat, QPushButton#btnBackEdit,
        QPushButton#btnExitHome, QPushButton#btnExitPat, QPushButton#btnExitEdit {
            min-width:0; padding:0; border:1px solid #999999; background-color:#d9d9d9;
        }
        QPushButton#btnBackHome:hover, QPushButton#btnBackPat:hover, QPushButton#btnBackEdit:hover,
        QPushButton#btnExitHome:hover, QPushButton#btnExitPat:hover, QPushButton#btnExitEdit:hover {
            background-color:#cfcfcf;
        }

        QPushButton#btnDept, QPushButton#btnDoc, QPushButton#btnPat {
            background-color:#d9d9d9; color:#000000;
            border:1px solid #999999; font-size:19px; padding:28px 10px;
        }
        QPushButton#btnDept:hover, QPushButton#btnDoc:hover, QPushButton#btnPat:hover {
            background-color:#cfcfcf;
        }

        QTableView {
            border:1px solid #999999;
            gridline-color:#dddddd; background:#ffffff; font-size:19px;
        }
        QTableView::item { padding:4px; }
        QHeaderView::section {
            background-color:#d9d9d9; color:#000000;
            padding:7px; border:1px solid #999999; font-weight:normal; font-size:19px;
        }
    )");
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
        ui->stackedWidget->setCurrentIndex(1); // 跳欢迎主页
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
    ui->stackedWidget->setCurrentIndex(2); // 患者列表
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

void MainWindow::clearEditForm()
{
    ui->leId->clear();
    ui->leName->clear();
    ui->leIdCard->clear();
    ui->comboGender->setCurrentIndex(0);
    ui->dateBirth->setDate(QDate(2000, 1, 1));
    ui->spinHeight->setValue(170.0);
    ui->spinWeight->setValue(60.0);
    ui->lePhone->clear();
    editId.clear();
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

    // 查询无结果时给出明确提示，避免界面空白无反馈
    if(m->rowCount() == 0)
    {
        QMessageBox::information(this, "查询结果", "未找到符合条件的患者记录！");
    }
}

void MainWindow::on_btnAdd_clicked()
{
    clearEditForm();
    ui->stackedWidget->setCurrentIndex(3); // 编辑页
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

void MainWindow::on_btnEdit_clicked()
{
    QModelIndex idx = ui->tablePatient->currentIndex();
    if(!idx.isValid())
    {
        QMessageBox::warning(this, "提示", "请先选中一行患者记录！");
        return;
    }
    int row = idx.row();
    QSqlQueryModel *m = repo->model();
    editId = m->data(m->index(row, 0)).toString();
    ui->leId->setText(m->data(m->index(row, 0)).toString());
    ui->leName->setText(m->data(m->index(row, 1)).toString());
    ui->leIdCard->setText(m->data(m->index(row, 2)).toString());
    ui->comboGender->setCurrentText(m->data(m->index(row, 3)).toString());
    QString birth = m->data(m->index(row, 4)).toString();
    QDate d = QDate::fromString(birth, "yyyy-MM-dd");
    if(d.isValid()) ui->dateBirth->setDate(d);
    ui->spinHeight->setValue(m->data(m->index(row, 5)).toDouble());
    ui->spinWeight->setValue(m->data(m->index(row, 6)).toDouble());
    ui->lePhone->setText(m->data(m->index(row, 7)).toString());
    ui->stackedWidget->setCurrentIndex(3);
}

void MainWindow::on_btnSave_clicked()
{
    QString id     = ui->leId->text().trimmed();
    QString name   = ui->leName->text().trimmed();
    QString idcard = ui->leIdCard->text().trimmed();
    QString gender = ui->comboGender->currentText();
    QString birth  = ui->dateBirth->date().toString("yyyy-MM-dd");
    double h       = ui->spinHeight->value();
    double w       = ui->spinWeight->value();
    QString phone  = ui->lePhone->text().trimmed();

    if(id.isEmpty() || name.isEmpty())
    {
        QMessageBox::warning(this, "提示", "ID 和姓名不能为空！");
        return;
    }

    // 身份证号：18 位（前 17 位数字，最后一位数字或 X/x）；留空不强制
    if(!idcard.isEmpty())
    {
        QRegularExpression idCardRe("^[1-9]\\d{5}(18|19|20)\\d{2}(0[1-9]|1[0-2])(0[1-9]|[12]\\d|3[01])\\d{3}[0-9Xx]$");
        if(!idCardRe.match(idcard).hasMatch())
        {
            QMessageBox::warning(this, "格式错误", "身份证号格式不正确（应为 18 位，如 441900199001019090）！");
            return;
        }
    }

    // 手机号：11 位，1 开头，第二位 3-9；留空不强制
    if(!phone.isEmpty())
    {
        QRegularExpression phoneRe("^1[3-9]\\d{9}$");
        if(!phoneRe.match(phone).hasMatch())
        {
            QMessageBox::warning(this, "格式错误", "手机号格式不正确（应为 11 位大陆手机号，如 13800138000）！");
            return;
        }
    }

    // 出生日期：不能晚于今天，且年份在 1900 年之后
    QDate birthDate = ui->dateBirth->date();
    if(!birthDate.isValid() || birthDate > QDate::currentDate() || birthDate.year() < 1900)
    {
        QMessageBox::warning(this, "格式错误", "出生日期不合法，不能晚于今天，且应在 1900 年之后！");
        return;
    }

    QString err;
    bool ok;
    if(editId.isEmpty())
    {
        ok = repo->add(id, name, idcard, gender, birth, h, w, phone, err);
    }
    else
    {
        ok = repo->update(editId, name, idcard, gender, birth, h, w, phone, err);
    }

    if(ok)
    {
        QMessageBox::information(this, "成功", "保存成功");
        loadPatientTable();
        ui->stackedWidget->setCurrentIndex(2); // 返回列表
    }
    else
    {
        QMessageBox::critical(this, "失败", err);
    }
}

void MainWindow::on_btnCancel_clicked()
{
    clearEditForm();
    ui->stackedWidget->setCurrentIndex(2);
}

// ===================== 顶部返回 / 退出 =====================
void MainWindow::on_btnBackHome_clicked()
{
    ui->stackedWidget->setCurrentIndex(0); // 欢迎主页 -> 登录页
}

void MainWindow::on_btnBackPat_clicked()
{
    ui->stackedWidget->setCurrentIndex(1); // 患者列表 -> 欢迎主页
}

void MainWindow::on_btnBackEdit_clicked()
{
    clearEditForm();
    ui->stackedWidget->setCurrentIndex(2); // 编辑页 -> 患者列表
}

void MainWindow::on_btnExitHome_clicked()
{
    close();
}

void MainWindow::on_btnExitPat_clicked()
{
    close();
}

void MainWindow::on_btnExitEdit_clicked()
{
    close();
}
