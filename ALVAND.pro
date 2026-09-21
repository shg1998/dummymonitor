TEMPLATE = subdirs

SUBDIRS += \
    FrontendSignal/BedUIS.pro \
    SetupWizard \
    SharedLib \
    AnalogBoard/BedAB.pro \
    Peripheral/BedPRPH.pro \
    Alarm/BedALM.pro \
    Network/BedNET.pro \
    Backend/BedCU.pro \
    Database/BedDB.pro \
    Recorder/BedRec.pro \
    Frontend/BedUI.pro \
    Signalprocessing/BedSP.pro \
    WaveEngine \


AnalogBoard.depends = SharedLib
Peripheral.depends = SharedLib
Alarm.depends = SharedLib
Network.depends = SharedLib
Backend.depends = SharedLib
Database.depends = SharedLib
Frontend.depends = SharedLib
Signalprocessing.depends = SharedLib
WaveEngine.depends = SharedLib

