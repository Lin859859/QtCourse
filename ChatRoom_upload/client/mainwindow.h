#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QTcpSocket;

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
    // —— 界面按钮槽 ——
    void onLoginClicked();      // 登录聊天室
    void onSendClicked();       // 发送消息
    void onQuitClicked();       // 退出聊天室

    // —— 网络事件槽（第2部分先声明原型并接信号，收发逻辑在第4部分补全）——
    void onConnected();         // 与服务器连接成功
    void onDisconnected();       // 与服务器断开
    void onReadyRead();          // 收到服务器数据
    void onErrorOccurred();      // 连接/网络错误提示

private:
    Ui::MainWindow *ui;
    QTcpSocket *m_socket = nullptr;   // 第4部分创建并连接服务器

    // 界面切换：登录页 / 聊天页
    void showLoginPage();
    void showChatPage();

    // 辅助调试：向聊天记录区追加带时间戳的日志
    void appendLog(const QString &text);
};

#endif // MAINWINDOW_H
