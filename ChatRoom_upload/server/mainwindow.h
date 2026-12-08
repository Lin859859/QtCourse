#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

private slots:
    // —— 界面按钮槽 ——
    void onStartStopClicked();   // 启动 / 停止服务器

    // —— 网络事件槽（第2部分先声明原型，监听与收发在第3部分补全）——
    void onNewConnection();      // 有新客户端接入
    void onSocketReadyRead();    // 某个客户端发来数据
    void onSocketDisconnected();  // 某个客户端断开
    void onSocketErrorOccurred();// 某个客户端网络错误

private:
    Ui::MainWindow *ui;
    QTcpServer *m_server = nullptr;       // 第3部分创建并 listen
    QList<QTcpSocket*> m_clients;         // 已接入的客户端连接

    // 辅助调试：向日志区追加带时间戳的日志
    void appendLog(const QString &text);
};

#endif // MAINWINDOW_H
