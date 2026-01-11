QT       += core gui sql printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    dbwork.cpp \
    graphicspaintscene.cpp \
    graphicsscene.cpp \
    main.cpp \
    loginmain.cpp \
    mainwindow.cpp \
    regd.cpp \
    setting.cpp \
    tasklist.cpp

HEADERS += \
    dbwork.h \
    graphicspaintscene.h \
    graphicsscene.h \
    loginmain.h \
    mainwindow.h \
    regd.h \
    setting.h \
    tasklist.h

FORMS += \
    loginmain.ui \
    mainwindow.ui \
    regd.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
