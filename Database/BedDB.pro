QT += core remoteobjects sql concurrent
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
TARGET = BedDB


QOBJECT_REP += rep_ipcGlobal_merged.h
REPC_REPLICA = remoteconnection/remoteobject/ipcclient.rep
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep


INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

SOURCES += \
 databasemanager.cpp \
 db.cpp \
 disclosurereader.cpp \
 graphicaltrends.cpp \
 main.cpp \
 patientlist.cpp \
 rawecgexporter.cpp \
 rawecgrecorder.cpp \
 remoteconnection/remoteclient/InSecure/ipctcpsocket.cpp \
 remoteconnection/remoteclient/Secure/ipcsslsocket.cpp \
 remoteconnection/remoteclient/remoteclients.cpp \
 tabulartrends.cpp \
 parameterlist.cpp \
 trendeventsignal.cpp \
 usbstorage.cpp

HEADERS += \
    TimeBuffer.h \
    databasemanager.h \
    disclosurereader.h \
    graphicaltrends.h \
     parameterlist.h \
    patientlist.h \
    rawecgexporter.h \
    rawecgrecorder.h \
remoteconnection/remoteclient/InSecure/ipctcpsocket.h \
remoteconnection/remoteclient/Secure/ipcsslsocket.h \
remoteconnection/remoteclient/remoteclients.h \
    db.h \
    tabulartrends.h \
    trendeventsignal.h \
    usbstorage.h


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
    res.qrc \
    resources.qrc

DISTFILES += \
    remoteconnection/remoteclient/Secure/cert/Client_Crt.pem \
    remoteconnection/remoteclient/Secure/cert/Clinet_Key.key \
    remoteconnection/remoteclient/Secure/cert/Server_ca.pem




