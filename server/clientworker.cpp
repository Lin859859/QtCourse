#include "clientworker.h"

#include <QTcpSocket>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QThread>
#include <QPointer>

ClientWorker::ClientWorker(QTcpSocket *socket, QObject *parent)
    : QObject(parent), m_socket(socket)
{
    // socketDescriptor 在 nextPendingConnection() 时已经分配好，
    // 这里把 socket 与 worker 一起 moveToThread，由工作线程自己的事件循环处理 readyRead。
    if (m_socket) {
        m_id = m_socket->socketDescriptor();
    }
}

void ClientWorker::init()
{
    if (!m_socket) {
        return;
    }
    // socket 现在处于本工作线程，可以设置父子关系，由 worker 统一析构
    m_socket->setParent(this);

    connect(m_socket, &QTcpSocket::readyRead,
            this, &ClientWorker::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected,
            this, &ClientWorker::onDisconnected);
    connect(m_socket,
            static_cast<void (QTcpSocket::*)(QAbstractSocket::SocketError)>(&QTcpSocket::error),
            this, &ClientWorker::onErrorOccurred);

    emit ready(m_id, QString("%1:%2")
               .arg(m_socket->peerAddress().toString())
               .arg(m_socket->peerPort()));
}

void ClientWorker::onReadyRead()
{
    if (!m_socket) {
        return;
    }
    m_buffer += m_socket->readAll();
    drainBuffer();
}

// 逐个取出完整的 JSON 对象：以 '{' 开始，按大括号配对（跳过字符串内的括号）
// 解决 TCP 半包 / 粘包问题；不完整的部分留在 m_buffer 中等待下次 readyRead。
void ClientWorker::drainBuffer()
{
    while (true) {
        int start = m_buffer.indexOf('{');
        if (start < 0) {
            m_buffer.clear();       // 全是垃圾数据，丢弃
            return;
        }
        if (start > 0) {
            m_buffer.remove(0, start);
        }

        int depth = 0;
        bool inString = false;
        bool escaped = false;
        int end = -1;

        for (int i = 0; i < m_buffer.size(); ++i) {
            const char c = m_buffer.at(i);
            if (inString) {
                if (escaped) {
                    escaped = false;
                } else if (c == '\\') {
                    escaped = true;
                } else if (c == '"') {
                    inString = false;
                }
                continue;
            }
            if (c == '"') {
                inString = true;
            } else if (c == '{') {
                ++depth;
            } else if (c == '}') {
                --depth;
                if (depth == 0) {
                    end = i;
                    break;
                }
            }
        }

        if (end < 0) {
            return;  // 报文尚未收完整
        }

        QByteArray packet = m_buffer.left(end + 1);
        m_buffer.remove(0, end + 1);

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(packet, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            emit badPacket(m_id, QString::fromUtf8(packet).left(200));
            continue;
        }
        emit dataReceived(m_id, doc.object());
    }
}

void ClientWorker::onDisconnected()
{
    if (m_reported) {
        return;
    }
    m_reported = true;
    emit clientGone(m_id, QString("客户端断开（%1:%2）")
                    .arg(m_socket ? m_socket->peerAddress().toString() : QString("?"))
                    .arg(m_socket ? m_socket->peerPort() : 0));
    if (QThread *th = thread()) {
        th->quit();
    }
}

void ClientWorker::onErrorOccurred()
{
    // 网络错误不直接删除 socket：disconnected 信号会紧随其后统一清理，
    // 这里只把错误原因记入日志，避免服务器崩溃。
    if (!m_reported && m_socket) {
        emit badPacket(m_id, QString("网络错误：%1").arg(m_socket->errorString()));
    }
}

void ClientWorker::sendData(const QByteArray &data)
{
    // 主线程只排队数据，真正的 write 永远在 socket 所属的工作线程里执行
    if (m_socket && m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->write(data);
        m_socket->flush();
    }
}

void ClientWorker::shutdown()
{
    if (m_reported) {
        return;
    }
    m_reported = true;
    emit clientGone(m_id, "服务器停止，连接已关闭");
    if (m_socket) {
        m_socket->disconnectFromHost();
        m_socket->close();
    }
    if (QThread *th = thread()) {
        th->quit();
    }
}
