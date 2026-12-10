QT += core gui widgets sql network svg

CONFIG += c++17 console
CONFIG -= app_bundle

TARGET = DeployDemo
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    aboutdialog.ui

RESOURCES += \
    resources.qrc

msvc: QMAKE_CXXFLAGS += /utf-8
