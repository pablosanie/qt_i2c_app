QT += core gui widgets charts serialport

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    chartsmanager.cpp \
    i2cm.cpp \
    main.cpp \
    mainwindow.cpp \
    serialinterface.cpp

HEADERS += \
    chartsmanager.h \
    i2cm.h \
    mainwindow.h \
    serialinterface.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
