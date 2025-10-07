#-------------------------------------------------
#
# Project created by QtCreator 2013-06-24T16:41:52
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = BAC
TEMPLATE = app


SOURCES += main.cpp\
        dialog.cpp \
    hid_pnp.cpp

HEADERS  += dialog.h \
    hid_pnp.h

FORMS    += dialog.ui

unix:!macx:!symbian: LIBS += -L$$PWD/ -lHIDAPI

INCLUDEPATH += $$PWD/
DEPENDPATH += $$PWD/

unix:!macx:!symbian: PRE_TARGETDEPS += $$PWD/libHIDAPI.a
LIBS += -lusb-1.0


unix:!macx:!symbian: LIBS += -L$$PWD/../../../usr/local/lib/QCustomPlot/sharedlib/ -lqcustomplot

INCLUDEPATH += $$PWD/../../../usr/local/lib/QCustomPlot/sharedlib
DEPENDPATH += $$PWD/../../../usr/local/lib/QCustomPlot/sharedlib

unix:!macx:!symbian: LIBS += -L$$PWD/../../../usr/local/lib/QLed-0.6.2/ -lqledplugin

INCLUDEPATH += $$PWD/../../../usr/local/lib/QLed-0.6.2
DEPENDPATH += $$PWD/../../../usr/local/lib/QLed-0.6.2
