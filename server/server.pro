QT += widgets network

CONFIG += c++17

TARGET = server
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    clientworker.cpp

HEADERS += \
    mainwindow.h \
    clientworker.h \
    logwriter.h

FORMS += \
    mainwindow.ui
