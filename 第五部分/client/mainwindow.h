#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QJsonObject>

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

    // —— 网络事件槽 ——
    void onConnected();         // 与服务器连接成功
    void onDisconnected();       // 与服务器断开
    void onReadyRead();          // 收到服务器数据
    void onErrorOccurred();      // 连接/网络错误提示

private:
    Ui::MainWindow *ui;
    QTcpSocket *m_socket = nullptr;   // 与服务器之间的套接字
    QString m_nick;                  // 本客户端登录昵称
    quint16 m_port = 8888;           // 服务器端口

    // 界面切换：登录页 / 聊天页
    void showLoginPage();
    void showChatPage();

    // 向聊天记录区追加一条消息（昵称：内容）
    void appendMessage(const QString &nick, const QString &text);
    // 辅助调试：向聊天记录区追加带时间戳的日志
    void appendLog(const QString &text);

    // 组装并发送一条 JSON 报文（type 为报文类型，fields 为附加字段）
    void sendJson(const QString &type, const QJsonObject &fields = QJsonObject());
};

#endif // MAINWINDOW_H
