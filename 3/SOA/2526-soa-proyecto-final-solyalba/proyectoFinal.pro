#-------------------------------------------------
#
# Project created by QtCreator 2026-04-21T19:42:50
#
#-------------------------------------------------

QT       += core gui widgets sql network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = proyectoFinal
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
        client/main.cpp \
        client/mainwindow.cpp \
        core/task.cpp \
        core/bbdd.cpp \
        client/client.cpp \
        client/dialog.cpp \
        client/create_task_window.cpp

HEADERS += \
        client/mainwindow.h \
        core/task.h \
        core/bbdd.h \
        core/database_const.h \
        client/client.h \
        client/dialog.h \
        client/create_task_window.h

FORMS += \
        ui/mainwindow.ui \
        ui/dialog.ui
