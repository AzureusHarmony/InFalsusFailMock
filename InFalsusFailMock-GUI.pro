QT += widgets multimedia

CONFIG += c++17

TARGET = InFalsusFailMock-GUI
TEMPLATE = app

# Windows application icon
win32:RC_ICONS = icon.ico

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    KeyListener.cpp \
    AudioManager.cpp \
    ConfigManager.cpp

HEADERS += \
    MainWindow.h \
    KeyListener.h \
    AudioManager.h \
    ConfigManager.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target