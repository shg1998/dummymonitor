import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/setting"

VisualItemModel {
    id: buttonsRoot
    // true for the dock's copy: its buttons get their name and icon from here and resolve their setting singleton later
    // (QDockView.resolveSettings), so the dock can be shown before the settings pages are built. The menu's copies
    // are built after that and resolve at once.
    property bool deferSettings: false
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Ecg", "ECG Setup") + mytrans.emptyString
        icon.name: "ecg-config"
        property string settingKey: "ecg"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = EcgSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Spo2", "SpO2 Setup") + mytrans.emptyString
        icon.name: "spo2-config"
        property string settingKey: "spo2"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = Spo2Setting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Resp", "RESP Setup") + mytrans.emptyString
        icon.name: "resp-config"
        property string settingKey: "resp"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = RespSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Ibp1", "IBP1 Setup") + mytrans.emptyString
        icon.name: "ibp1-config"
        property string settingKey: "ibp1"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = Ibp1Setting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Ibp2", "IBP2 Setup") + mytrans.emptyString
        icon.name: "ibp1-config"
        property string settingKey: "ibp2"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = Ibp2Setting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Nibp", "NIBP Setup") + mytrans.emptyString
        icon.name: "nibp-config"
        property string settingKey: "nibp"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = NibpSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Temp", "Temp Setup") + mytrans.emptyString
        icon.name: "temp-config"
        property string settingKey: "temp"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = TempSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Patient", "Patient") + mytrans.emptyString
        icon.name: "patient-management"
        property string settingKey: "patient"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = PatientSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }


    DockButton {
        anchors.fill: parent
        checkable: true
        text: qsTr("freeze")+ mytrans.emptyString
        icon.name: "freeze"
        onCheckedChanged: dsDevice.freeze()
    }
    DockButton {
        id: nibp
        anchors.fill: parent
        checkable: true
        property bool isShow: false
        property bool lastStartValue: dsNibp.start
        checked: dsNibp.start
        // low battery: dsNibp refuses the start and shows the big message (main.qml), button goes back to "start"
        Connections {
            target: dsNibp
            function onStartRejectedLowBattery() {
                Qt.callLater(function() {
                    if (nibp.checked && !dsNibp.start)
                        nibp.toggle()
                })
            }
        }
        text: checked ? qsTr("NIBP stop")+ mytrans.emptyString : qsTr("NIBP start")+ mytrans.emptyString
        icon.name: "venipuncture"
        onCheckedChanged:{
            if (lastStartValue !== checked) {
                dsNibp.start = checked
                lastStartValue = checked
            }
        }
    }
    DockButton {
        id: alarmPauseID
        anchors.fill: parent
        checkable: true
        text: QDeviceProperty.alarmPauseName + " "
              + ((QDeviceProperty.alarmPauseIcon === "/alarm/alarm-off"
                  || QDeviceProperty.alarmPauseIcon === "/alarm/audio-off")
                 ? qsTr("Off") : qsTr("Pause"))
              + mytrans.emptyString
        icon.name: QDeviceProperty.alarmPauseIcon//"/alarm/alarm-pause"
        selectedColor: "red"
        iconColor: "red"
        checked: true// dsAlarm.isAlarmPause
        onCheckedChanged: dsAlarm.alarmSetting.alarmPause = checked
        Connections {
            target: dsAlarm
            function onIsAlarmPauseChanged(value) {
                if(value === alarmPauseID.checked){
                    alarmPauseID.checked = !value
                }

            }
        }

    }
    DockButton {
        anchors.fill: parent
        text: qsTr("acknowledge")+ mytrans.emptyString
        icon.name: "alarm/alarm-ack"
        checkable: false
        iconWidth: Math.round(width * 0.62)
        iconHeight: Math.round(width * 0.40)
        iconColor: "orange"
        checked: false
        onClicked: {

            dsAlarm.alarmSetting.acknowledge = true//!dsAlarm.alarmSetting.acknowledge
            Qt.callLater(() => { dsAlarm.alarmSetting.acknowledge = false })


            dsDevice.playeSound(3);

        }


    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        //        text: "Review"
        //        icon.name: "minitrends"
        text: qsTranslate("Review", "Review") + mytrans.emptyString
        icon.name: "minitrends"
        property string settingKey: "review"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = Review }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }



    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        OpenMenu {
            setting: PageSetting
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Maintenance", "Maintenance") + mytrans.emptyString
        icon.name: "user-access"
        property string settingKey: "maintenance"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = Maintenance }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("DateTime", "Date Time") + mytrans.emptyString
        icon.name: "time"
        property string settingKey: "datetime"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = DateTime }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Record", "Record Setup") + mytrans.emptyString
        icon.name: "record"
        property string settingKey: "record"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = RecordSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null

        text: qsTranslate("Alarm", "Alarm List") + mytrans.emptyString
        icon.name: "alarm-setup"
        property string settingKey: "alarmlist"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = AlarmList }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }


    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Gas", "GAS Setup") + mytrans.emptyString
        icon.name: "resp-config"
        property string settingKey: "gas"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = GasSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("About", "About") + mytrans.emptyString
        icon.name: "info"
        property string settingKey: "about"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = AboutSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Timepiece", "Timepiece") + mytrans.emptyString
        icon.name: "time"
        property string settingKey: "timepiece"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = TimepieceSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("Volume", "Volume") + mytrans.emptyString
        icon.name: "volume"
        property string settingKey: "volume"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = VolumeSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTranslate("AlarmSetup", "Alarm Setup") + mytrans.emptyString
        icon.name: "alarm-limit"
        property string settingKey: "alarmsetup"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        function resolveSetting() { _setting = AlarmSetupSetting }
        Component.onCompleted: {
            if (!buttonsRoot.deferSettings)
                resolveSetting()
        }
    }

    // ─── Action quick keys (index 23 ~ 27, same order in MenuContent) ─────────

    // Record / Record Stop with current Record Setup, same as Record button of Record Setup
    DockButton {
        anchors.fill: parent
        checkable: true
        checked: RecordSetting.recording
        text: checked ? qsTr("Record Stop")+ mytrans.emptyString : qsTr("Record")+ mytrans.emptyString
        icon.name: "record-start"   // Record Setup keeps "record"
        selectedColor: "#E74C3C"
        onClicked: {
            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            RecordSetting.setRecording(checked)
            // keep binding, recording is also stopped by recorder (record time finished)
            checked = Qt.binding(function() { return RecordSetting.recording })
        }
    }
    // Discharge, same as Discharge button of Patient
    DockButton {
        anchors.fill: parent
        checkable: false
        enabled: PatientSetting.isPatient
        opacity: enabled ? 1 : 0.5
        text: qsTr("Discharge")+ mytrans.emptyString
        icon.name: "discharge- patient"
        property Component confirmDialog: QConfirmDialog {
            title: qsTr("Confirm Discharge")+ mytrans.emptyString
            text: qsTr("Are you sure you want to discharge the current patient?")+ mytrans.emptyString
            acceptText: qsTr("Discharge")+ mytrans.emptyString
            onAccepted: PatientSetting.discharge()
        }
        onClicked: {
            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            var dialog = confirmDialog.createObject(Overlay.overlay)
            dialog.open()
            dialog.closed.connect(function() { dialog.destroy() })
        }
    }
    // ECG lead, next lead of current wire type (circular)
    DockButton {
        anchors.fill: parent
        checkable: false
        text: qsTr("Lead")+ mytrans.emptyString + " "
              + (QConverter.ecgLeadTypeToList(dsEcg.ecgSetting.wire)[dsEcg.ecgSetting.lead] || "")
        icon.name: "ekg-monitor"
        onClicked: {
            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            EcgSetting.nextLead()
        }
    }
    // ECG gain, next gain (circular)
    DockButton {
        anchors.fill: parent
        checkable: false
        // "AUTO", "0.25", "0.5", "1", "2", "4" (Enumerations is not imported in this file)
        readonly property string gainText: QConverter.ecgGainTypeToList()[dsEcg.ecgSetting.gain] || ""
        text: qsTr("Gain")+ mytrans.emptyString + " "
              + (gainText === "AUTO" || gainText === "" ? gainText : gainText + "x")
        icon.name: "ecg-lead"
        onClicked: {
            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            EcgSetting.nextGain()
        }
    }
    // Standby screen (QStandby), Monitor button of it returns to monitor
    DockButton {
        anchors.fill: parent
        checkable: false
        text: qsTr("Standby")+ mytrans.emptyString
        icon.name: "poweroff"
        property Component confirmDialog: QConfirmDialog {
            title: qsTr("Confirm Standby")+ mytrans.emptyString
            text: qsTr("Are you sure you want to enter standby mode?")+ mytrans.emptyString
            acceptText: qsTr("Standby")+ mytrans.emptyString
            onAccepted: {
                QDeviceProperty.menuState = QConst.MENU_STATE_CLOSE
                GeneralSetting.menu.opened = false
                GeneralSetting.menu.name = ""
                GeneralSetting.menu.currentTabIndex = -1

                GeneralSetting.standby = true
            }
        }
        onClicked: {
            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            var dialog = confirmDialog.createObject(Overlay.overlay)
            dialog.open()
            dialog.closed.connect(function() { dialog.destroy() })
        }
    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        property QtObject _setting
    //        OpenMenu {
    //            setting: parent._setting
    //        }
    //        Component.onCompleted: {
    //            _setting = AiSetting
    //        }
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("Parameter List")+ mytrans.emptyString
    //        icon.name: "parameter-list"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("Ecg 24h")+ mytrans.emptyString
    //        icon.name: "ecg-24"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("drugs")+ mytrans.emptyString
    //        icon.name: "drugs"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("Remote View")+ mytrans.emptyString
    //        icon.name: "mirror"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("Manual Event")+ mytrans.emptyString
    //        icon.name: "manual-event"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("print")+ mytrans.emptyString
    //        icon.name: "print"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("Calculations")+ mytrans.emptyString
    //        icon.name: "calculator"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        text: qsTr("device setting")+ mytrans.emptyString
    //        icon.name: "ekg-monitor"
    //    }
    //    DockButton {
    //        anchors.fill: parent
    //        checkable: true
    //        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
    //        property QtObject _setting
    //        OpenMenu {
    //            setting: parent._setting
    //        }
    //        Component.onCompleted: {
    //            _setting = StyleSetting
    //        }
    //    }
    // DockButton {
    //     anchors.fill: parent
    //     checkable: true
    //     ButtonGroup.group: groupBtnID

    //     OpenMenu {
    //         setting: AlarmSetup
    //     }
    // }
}
