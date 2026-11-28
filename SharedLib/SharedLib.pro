TEMPLATE = lib
CONFIG += staticlib c++17

TARGET = SharedLib
INCLUDEPATH += $$PWD

target.path = /home/Monitor
INSTALLS += target

REPC_MERGED += $$PWD/ipcGlobal.rep

HEADERS += \
        MetaTypeRegistrar.h \
        Service.h \
        bufferbase.h \
        downsample.h \
        enumeration/ealarm.h \
        enumeration/ebfa.h \
        enumeration/edb.h \
        enumeration/edevice.h \
        enumeration/eecg.h \
        enumeration/egas.h \
        enumeration/eibp.h \
        enumeration/enetwork.h \
        enumeration/enibp.h \
        enumeration/enum.h \
        enumeration/epatient.h \
        enumeration/eperiph.h \
        enumeration/erecorder.h \
        enumeration/eresp.h \
        enumeration/esmm.h \
        enumeration/esmn.h \
        enumeration/espo2.h \
        enumeration/etemp.h \
        enumeration/etype.h \
        enumeration/eui.h \
        extra/groupproperty.h \
        extra/ibppressure.h \
        extra/propertyhelper.h \
        extra/qconst.h \
        extra/qconverter.h \
        extra/qenumeration.h \
        extra/qfontloader.h \
        extra/qutilitis.h \
        heartrateselector.h \
        ipcGlobal.rep \
        recordercoordinator.h \
        timedchannelbuffer.h \
        types.h

SOURCES += \
    extra/qfontloader.cpp \
    main.cpp \
    recordercoordinator.cpp


