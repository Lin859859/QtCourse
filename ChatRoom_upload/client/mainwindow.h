#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // 第2部分补全槽函数实现，此处先声明原型
    void onLoginClicked();      // 登录聊天室
    void onSendClicked();       // 发送消息
    void onQuitClicked();       // 退出聊天室

private:
    Ui::MainWindow *ui;

    // 界面切换：登录页 / 聊天页
    void showLoginPage();
    void showChatPage();
};

#endif // MAINWINDOW_H
