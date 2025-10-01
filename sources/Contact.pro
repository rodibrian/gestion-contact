#-------------------------------------------------
#
# Project created by QtCreator 2021-06-07T07:55:34
#
#-------------------------------------------------

QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Contact
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    data.cpp

HEADERS  += mainwindow.h \
    data.h

FORMS    += mainwindow.ui

RESOURCES += \
    ressource.qrc
