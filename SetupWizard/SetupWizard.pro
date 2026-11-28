QT += quick qml charts gui core concurrent multimedia

CONFIG += c++1z

release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT

#added versioning information to project
APP_BUILD = 16
APP_MINOR = 4
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        main.cpp \
    network.cpp \
    qsystemdatetime.cpp \
    systeminfo.cpp \
    testmanager.cpp \
    upgrade.cpp


HEADERS += \
    SettingsManager.h \
    TerminalProcess.h \
    network.h \
    qsystemdatetime.h \
    systeminfo.h \
    testmanager.h \
    upgrade.h


RESOURCES += qml.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =


target.path = /home/Monitor
INSTALLS += target

TARGET = SetupWizard
DEFINES += APP_NAME=\\\"$$TARGET\\\"




