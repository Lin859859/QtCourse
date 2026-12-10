#include "mainwindow.h"

#include <QApplication>
#include <QString>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    // 自动化测试 / 录屏入口：client.exe --nick=alice --ip=127.0.0.1 自动登录
    QString nick, ip;
    for (int i = 1; i < argc; ++i) {
        QString arg = QString::fromLocal8Bit(argv[i]);
        if (arg.startsWith("--nick=")) {
            nick = arg.mid(7);
        } else if (arg.startsWith("--ip=")) {
            ip = arg.mid(5);
        }
    }
    if (!nick.isEmpty()) {
        w.autoLogin(ip.isEmpty() ? QString("127.0.0.1") : ip, nick);
    }
    return QApplication::exec();
}
