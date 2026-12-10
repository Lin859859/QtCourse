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
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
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
    QLabel *labelStatus;
    QTextEdit *textLog;
    QHBoxLayout *bottomLayout;
    QLabel *labelOnline;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnStartStop;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(760, 520);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        mainLayout = new QVBoxLayout(centralwidget);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        labelTitle = new QLabel(centralwidget);
        labelTitle->setObjectName(QString::fromUtf8("labelTitle"));
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        labelTitle->setFont(font);

        mainLayout->addWidget(labelTitle);

        labelStatus = new QLabel(centralwidget);
        labelStatus->setObjectName(QString::fromUtf8("labelStatus"));
        QFont font1;
        font1.setPointSize(10);
        font1.setBold(true);
        labelStatus->setFont(font1);

        mainLayout->addWidget(labelStatus);

        textLog = new QTextEdit(centralwidget);
        textLog->setObjectName(QString::fromUtf8("textLog"));
        textLog->setReadOnly(true);

        mainLayout->addWidget(textLog);

        bottomLayout = new QHBoxLayout();
        bottomLayout->setObjectName(QString::fromUtf8("bottomLayout"));
        labelOnline = new QLabel(centralwidget);
        labelOnline->setObjectName(QString::fromUtf8("labelOnline"));

        bottomLayout->addWidget(labelOnline);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        bottomLayout->addItem(horizontalSpacer);

        btnStartStop = new QPushButton(centralwidget);
        btnStartStop->setObjectName(QString::fromUtf8("btnStartStop"));

        bottomLayout->addWidget(btnStartStop);


        mainLayout->addLayout(bottomLayout);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\350\201\212\345\244\251\345\256\244\346\234\215\345\212\241\345\231\250", nullptr));
        labelTitle->setText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250\346\227\245\345\277\227", nullptr));
        labelStatus->setText(QCoreApplication::translate("MainWindow", "\347\212\266\346\200\201\357\274\232\346\234\252\345\220\257\345\212\250", nullptr));
        labelOnline->setText(QCoreApplication::translate("MainWindow", "\345\234\250\347\272\277\345\256\242\346\210\267\347\253\257\357\274\2320 / 16", nullptr));
        btnStartStop->setText(QCoreApplication::translate("MainWindow", "\345\220\257\345\212\250\346\234\215\345\212\241\345\231\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
