#################################################################################################
## File created by QxEntityEditor 1.2.6 (2023/12/03 14:58) : please, do NOT modify this file ! ##
#################################################################################################

!contains(DEFINES, _QX_NO_PRECOMPILED_HEADER) {
PRECOMPILED_HEADER += $$PWD/include/BedsideDB_precompiled_header.gen.h
} # !contains(DEFINES, _QX_NO_PRECOMPILED_HEADER)

HEADERS += $$PWD/include/BedsideDB_precompiled_header.gen.h
HEADERS += $$PWD/include/BedsideDB_export.gen.h

HEADERS += $$PWD/include/alarm.gen.h
HEADERS += $$PWD/include/medicalData.gen.h
HEADERS += $$PWD/include/patient.gen.h
HEADERS += $$PWD/include/setting.gen.h
HEADERS += $$PWD/include/signal.gen.h

HEADERS += $$PWD/custom/include/alarm.h
HEADERS += $$PWD/custom/include/medicalData.h
HEADERS += $$PWD/custom/include/patient.h
HEADERS += $$PWD/custom/include/setting.h
HEADERS += $$PWD/custom/include/signal.h

HEADERS += $$PWD/include/sex.gen.h

HEADERS += $$PWD/custom/include/sex.h

contains(DEFINES, _QX_UNITY_BUILD) {

SOURCES += $$PWD/src/BedsideDB_all.gen.cpp

} else {

SOURCES += $$PWD/src/alarm.gen.cpp
SOURCES += $$PWD/src/medicalData.gen.cpp
SOURCES += $$PWD/src/patient.gen.cpp
SOURCES += $$PWD/src/setting.gen.cpp
SOURCES += $$PWD/src/signal.gen.cpp

SOURCES += $$PWD/custom/src/alarm.cpp
SOURCES += $$PWD/custom/src/medicalData.cpp
SOURCES += $$PWD/custom/src/patient.cpp
SOURCES += $$PWD/custom/src/setting.cpp
SOURCES += $$PWD/custom/src/signal.cpp

SOURCES += $$PWD/src/sex.gen.cpp

SOURCES += $$PWD/custom/src/sex.cpp

} # contains(DEFINES, _QX_UNITY_BUILD)

include($$PWD/custom/BedsideDB.pri)
