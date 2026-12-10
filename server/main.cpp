#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    // 自动化测试入口：./server.exe --autostart 会直接监听 8888
    if (argc > 1 && QString::fromLocal8Bit(argv[1]) == "--autostart") {
        w.startServer();
    }
    return QApplication::exec();
}
