#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QMap>
#include <QJsonObject>

class QTcpServer;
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

    void startServer();   // 启动监听（按钮与测试共用同一入口）

private slots:
    // —— 界面按钮槽 ——
    void onStartStopClicked();   // 启动 / 停止服务器

    // —— 网络事件槽 ——
    void onNewConnection();      // 有新客户端接入
    void onSocketReadyRead();    // 某个客户端发来数据
    void onSocketDisconnected();  // 某个客户端断开
    void onSocketErrorOccurred();// 某个客户端网络错误

private:
    Ui::MainWindow *ui;
    QTcpServer *m_server = nullptr;       // 监听套接字
    QList<QTcpSocket*> m_clients;         // 已接入的客户端连接
    QMap<QTcpSocket*, QString> m_nicks;  // 套接字 -> 登录昵称
    static const quint16 Port = 8888;     // 监听端口

    // 辅助：根据信号发送者取出对应的客户端套接字
    QTcpSocket *senderSocket() const;

    // 辅助：向日志区追加带时间戳的日志
    void appendLog(const QString &text);

    // 组装并写出一条 JSON 报文（type 为报文类型，fields 为附加字段）
    void sendJson(QTcpSocket *socket, const QString &type,
                  const QJsonObject &fields = QJsonObject());

    // 把一条报文广播给除 sender 外的所有在线客户端；sender 为空则广播给全部
    void broadcast(const QJsonObject &message, QTcpSocket *sender = nullptr);

    // 向指定客户端推送当前在线昵称列表（userlist 报文）
    void sendUserList(QTcpSocket *socket);

    // 收集当前所有在线昵称
    QStringList currentNickList() const;
};

#endif // MAINWINDOW_H
