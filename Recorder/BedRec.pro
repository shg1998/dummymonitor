QT = serialport core printsupport concurrent remoteobjects
QT -= gui

CONFIG += c++17 cmdline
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
TARGET = BedREC

QOBJECT_REP = rep_ipcGlobal_merged.h
REPC_REPLICA = remoteconnection/remoteobject/ipcclient.rep
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep

INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib


SOURCES += main.cpp \
        remoteconnection/remoteclient/InSecure/ipctcpsocket.cpp \
        remoteconnection/remoteclient/Secure/ipcsslsocket.cpp \
        remoteconnection/remoteclient/remoteclients.cpp \
        module/bfa.cpp \
        module/co.cpp \
        module/ecg.cpp \
        module/gas.cpp \
        module/ibp.cpp \
        module/nibp.cpp \
        module/resp.cpp \
        module/spo2.cpp \
        module/temp.cpp \
        recorder.cpp


HEADERS += \
    RD_MSG.h \
    remoteconnection/remoteclient/InSecure/ipctcpsocket.h \
    remoteconnection/remoteclient/Secure/ipcsslsocket.h \
    remoteconnection/remoteclient/remoteclients.h \
    enumeration/ealarm.h \
    enumeration/edevice.h \
    enumeration/egas.h \
    enumeration/eibp.h \
    enumeration/enetwork.h \
    enumeration/enibp.h \
    enumeration/epatient.h \
    enumeration/eresp.h \
    enumeration/esmm.h \
    enumeration/esmn.h \
    enumeration/espo2.h \
    enumeration/etemp.h \
    enumeration/eui.h \
    module/bfa.h \
    module/co.h \
    module/ecg.h \
    module/gas.h \
    module/ibp.h \
    module/nibp.h \
    module/resp.h \
    module/spo2.h \
    module/temp.h \
    recorder.h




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
RESOURCES += \
    res.qrc

DISTFILES += \
    recorder/Font/Font/Font/Unicode_VH_AA4_B \
    recorder/Font/Font/Font/Unicode_VH_AA4_ZARGHAN \
    recorder/Font/Font/Font/Unicode_VH_AA4_persian-sols

DISTFILES += \
    remoteconnection/remoteclient/Secure/cert/Client_Crt.pem \
    remoteconnection/remoteclient/Secure/cert/Clinet_Key.key \
    remoteconnection/remoteclient/Secure/cert/Server_ca.pem


