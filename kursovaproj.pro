QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    window1fnc.cpp \
    window2editproducts.cpp

HEADERS += \
    window1fnc.h \
    window2editproducts.h

FORMS += \
    window1fnc.ui \
    window2editproducts.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    ../../Desktop/test2foneorderwindow.jpg \
    designhistory1.jpg \
    test2foneorderwindow.jpg

RESOURCES += \
    resources.qrc
