#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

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

private slots:
    void on_btnLogin_clicked();
    void on_btnReg_clicked();
    void on_btnDept_clicked();
    void on_btnDoc_clicked();
    void on_btnPat_clicked();
    void on_btnSearch_clicked();
    void on_btnDel_clicked();
    void on_btnBackHome_clicked();
    void on_btnBackPat_clicked();
    void on_btnExitHome_clicked();
    void on_btnExitPat_clicked();

private:
    Ui::MainWindow *ui;
    PatientRepository *repo;

    void loadPatientTable();
};

#endif // MAINWINDOW_H
