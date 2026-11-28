QT += core remoteobjects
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

TARGET = BedSP

QOBJECT_REP = rep_ipcGlobal_merged.h
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep

REPC_REPLICA = remoteconnection/remoteobject/ipcclient.rep


INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        Algorithms/AnnotationAlg/AnnotationAlg.cpp \
        Algorithms/ArrhythmiaAlg/ArrhythmiaAlg.cpp \
        Algorithms/EcgAlg/EcgAlg.cpp \
        Algorithms/HrAlg/HrAlg.cpp \
        Algorithms/IBP/IBP_Anal.cpp \
        Algorithms/NoiseAlg/NoiseAlg.cpp \
        Algorithms/QrsAlg/QrsAlg.cpp \
        Algorithms/ShockAlg/ShockAlg.cpp \
        Algorithms/ShockAlg/ShockAlg_cosineTable.cpp \
        Algorithms/StAlg/StAlg.cpp \
        main.cpp \
        module/bfa.cpp \
        module/co.cpp \
        module/ecg.cpp \
        module/gas.cpp \
        module/ibp.cpp \
        module/nibp.cpp \
        module/resp.cpp \
        module/spo2.cpp \
        remoteconnection/remoteclient/InSecure/ipctcpsocket.cpp \
        remoteconnection/remoteclient/Secure/ipcsslsocket.cpp \
        remoteconnection/remoteclient/remoteclients.cpp

HEADERS += \
    Algorithms/AnnotationAlg/AnnotationAlg.h \
    Algorithms/ArrhythmiaAlg/ArrhythmiaAlg.h \
    Algorithms/EcgAlg/EcgAlg.h \
    Algorithms/HrAlg/HrAlg.h \
    Algorithms/IBP/IBP_Anal.h \
    Algorithms/NoiseAlg/NoiseAlg.h \
    Algorithms/Other/Global.h \
    Algorithms/QrsAlg/QrsAlg.h \
    Algorithms/ShockAlg/ShockAlg.h \
    Algorithms/StAlg/StAlg.h \
    module/bfa.h \
    module/co.h \
    module/ecg.h \
    module/gas.h \
    module/ibp.h \
    module/nibp.h \
    module/resp.h \
    module/spo2.h \
    remoteconnection/remoteclient/InSecure/ipctcpsocket.h \
    remoteconnection/remoteclient/Secure/ipcsslsocket.h \
    remoteconnection/remoteclient/remoteclients.h \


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
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = = /home/Monitor
!isEmpty(target.path): INSTALLS += target


