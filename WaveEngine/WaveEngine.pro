QT += core gui remoteobjects svg

greaterThan(QT_MAJOR_VERSION, 4): QT += opengl

CONFIG += c++17

release:DEFINES += QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT QT_NO_CRITICAL_OUTPUT

#added versioning information to project
APP_BUILD = 11
APP_MINOR = 4
APP_MAJOR = 1

DEFINES += APP_MAJOR=$$APP_MAJOR APP_MINOR=$$APP_MINOR APP_BUILD=$$APP_BUILD
DEFINES += VERSION=\\\"$$APP_MAJOR.$$APP_MINOR.$$APP_BUILD\\\"

BUILD_TIME = $$system(date "+%Y%m%d-%H%M")
DEFINES += BUILD_TIME=\\\"$$BUILD_TIME\\\"

SOURCES += \
        RemoteConnection/RemoteClient/InSecure/ipctcpsocket.cpp \
        RemoteConnection/RemoteClient/Secure/ipcsslsocket.cpp \
        RemoteConnection/RemoteClient/remoteclients.cpp \
        Text/bitmapfont.cpp \
        Text/textrenderer.cpp \
        Text/texttransform.cpp \
        Text/overlaymanager.cpp \
        Core/wavebuffer.cpp \
        Core/wavetransform.cpp \
        Core/wavetimeline.cpp \
        Ingest/wavedataingestor.cpp \
        Settings/wavesettingscontroller.cpp \
        Layout/wavelayoutmanager.cpp \
        Render/waverenderer.cpp \
        UI/wavewindow.cpp \
        UI/splashpainter.cpp \
        main.cpp




HEADERS += \
    RemoteConnection/RemoteClient/InSecure/ipctcpsocket.h \
    RemoteConnection/RemoteClient/Secure/ipcsslsocket.h \
    RemoteConnection/RemoteClient/remoteclients.h \
    Common/Vertex.h \
    Common/TimedSample.h \
    Text/bitmapfont.h \
    Text/textrenderer.h \
    Text/texttransform.h \
    Text/OverlayText.h \
    Text/overlaymanager.h \
    Core/wavechannel.h \
    Core/wavebuffer.h \
    Core/wavetransform.h \
    Core/SweepController.h \
    Core/SampleFifo.h \
    Core/SharedClock.h \
    Core/wavetimeline.h \
    Core/WaveChannelRegistry.h \
    Core/DisplayCalibration.h \
    Ingest/wavedataingestor.h \
    Settings/wavesettingscontroller.h \
    Layout/wavelayoutmanager.h \
    Render/waverenderer.h \
    Render/ReleaseTuning.h \
    UI/splashpainter.h \
    UI/wavewindow.h







target.path = /home/Monitor
INSTALLS += target

TEMPLATE = app
TARGET = BedUIS
DEFINES += APP_NAME=\\\"$$TARGET\\\"


DISTFILES += \
    Shader/wave.frag \
    Shader/wave.vert


RESOURCES += \
    src.qrc


INCLUDEPATH += $$PWD/../SharedLib
LIBS += -L$$OUT_PWD/../SharedLib -lSharedLib

INCLUDEPATH += "$$PWD/RemoteConnection"
INCLUDEPATH += "$$PWD/RemoteConnection/RemoteObject"
INCLUDEPATH += "$$PWD/RemoteConnection/RemoteClient"
INCLUDEPATH += "$$PWD/RemoteConnection/RemoteClient/Secure"
INCLUDEPATH += "$$PWD/RemoteConnection/RemoteClient/InSecure"

QOBJECT_REP  = rep_ipcGlobal_merged.h
REPC_MERGED += $$PWD/../SharedLib/ipcGlobal.rep

DISTFILES   += RemoteConnection/RemoteObject/ipcclient.rep
REPC_REPLICA = RemoteConnection/RemoteObject/ipcclient.rep
