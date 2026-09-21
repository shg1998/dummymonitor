QT += remoteobjects
QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Refer to the documentation for the
# deprecated API to know how to port your code away from it.
release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT

#added versioning information to project
APP_BUILD = 11
APP_MINOR = 4
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"

DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


################################################
TEMPLATE = app

QT += core concurrent testlib  #opengl

#greaterThan(QT_MAJOR_VERSION, 4): QT += widgets opengl

TARGET = BedCU

CONFIG += c++11 resources_big
#LIBS += -LD:\Qt\5.5\mingw492_32\lib\libQt5OpenGL.a -lopengl32

INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib


QOBJECT_REP = rep_ipcGlobal_merged.h
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep


REPC_SOURCE = CU/RemoteObjects/AnalogBoards/ipcAnalogBoards.rep \
              CU/RemoteObjects/Ui/ipcUi.rep \
              CU/RemoteObjects/UiS/ipcUiS.rep \
              CU/RemoteObjects/SigProc/ipcSigProc.rep \
              CU/RemoteObjects/DB/ipcDB.rep \
              CU/RemoteObjects/Alarm/ipcalarm.rep  \
              CU/RemoteObjects/DTSMN/ipcdtsmn.rep \
              CU/RemoteObjects/Recorder/ipcRecorder.rep \
              CU/RemoteObjects/peripheral/ipcprph.rep

SOURCES += main.cpp \
    CU/CuPrph.cpp \
    CU/RemoteConnections/Insecure/tcpserver.cpp \
    CU/RemoteConnections/Secure/sslserver.cpp \
    CU/RemoteConnections/Secure/stcpserver.cpp \
    CU/RemoteConnections/remoteconnections.cpp \
    CU/RemoteObjects/Alarm/ipcalarm.cpp \
    CU/RemoteObjects/DTSMN/ipcdtsmn.cpp \
    CU/RemoteObjects/Recorder/ipcRecorder.cpp \
    CU/RemoteObjects/SigProc/ipcsigproc.cpp \
    CU/RemoteObjects/UiS/ipcUiS.cpp \
    CU/RemoteObjects/peripheral/ipcPrph.cpp \
    CU/cu.cpp \
    CU/RemoteObjects/AnalogBoards/ipcAnalogBoards.cpp \
    CU/RemoteObjects/Ui/ipcUi.cpp \
    CU/cuAlarm.cpp \
    CU/cuAnalogBoard.cpp \
    CU/cuRecorder.cpp \
    CU/cuSMN.cpp \
    CU/cuSigProc.cpp \
    CU/cuUi.cpp \
    CU/cuDB.cpp \
    CU/RemoteObjects/DB/ipcDB.cpp



#RESOURCES += Saadat.qrc Ui/images/icons/icons.qrc
DEFINES += QT_DEPRECATED_WARNINGS

HEADERS += \
    CU/RemoteConnections/Insecure/tcpserver.h \
    CU/RemoteConnections/Secure/sslserver.h \
    CU/RemoteConnections/Secure/stcpserver.h \
    CU/RemoteConnections/remoteconnections.h \
    CU/RemoteObjects/Alarm/ipcalarm.h \
    CU/RemoteObjects/DTSMN/ipcdtsmn.h \
    CU/RemoteObjects/Recorder/ipcRecorder.h \
    CU/RemoteObjects/SigProc/ipcsigproc.h \
    CU/RemoteObjects/UiS/ipcUiS.h \
    CU/RemoteObjects/peripheral/ipcPrph.h \
    CU/RemoteObjects/AnalogBoards/ipcAnalogBoards.h \
    CU/RemoteObjects/Ui/ipcUi.h \
    CU/RemoteObjects/DB/ipcDB.h \
    CU/cu.h \
    SettingsManager.h \
    global.h \


contains(QT_ARCH, arm) {
    LIBS += -L/usr/local/lib -lwiringPi

    message("arm")
    HEADERS += \
        Measurement/dictionary.h

    SOURCES+=
}
contains(QT_ARCH, i386) {  #x86_64
    message("32-bit")
}
else{
    message("64-bit")
}

linux-* {
target.path = /home/BedsideBack
INSTALLS += target

}


INCLUDEPATH += "$$PWD/CU"
INCLUDEPATH += "$$PWD/Ui"
INCLUDEPATH += "$$PWD/CU/RemoteObjects"
INCLUDEPATH += "$$PWD/CU/RemoteConnections"
INCLUDEPATH += "$$PWD/CU/RemoteConnections/Secure"
INCLUDEPATH += "$$PWD/CU/RemoteConnections/Insecure"
INCLUDEPATH += "$$PWD/enumeration"

################################################
#RESOURCES += qml.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /home/Monitor
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc



DISTFILES +=




