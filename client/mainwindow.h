#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QJsonObject>
#include <QStringList>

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

    void autoLogin(const QString &ip, const QString &nick);  // 自动化测试入口

private slots:
    void onLoginClicked();      // 登录聊天室
    void onSendClicked();       // 发送消息（广播）
    void onQuitClicked();       // 退出聊天室
    void onReturnPressed();     // 回车发送

    void onConnected();         // 与服务器连接成功
    void onDisconnected();      // 与服务器断开
    void onReadyRead();         // 收到服务器数据
    void onErrorOccurred();     // 连接/网络错误提示

private:
    Ui::MainWindow *ui;
    QTcpSocket *m_socket = nullptr;   // 与服务器之间的套接字
    QString m_nick;                  // 本客户端登录昵称
    quint16 m_port = 8888;           // 服务器端口
    QByteArray m_recvBuffer;          // 接收缓冲，处理半包/粘包
    bool m_warned = false;           // 避免一次断线连续弹多个错误框
    bool m_manualQuit = false;       // 区分主动退出与服务器断开
    QStringList m_users;             // 右侧用户列表数据源（纯昵称，星号只在显示时加）

    void showLoginPage();
    void showChatPage();

    void appendMessage(const QString &nick, const QString &text);
    void appendSystem(const QString &text);   // [系统] 提示，和用户消息区分
    void appendLog(const QString &text);      // 状态栏调试信息

    void handleJson(const QJsonObject &obj);

    void refreshUserList(const QStringList &names);  // 合并服务器下发名单（不清空旧成员）
    void repaintUserList();                          // 重绘列表：自己的昵称带 *
    void addUser(const QString &nick);
    void removeUser(const QString &nick);

    void sendJson(const QString &type, const QJsonObject &fields = QJsonObject());
};

#endif // MAINWINDOW_H
