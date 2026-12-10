#ifndef CLIENTWORKER_H
#define CLIENTWORKER_H

#include <QObject>
#include <QJsonObject>
#include <QByteArray>
#include <QtGlobal>

class QTcpSocket;

// 客户端工作线程中的对象：负责该连接的收包、JSON 分帧与解析。
// 它不直接访问 MainWindow 的共享用户表，所有结果通过信号送回主线程，
// 由主线程统一更新界面和广播，从而避免多线程同时写 UI / 写同一个 socket。
class ClientWorker : public QObject
{
    Q_OBJECT

public:
    explicit ClientWorker(QTcpSocket *socket, QObject *parent = nullptr);

signals:
    void ready(qintptr id, const QString &peer);              // 连接就绪
    void dataReceived(qintptr id, const QJsonObject &obj);     // 收到一条完整 JSON 报文
    void clientGone(qintptr id, const QString &reason);        // 连接断开 / 出错
    void badPacket(qintptr id, const QString &raw);            // 非法报文

public slots:
    void init();       // 由 QThread::started 触发，在工作线程内完成初始化
    void shutdown();   // 服务器停止时由主线程排队调用
    void sendData(const QByteArray &data);  // 在 socket 所属线程内写数据

private slots:
    void onReadyRead();
    void onDisconnected();
    void onErrorOccurred();

private:
    void drainBuffer();

    QTcpSocket *m_socket = nullptr;
    qintptr m_id = 0;
    QByteArray m_buffer;      // 半包 / 粘包缓冲
    bool m_reported = false;  // 避免 disconnected 与 shutdown 重复上报
};

#endif // CLIENTWORKER_H
