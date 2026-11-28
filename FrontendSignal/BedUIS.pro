QT += quick qml charts gui core remoteobjects

CONFIG += c++1z

# Pre-compile the QML files of the qrc files at build time (qmlcachegen), same as BedUI.pro.
# If the build fails inside qmlcachegen, comment this line out to get the old behaviour back.
CONFIG += qtquickcompiler

release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT

#added versioning information to project
APP_BUILD = 11
APP_MINOR = 3
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"


INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    backend/models/DatasSource/Module/Signal/sibp2.cpp \
        main.cpp \
        backend/RemoteConnection/RemoteClient/InSecure/ipctcpsocket.cpp \
        backend/RemoteConnection/RemoteClient/Secure/ipcsslsocket.cpp \
        backend/RemoteConnection/RemoteClient/remoteclients.cpp \
        backend/models/DatasSource/Module/Signal/dssignal.cpp \
        backend/models/DatasSource/Module/Signal/secg.cpp \
        backend/models/DatasSource/Module/Signal/secg12.cpp \
        backend/models/DatasSource/Module/Signal/sgas.cpp \
        backend/models/DatasSource/Module/Signal/sibp.cpp \
        backend/models/DatasSource/Module/Signal/sresp.cpp \
        backend/models/DatasSource/Module/Signal/sspo2.cpp \
        backend/models/DatasSource/Module/Signal/wsignal.cpp \


HEADERS += \
backend/RemoteConnection/RemoteClient/InSecure/ipctcpsocket.h \
backend/RemoteConnection/RemoteClient/Secure/ipcsslsocket.h \
backend/RemoteConnection/RemoteClient/remoteclients.h \
backend/models/DatasSource/Module/Signal/dssignal.h \
backend/models/DatasSource/Module/Signal/eraserline.h \
backend/models/DatasSource/Module/Signal/pace.h \
backend/models/DatasSource/Module/Signal/tsafeBuffer.h \
backend/models/DatasSource/Module/Signal/wsignal.h \


RESOURCES += qml.qrc \
src.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =


target.path = /home/Monitor
INSTALLS += target

TARGET = BedUIS
DEFINES += APP_NAME=\\\"$$TARGET\\\"


INCLUDEPATH += "$$PWD/backend/RemoteConnection"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteObject"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteClient"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteClient/Secure"
INCLUDEPATH += "$$PWD/backend/RemoteConnection/RemoteClient/InSecure"
QOBJECT_REP  = rep_ipcGlobal_merged.h
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep
DISTFILES   += backend/RemoteConnection/RemoteObject/ipcclient.rep
REPC_REPLICA = backend/RemoteConnection/RemoteObject/ipcclient.rep



