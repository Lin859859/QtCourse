#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
class PatientRepository;
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void applyStyle();

private slots:
    // 登录 / 注册
    void on_btnLogin_clicked();
    void on_btnReg_clicked();

    // 欢迎页导航
    void on_btnDept_clicked();
    void on_btnDoc_clicked();
    void on_btnPat_clicked();

    // 患者管理
    void on_btnSearch_clicked();
    void on_btnAdd_clicked();
    void on_btnDel_clicked();
    void on_btnEdit_clicked();
    void on_btnSave_clicked();
    void on_btnCancel_clicked();

    // 顶部返回 / 退出
    void on_btnBackHome_clicked();
    void on_btnBackPat_clicked();
    void on_btnBackEdit_clicked();
    void on_btnExitHome_clicked();
    void on_btnExitPat_clicked();
    void on_btnExitEdit_clicked();

private:
    Ui::MainWindow *ui;
    PatientRepository *repo;          // 数据访问层（Model）
    QString editId;   // 空表示新增，否则为正在修改的患者 id（字符串主键）

    void loadPatientTable();
    void clearEditForm();
};

#endif // MAINWINDOW_H
