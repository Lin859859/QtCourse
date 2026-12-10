#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QJsonObject>
#include <QMutex>
#include <QSemaphore>
#include <QThreadPool>
#include <QHash>
#include <QPointer>
#include <QtGlobal>

class QTcpServer;
class QTcpSocket;
class QThread;
class ClientWorker;

namespace Ui {
class MainWindow;
}

// 一条客户端连接的登记信息。socket / worker / thread 的实际归属线程是各自的工作线程，
// 主线程只保存指针用于排队投递写操作和回收，不直接调用它们的读写函数。
struct ClientEntry
{
    QPointer<ClientWorker> worker;   // 对象销毁后自动置空，避免悬空指针
    QPointer<QThread> thread;
    QString nick;
    bool active = true;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void startServer();   // 启动监听（按钮与测试共用同一入口）
    void stopServer();    // 停止监听并回收所有工作线程

private slots:
    void onStartStopClicked();      // 启动 / 停止服务器

    // 来自客户端工作线程（跨线程信号，主线程排队执行）
    void onClientReady(qintptr id, const QString &peer);
    void onClientData(qintptr id, const QJsonObject &obj);
    void onClientGone(qintptr id, const QString &reason);
    void onBadPacket(qintptr id, const QString &raw);
    void onWorkerFinished();        // 释放并发名额

private:
    // 维护客户端共享表，所有访问都加锁
    void registerClient(qintptr id, const ClientEntry &entry);
    void unregisterClient(qintptr id, ClientEntry *removed = nullptr);

    // 辅助日志：界面 + 线程池异步写文件，两份内容完全一致
    void appendLog(const QString &text);

    // 在指定 socket 所属线程内排队写入 JSON 报文
    void sendJson(qintptr id, const QString &type,
                  const QJsonObject &fields = QJsonObject());

    // 广播；exceptId 为排除的客户端（-1 表示广播给全部）
    void broadcast(const QJsonObject &message, qintptr exceptId = -1);

    // 广播当前在线昵称列表（用户列表一致性的唯一权威来源）
    void sendUserListToAll();

    QStringList currentNickList() const;   // 复制昵称列表，调用方自行遍历
    void updateStatusLabels();

private:
    Ui::MainWindow *ui;
    QTcpServer *m_server = nullptr;

    QHash<qintptr, ClientEntry> m_clients;
    mutable QMutex m_stateMutex;
    QSemaphore m_clientSlots;   // 信号量：最多允许 16 个客户端工作线程同时在线
    QThreadPool m_logPool;      // 线程池：异步写日志文件
    bool m_stopping = false;

    static const quint16 Port = 8888;
    static const int MaxClients = 16;
};

#endif // MAINWINDOW_H
