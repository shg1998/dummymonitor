QT += core remoteobjects network concurrent
QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle

release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT

#added versioning information to project
APP_BUILD = 16
APP_MINOR = 4
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"

TEMPLATE = app

TARGET = BedNET

QOBJECT_REP = rep_ipcGlobal_merged.h
#REPC_MERGED += remoteconnection/remoteobject/ipcGlobal.rep
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep

REPC_REPLICA = remoteconnection/remoteobject/ipcclient.rep

INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        DataSource/dsdevice.cpp \
        DataSource/module/alarm.cpp \
        DataSource/module/alarmlimits.cpp \
        DataSource/module/temp.cpp \
        DataSource/network/tcp.cpp \
        DataSource/module/protocol/SMN/smn.cpp \
        main.cpp \
        DataSource/network/network.cpp \
        DataSource/network/udp.cpp \
        remoteconnection/remoteclient/InSecure/ipctcpsocket.cpp \
        remoteconnection/remoteclient/Secure/ipcsslsocket.cpp \
        remoteconnection/remoteclient/remoteclients.cpp \
        DataSource/module/bfa.cpp \
        DataSource/module/co.cpp \
        DataSource/module/ecg.cpp \
        DataSource/module/ert.cpp \
        DataSource/module/gas.cpp \
        DataSource/module/ibp.cpp \
        DataSource/module/nibp.cpp \
        DataSource/module/resp.cpp \
        DataSource/module/spo2.cpp

HEADERS += \
        DataSource/dsdevice.h \
        DataSource/module/alarm.h \
        DataSource/module/alarmlimits.h \
        DataSource/module/temp.h \
    DataSource/network/centrallog.h \
        DataSource/network/tcp.h \
        DataSource/module/protocol/SMN/smn.h \
        enumeration/enetwork.h \
        enumeration/esmn.h \
        DataSource/network/network.h \
        DataSource/network/udp.h \
        remoteconnection/remoteclient/InSecure/ipctcpsocket.h \
        remoteconnection/remoteclient/Secure/ipcsslsocket.h \
        remoteconnection/remoteclient/remoteclients.h \
        DataSource/module/bfa.h \
        DataSource/module/co.h \
        DataSource/module/ecg.h \
        DataSource/module/ert.h \
        DataSource/module/gas.h \
        DataSource/module/ibp.h \
        DataSource/module/nibp.h \
        DataSource/module/resp.h \
        DataSource/module/spo2.h \

RESOURCES += \
    res.qrc

INCLUDEPATH += "$$PWD"
INCLUDEPATH += "$$PWD/remoteconnection"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/InSecure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/Secure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteobject"
INCLUDEPATH += "$$PWD/enumeration"

# Default rules for deployment.
target.path = /home/Monitor
INSTALLS += target
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target


