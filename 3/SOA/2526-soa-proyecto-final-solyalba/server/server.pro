QT += core network sql

CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= windows

TEMPLATE = app
TARGET = cheddar_server

INCLUDEPATH += ..

SOURCES += \
    main_server.cpp \
    simulationserver.cpp \
    ../core/bbdd.cpp \
    ../core/task.cpp

HEADERS += \
    simulationserver.h \
    ../core/bbdd.h \
    ../core/task.h
