#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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
    // 第2部分补全槽函数实现，此处先声明原型
    void onStartStopClicked();   // 启动 / 停止服务器

private:
    Ui::MainWindow *ui;

    void appendLog(const QString &text);  // 辅助调试：写服务器日志
};

#endif // MAINWINDOW_H
