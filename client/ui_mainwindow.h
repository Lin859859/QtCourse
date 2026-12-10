/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *mainLayout;
    QLabel *labelTitle;
    QStackedWidget *stackedWidget;
    QWidget *pageLogin;
    QVBoxLayout *loginOuter;
    QGroupBox *groupBoxLogin;
    QGridLayout *loginGrid;
    QLabel *labelIp;
    QLineEdit *editIp;
    QLabel *labelNick;
    QLineEdit *editNick;
    QPushButton *btnLogin;
    QWidget *pageChat;
    QVBoxLayout *chatOuter;
    QHBoxLayout *chatBody;
    QTextEdit *textChat;
    QListWidget *listUsers;
    QHBoxLayout *chatBottom;
    QLineEdit *editMsg;
    QPushButton *btnSend;
    QPushButton *btnQuit;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(560, 420);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        mainLayout = new QVBoxLayout(centralwidget);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        labelTitle = new QLabel(centralwidget);
        labelTitle->setObjectName(QString::fromUtf8("labelTitle"));
        labelTitle->setMinimumSize(QSize(0, 56));
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        labelTitle->setFont(font);
        labelTitle->setAlignment(Qt::AlignCenter);

        mainLayout->addWidget(labelTitle);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        pageLogin = new QWidget();
        pageLogin->setObjectName(QString::fromUtf8("pageLogin"));
        loginOuter = new QVBoxLayout(pageLogin);
        loginOuter->setObjectName(QString::fromUtf8("loginOuter"));
        loginOuter->setContentsMargins(-1, 30, -1, -1);
        groupBoxLogin = new QGroupBox(pageLogin);
        groupBoxLogin->setObjectName(QString::fromUtf8("groupBoxLogin"));
        loginGrid = new QGridLayout(groupBoxLogin);
        loginGrid->setObjectName(QString::fromUtf8("loginGrid"));
        labelIp = new QLabel(groupBoxLogin);
        labelIp->setObjectName(QString::fromUtf8("labelIp"));

        loginGrid->addWidget(labelIp, 0, 0, 1, 1);

        editIp = new QLineEdit(groupBoxLogin);
        editIp->setObjectName(QString::fromUtf8("editIp"));

        loginGrid->addWidget(editIp, 0, 1, 1, 1);

        labelNick = new QLabel(groupBoxLogin);
        labelNick->setObjectName(QString::fromUtf8("labelNick"));

        loginGrid->addWidget(labelNick, 1, 0, 1, 1);

        editNick = new QLineEdit(groupBoxLogin);
        editNick->setObjectName(QString::fromUtf8("editNick"));

        loginGrid->addWidget(editNick, 1, 1, 1, 1);

        btnLogin = new QPushButton(groupBoxLogin);
        btnLogin->setObjectName(QString::fromUtf8("btnLogin"));
        btnLogin->setMaximumSize(QSize(160, 32));

        loginGrid->addWidget(btnLogin, 2, 0, 1, 2);


        loginOuter->addWidget(groupBoxLogin, 0, Qt::AlignCenter);

        stackedWidget->addWidget(pageLogin);
        pageChat = new QWidget();
        pageChat->setObjectName(QString::fromUtf8("pageChat"));
        chatOuter = new QVBoxLayout(pageChat);
        chatOuter->setObjectName(QString::fromUtf8("chatOuter"));
        chatBody = new QHBoxLayout();
        chatBody->setObjectName(QString::fromUtf8("chatBody"));
        textChat = new QTextEdit(pageChat);
        textChat->setObjectName(QString::fromUtf8("textChat"));
        textChat->setReadOnly(true);

        chatBody->addWidget(textChat);

        listUsers = new QListWidget(pageChat);
        listUsers->setObjectName(QString::fromUtf8("listUsers"));
        listUsers->setMaximumSize(QSize(160, 16777215));

        chatBody->addWidget(listUsers);


        chatOuter->addLayout(chatBody);

        chatBottom = new QHBoxLayout();
        chatBottom->setObjectName(QString::fromUtf8("chatBottom"));
        editMsg = new QLineEdit(pageChat);
        editMsg->setObjectName(QString::fromUtf8("editMsg"));

        chatBottom->addWidget(editMsg);

        btnSend = new QPushButton(pageChat);
        btnSend->setObjectName(QString::fromUtf8("btnSend"));

        chatBottom->addWidget(btnSend);

        btnQuit = new QPushButton(pageChat);
        btnQuit->setObjectName(QString::fromUtf8("btnQuit"));

        chatBottom->addWidget(btnQuit);


        chatOuter->addLayout(chatBottom);

        stackedWidget->addWidget(pageChat);

        mainLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\350\201\212\345\244\251\345\256\244\345\256\242\346\210\267\347\253\257", nullptr));
        labelTitle->setStyleSheet(QCoreApplication::translate("MainWindow", "background-color:#16a085;color:white;padding:10px;", nullptr));
        labelTitle->setText(QCoreApplication::translate("MainWindow", "\346\236\227\346\263\263\346\201\251\347\232\204\350\201\212\345\244\251\345\256\244\357\274\2102024414290219\357\274\211", nullptr));
        groupBoxLogin->setTitle(QCoreApplication::translate("MainWindow", "\347\231\273\345\275\225\350\201\212\345\244\251\345\256\244", nullptr));
        labelIp->setText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250IP\345\234\260\345\235\200\357\274\232", nullptr));
        editIp->setText(QCoreApplication::translate("MainWindow", "127.0.0.1", nullptr));
        labelNick->setText(QCoreApplication::translate("MainWindow", "\346\230\265\347\247\260\357\274\232", nullptr));
        editNick->setText(QCoreApplication::translate("MainWindow", "linye", nullptr));
        btnLogin->setText(QCoreApplication::translate("MainWindow", "\347\231\273\345\275\225\350\201\212\345\244\251\345\256\244", nullptr));
        textChat->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\201\212\345\244\251\350\256\260\345\275\225", nullptr));
        editMsg->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\276\223\345\205\245\346\266\210\346\201\257\345\206\205\345\256\271\342\200\246", nullptr));
        btnSend->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201", nullptr));
        btnQuit->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
