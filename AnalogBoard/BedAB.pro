QT += serialport core remoteobjects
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

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
#DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

TEMPLATE = app

TARGET = BedAB

INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

QOBJECT_REP += rep_ipcGlobal_merged.h
REPC_REPLICA = remoteconnection/remoteobject/ipcclient.rep
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep



SOURCES += main.cpp \
    module/Simulator/bfasimulator.cpp \
    module/Simulator/gassimulator.cpp \
    module/Simulator/ibpsimulator.cpp \
    module/Simulator/respsimulator.cpp \
    module/Simulator/ecgsimulator.cpp \
    module/Simulator/spo2simulator.cpp \
    module/Simulator/tempsimulator.cpp \
    module/nmt.cpp \
    module/o3.cpp \
    module/patient.cpp \
    module/sanalysis.cpp \
    remoteconnection/remoteclient/InSecure/ipctcpsocket.cpp \
    remoteconnection/remoteclient/Secure/ipcsslsocket.cpp \
    remoteconnection/remoteclient/remoteclients.cpp \
    module/bfa.cpp \
    module/gas.cpp \
    module/smm.cpp \
    module/nibp.cpp

HEADERS += \
    SharedClock.h \
    enumeration/epatient.h \
    enumeration/eresp.h \
    enumeration/espo2.h \
    enumeration/etemp.h \
    module/Simulator/bfasimulator.h \
    module/Simulator/gassimulator.h \
    module/Simulator/ibpsimulator.h \
    module/Simulator/respsimulator.h \
    module/Simulator/ecgsimulator.h \
    module/Simulator/spo2simulator.h \
    module/Simulator/tempsimulator.h \
    module/Simulator/demoloader.h\
    module/nmt.h \
    module/o3.h \
    module/patient.h \
    module/sanalysis.h \
    module/taskscheduler.h \
    remoteconnection/remoteclient/InSecure/ipctcpsocket.h \
    remoteconnection/remoteclient/Secure/ipcsslsocket.h \
    remoteconnection/remoteclient/remoteclients.h \
    remoteconnection/remoteobject/smm/ipcECG.h \
    module/bfa.h \
    module/gas.h \
    module/smm.h \
    module/nibp.h \
    shared/timedchannelbuffer.h \
#RESOURCES += qml.qrc
RESOURCES += \
    res.qrc

INCLUDEPATH += "$$PWD/remoteconnection"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/InSecure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteclient/Secure"
INCLUDEPATH += "$$PWD/remoteconnection/remoteobject"
INCLUDEPATH += "$$PWD/enumeration"

# Default rules for deployment.
target.path = /home/Monitor
INSTALLS += target
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc












