import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/setting"

VisualItemModel {
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = EcgSetting
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = Spo2Setting
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = RespSetting
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = Ibp1Setting
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = Ibp2Setting
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = NibpSetting
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = TempSetting
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = PatientSetting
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
        opacity: enabled ? 1 : 0.5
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
        text: QDeviceProperty.alarmPauseName +" " +  qsTr("Pause")+ mytrans.emptyString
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
        image.icon.width: Math.round(width * 0.62)
        image.icon.height: Math.round(width * 0.40)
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
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = Review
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
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = Maintenance
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTr("time")+ mytrans.emptyString
        icon.name: "time"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = DateTime
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        text: qsTr("record")+ mytrans.emptyString
        icon.name: "record"
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = RecordSetting
        }
    }

    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null

        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = AlarmList
        }
    }


    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = GasSetting
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = AboutSetting
        }
    }
    DockButton {
        anchors.fill: parent
        checkable: true
        ButtonGroup.group: GeneralSetting.menu.name !== ""?groupBtnID:null
        property QtObject _setting
        OpenMenu {
            setting: parent._setting
        }
        Component.onCompleted: {
            _setting = TimepieceSetting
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
