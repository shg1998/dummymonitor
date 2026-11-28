QT += core remoteobjects concurrent
QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle

TEMPLATE = app

TARGET = BedALM

release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT

#added versioning information to project
APP_BUILD = 16
APP_MINOR = 4
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"


QOBJECT_REP = rep_ipcGlobal_merged.h
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep

REPC_REPLICA = remoteconnection/remoteobject/ipcclient.rep

INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib




# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        dsdevice.cpp \
        main.cpp \
        mgmt/alarmsMgmt.cpp \
        mgmt/walarmsmgmt.cpp \
        module/arr.cpp \
    module/batteryalarm.cpp \
    module/heartratealarm.cpp \
        module/st.cpp \
        module/temp.cpp \
        modulealarm.cpp \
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

HEADERS += \
        dsdevice.h \
        mgmt/alarmsMgmt.h \
        mgmt/walarmsmgmt.h \
        module/arr.h \
    module/batteryalarm.h \
    module/heartratealarm.h \
        module/st.h \
        module/temp.h \
        modulealarm.h \
        remoteconnection/remoteclient/InSecure/ipctcpsocket.h \
        remoteconnection/remoteclient/Secure/ipcsslsocket.h \
        remoteconnection/remoteclient/remoteclients.h \
        module/bfa.h \
        module/co.h \
        module/ecg.h \
        module/gas.h \
        module/ibp.h \
        module/nibp.h \
        module/resp.h \
        module/spo2.h \

RESOURCES += \
    res.qrc

INCLUDEPATH += "$$PWD"
INCLUDEPATH += "$$PWD/remoteconnection"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/InSecure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/Secure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteobject"
#INCLUDEPATH += "$$PWD/enumeration"

# Default rules for deployment.
target.path = /home/Monitor
INSTALLS += target
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target


