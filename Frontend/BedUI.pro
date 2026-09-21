QT += quick quickcontrols2 qml gui svg core  remoteobjects virtualkeyboard concurrent

QTPLUGIN += qsvg
CONFIG += c++17

#release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT

#added versioning information to project
APP_BUILD = 11
APP_MINOR = 4
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"


# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

TRANSLATIONS += \
            Persian.ts

SOURCES += \
        backend/RemoteConnection/RemoteClient/InSecure/ipctcpsocket.cpp \
        backend/RemoteConnection/RemoteClient/Secure/ipcsslsocket.cpp \
        backend/RemoteConnection/RemoteClient/remoteclients.cpp \
        backend/models/DatasSource/Module/dsalarm.cpp \
        backend/models/DatasSource/Module/dsbfa.cpp \
        backend/models/DatasSource/Module/dsco.cpp \
        backend/models/DatasSource/Module/dsecg.cpp \
        backend/models/DatasSource/Module/dsgas.cpp \
        backend/models/DatasSource/Module/dsibp.cpp \
        backend/models/DatasSource/Module/dsnibp.cpp \
        backend/models/DatasSource/Module/dsresp.cpp \
        backend/models/DatasSource/Module/dsspo2.cpp \
        backend/models/DatasSource/Module/dstemp.cpp \
        backend/models/DatasSource/dsdb.cpp \
        backend/models/DatasSource/dsdevice.cpp \
        backend/models/DatasSource/dsnetwork.cpp \
        backend/models/DatasSource/dspatient.cpp \
        backend/models/DatasSource/dsrecorder.cpp \
        backend/models/elapsedtimer.cpp \
        backend/models/mytranslator.cpp \
        backend/models/qsystemdatetime.cpp \
        backend/models/settingmanager.cpp \
        main.cpp

RESOURCES += qml.qrc \
    src.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
 target.path = /home/Monitor
 INSTALLS += target
#!isEmpty(target.path): INSTALLS += target
# INCLUDEPATH += "$$PWD/Ui"

TARGET = BedUI
DEFINES += APP_NAME=\\\"$$TARGET\\\"

HEADERS += \
    backend/RemoteConnection/RemoteClient/InSecure/ipctcpsocket.h \
    backend/RemoteConnection/RemoteClient/Secure/ipcsslsocket.h \
    backend/RemoteConnection/RemoteClient/remoteclients.h \
    backend/models/DatasSource/Module/dsalarm.h \
    backend/models/DatasSource/Module/dsbfa.h \
    backend/models/DatasSource/Module/dsco.h \
    backend/models/DatasSource/Module/dsecg.h \
    backend/models/DatasSource/Module/dsgas.h \
    backend/models/DatasSource/Module/dsibp.h \
    backend/models/DatasSource/Module/dsnibp.h \
    backend/models/DatasSource/Module/dsresp.h \
    backend/models/DatasSource/Module/dsspo2.h \
    backend/models/DatasSource/Module/dstemp.h \
    backend/models/DatasSource/dsdb.h \
    backend/models/DatasSource/dsdevice.h \
    backend/models/DatasSource/dsnetwork.h \
    backend/models/DatasSource/dspatient.h \
    backend/models/DatasSource/dsrecorder.h \
    backend/models/GlobalKeyFilter.h \
    backend/models/components/stalarmrange \
    backend/models/elapsedtimer.h \
    backend/models/mytranslator.h \
    backend/models/qsystemdatetime.h \
    backend/models/settingmanager.h \
    dependency/global.h \
    dependency/ipcGlobal.rep \




INCLUDEPATH += "$$PWD/backend/RemoteConnection"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteObject"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteClient"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteClient/Secure"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteClient/InSecure"
INCLUDEPATH += "$$PWD/enumeration"

QOBJECT_REP  = rep_ipcGlobal_merged.h
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep

DISTFILES   += backend/RemoteConnection/RemoteObject/ipcclient.rep
REPC_REPLICA = backend/RemoteConnection/RemoteObject/ipcclient.rep




