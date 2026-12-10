#ifndef LOGWRITER_H
#define LOGWRITER_H

#include <QRunnable>
#include <QMutex>
#include <QString>
#include <QFile>
#include <QTextStream>

// 演示 Qt 线程池的第二种多线程用法：
// 每次 appendLog 投递一个 QRunnable，由 QThreadPool 的后台线程写 server.log，
// 既不阻塞界面，也把「对象所属线程 / 跨线程通信」讲得清楚。
class LogWriter : public QRunnable
{
public:
    explicit LogWriter(const QString &line) : m_line(line) {}

    void run() override
    {
        // 多个日志任务可能并发写同一个文件，用互斥锁保证一行日志完整写入
        static QMutex fileMutex;
        QMutexLocker locker(&fileMutex);
        QFile file(QStringLiteral("server.log"));
        if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");
            out << m_line << '\n';
            file.flush();
        }
    }

private:
    QString m_line;
};

#endif // LOGWRITER_H
