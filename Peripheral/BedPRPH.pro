QT += core remoteobjects multimedia concurrent#network
QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle
CONFIG += link_pkgconfig
PKGCONFIG += libgpiod
release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT QT_NO_INFO_OUTPUT

#added versioning information to project
APP_BUILD = 16
APP_MINOR = 4
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"


TEMPLATE = app

TARGET = BedPrph

QOBJECT_REP += rep_ipcGlobal_merged.h
REPC_REPLICA = remoteconnection/remoteobject/ipcclient.rep
#REPC_MERGED = remoteconnection/remoteobject/ipcGlobal.rep
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep


INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

SOURCES += \
    dataSource/audiomanager.cpp \
    dataSource/beatrouter.cpp \
    dataSource/led.cpp \
    dataSource/shutdown.cpp \
    dataSource/temp.cpp \
    gpiohardware.cpp \
        main.cpp \
        dataSource/battery.cpp \
        dataSource/brightness.cpp \
        dataSource/sound.cpp \
        remoteconnection/remoteclient/InSecure/ipctcpsocket.cpp \
        remoteconnection/remoteclient/Secure/ipcsslsocket.cpp \
        remoteconnection/remoteclient/remoteclients.cpp \

INCLUDEPATH += "$$PWD/remoteconnection"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/InSecure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/Secure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteobject"
INCLUDEPATH += "$$PWD/enumeration"
INCLUDEPATH += "$$PWD/dataSource"

target.path = /home/Monitor
INSTALLS += target
RESOURCES += \
    res.qrc


DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"

DISTFILES += \
    remoteconnection/remoteclient/Secure/cert/Client_Crt.pem \
    remoteconnection/remoteclient/Secure/cert/Clinet_Key.key \
    remoteconnection/remoteclient/Secure/cert/Server_ca.pem

HEADERS += \
    battery.h \
    brightness.h \
    dataSource/audiomanager.h \
    dataSource/battery.h \
    dataSource/beatrouter.h \
    dataSource/brightness.h \
    dataSource/led.h \
    dataSource/shutdown.h \
    dataSource/sound.h \
    dataSource/temp.h \
  #  shared/enumeration/ealarm.h \
  #  shared/enumeration/edevice.h \
  #  shared/enumeration/eecg.h \
  #  shared/enumeration/egas.h \
  #  shared/enumeration/eibp.h \
  #  shared/enumeration/enibp.h \
  #  shared/enumeration/enum.h \
  #  shared/enumeration/epatient.h \
  #  shared/enumeration/eresp.h \
  #  shared/enumeration/esmm.h \
  #  shared/enumeration/esmn.h \
  #  shared/enumeration/espo2.h \
  #  shared/enumeration/etemp.h \
  #  shared/enumeration/etype.h \
  #  shared/enumeration/eui.h \
    global.h \
    gpiohardware.h \
    remoteconnection/remoteclient/InSecure/ipctcpsocket.h \
    remoteconnection/remoteclient/Secure/ipcsslsocket.h \
    remoteconnection/remoteclient/remoteclients.h \
    remoteconnection/remoteobject/ipcclient.rep \
    sound.h \
   # shared/types.h

# Default rules for deployment.
target.path = /home/Monitor
INSTALLS += target
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target


