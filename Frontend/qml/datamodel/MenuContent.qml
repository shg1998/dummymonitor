import QtQuick 2.15

ListModel {
    ListElement {
        name: qsTr("ECG setup")
        index: 0
        icon: "ecg-config"
    }
    ListElement {
        name: qsTr("SpO2 setup")
        index: 1
        icon: "spo2-config"
    }
    ListElement {
        name: qsTr("RESP setup")
        index: 2
        icon: "resp-config"
    }
    ListElement {
        name: qsTr("IBP1 setup")
        index: 3
        icon: "ibp1-config"
    }
    ListElement {
        name: qsTr("IBP2 setup")
        index: 4
        icon: "ibp1-config"
    }
    ListElement {
        name: qsTr("NIBP setup")
        index: 5
        icon: "nibp-config"
    }
    ListElement {
        name: qsTr("temp setup")
        index: 6
        icon: "temp-config"
    }
    ListElement {
        name: qsTr("Patient")
        index: 7
        icon: "patient-management"
    }
    ListElement {
        name: qsTr("freeze")
        index: 8
        icon: "freeze"
    }
    ListElement {
        name: qsTr("NIBP start")
        index: 9
        icon: "venipuncture"
    }
    ListElement {
        name: qsTr("Alarm pause")
        index: 10
        icon: "/alarm/alarm-pause"
    }
    ListElement {
        name: qsTr("acknowledge")
        index: 11
        icon: "alarm/alarm-ack"
    }
    ListElement {
        name: qsTr("Review")
        index: 12
        icon: "alarm/audio-pause"
    }
    ListElement {
        name: qsTr("Page Setup")
        index: 13
        icon: "page-config"
    }
    ListElement {
        name: qsTr("Maintenance")
        index: 14
        icon: "user-access"
    }
    ListElement {
        name: qsTr("time")
        index: 15
        icon: "time"
    }
    ListElement {
        name: qsTr("Record Setup")   // "Record" is quick Record / Record Stop (23)
        index: 16
        icon: "record"
    }
    ListElement {
        name: qsTr("Alarm List")
        index: 17
        icon: "alarm-setup"
    }
    ListElement {
        name: qsTr("GAS Setup")
        index: 18
        icon: "resp-config"
    }
    ListElement {
        name: qsTr("About")         // MenuButtons[19] = AboutSetting
        index: 19
        icon: "info"
    }
    ListElement {
        name: qsTr("Timepiece")     // MenuButtons[20] = TimepieceSetting
        index: 20
        icon: "time"
    }
    ListElement {
        name: qsTr("Volume")
        index: 21
        icon: "volume"
    }
    ListElement {
        name: qsTr("Alarm Setup")
        index: 22
        icon: "alarm-limit"
    }
    // Action quick keys: index must be same as MenuButtons order (23 ~ 27)
    ListElement {
        name: qsTr("Record")
        index: 23
        icon: "record-start"
    }
    ListElement {
        name: qsTr("Discharge")
        index: 24
        icon: "discharge- patient"
    }
    ListElement {
        name: qsTr("ECG Lead")
        index: 25
        icon: "ekg-monitor"
    }
    ListElement {
        name: qsTr("ECG Gain")
        index: 26
        icon: "ecg-lead"
    }
    ListElement {
        name: qsTr("Standby")
        index: 27
        icon: "poweroff"
    }




}
