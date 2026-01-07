QT       += widgets

CONFIG   += c++11
CONFIG   += console
CONFIG   -= app_bundle

TEMPLATE = app
TARGET   = SimpleGraphicsEditor

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    DrawingWidget.cpp

HEADERS += \
    MainWindow.h \
    DrawingWidget.h

RESOURCES += \
    resources.qrc


