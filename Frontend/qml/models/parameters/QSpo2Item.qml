import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"

Item {
    id: root
    enabled: false
    width: parent.width
    height: parent.height
    property QtObject setting
    property int minimumPixelSize: 100
    property real paramScale: 0.18
    property int lablePixelSize: minimumPixelSize * 0.25
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property color alarmColor: "red"
    property alias label: param_name
    property bool longPressed: false
    property int alarmleftMargin: 10
    property color color: QConst.SPO2_COLOR
    property int alarmMinPixelSize: root.minimumPixelSize / 5.5
    property bool bigMode: false

    property bool spo2AlarmHighEnabled: false
    property bool spo2AlarmHighBlink: false
    property int spo2AlarmHighLevel: -1

    property bool spo2AlarmLowEnabled: false
    property bool spo2AlarmLowBlink: false
    property int spo2AlarmLowLevel: -1


    function round(value, precision) {
        var multiplier = Math.pow(10, precision || 0)
        return Math.round(value * multiplier) / multiplier
    }

    // PI is always shown with two decimals (e.g. 1.50), "--" when there is no value
    function formatPi(value) {
        if (value === undefined || value === null || isNaN(value) || value === 0)
            return "--"
        return Number(value).toFixed(2)
    }


    Component.onCompleted: {
        root.setting = Spo2Setting
    }

    QMouseArea {
        id: spo2mousearea
        pressAndHoldInterval: Constants.interval.pressAndHold
        OpenMenu {
            longPressedMode: true
            setting: root.setting
        }
        onLongPressedChanged: root.longPressed = longPressed
    }

    AlarmText {
        id: spo2
        text: "--"
        anchors.centerIn: parent
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        minFontSize: minimumPixelSize + Math.round(
                         Math.sqrt(parent.width * 0.5 + parent.height * 0.5))
        color: root.color
        leftPadding: 5
        rightPadding: 8
        heightPadding: 0.36
        radius: 12
        z: 1
    }

    QParamLable {
        id: param_name
        font.pixelSize: root.lablePixelSize
        backgroundColor: root.color
        largText: qsTr("SpO2")+ mytrans.emptyString
        width: root.lableWidth
        height: root.lableheight
        smallText: "%"
        textScale: 0.7
    }

    QIconLabel {
        height: label.height
        width: bigMode ? 40 : 30
        enabled: true
        icon.icon.name: "/alarm/alarm-off"
        text: ""
        z: 0
        icon.icon.color: "red"
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        padding: 2
        anchors.leftMargin: 2
        iconSize: width
        visible: !spo2_range.visible
    }

    AlarmRangeText {
        id: spo2_range
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        anchors.leftMargin: 5
        enabled: dsAlarm.getSpo2Enable(Enumerations.ALARM_SPO2_ITEM_SETTING_SPO2)
        visible: enabled
        color: Qt.darker(root.color, Math.abs(1.5))
        minValue: dsAlarm.alarmSpo2Setting.spo2Low
        maxValue: dsAlarm.alarmSpo2Setting.spo2High
    }

    Column {
        spacing: 5
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        anchors.left: parent.right
        anchors.leftMargin: -100
        visible: true

        Row {
            spacing: 5
            visible: dsSpo2.spo2Setting.displayFormat
                     === Enumerations.SPO2_DISPLAYMODE_PI ? true : false ||
                                                            dsSpo2.spo2Setting.displayFormat
                                                            === Enumerations.SPO2_DISPLAYMODE_PI_PR_PVI ? true : false ||
                                                                                                          dsSpo2.spo2Setting.displayFormat
                                                                                                          === Enumerations.SPO2_DISPLAYMODE_PI_PVI_PR ? true : false ||
                                                                                                                                                        dsSpo2.spo2Setting.displayFormat
                                                                                                                                                        === Enumerations.SPO2_DISPLAYMODE_PR_PVI_PI ? true : false
            opacity: visible ? 1 : 0
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                id:txtparam1
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("PI")
                font.family: QConst.T_FONT_ANTON
                color: root.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:param1
                font.pixelSize:
                    dsSpo2.spo2Setting.displayFormat === Enumerations.SPO2_DISPLAYMODE_PI_PR_PVI || dsSpo2.spo2Setting.displayFormat ===Enumerations.SPO2_DISPLAYMODE_PI_PVI_PR || dsSpo2.spo2Setting.displayFormat ===Enumerations.SPO2_DISPLAYMODE_PR_PVI_PI
                    ? root.minimumPixelSize * (paramScale * 2) : root.minimumPixelSize * (paramScale * 3)

                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
        Row {
            spacing: 5
            visible: dsSpo2.spo2Setting.displayFormat
                     === Enumerations.SPO2_DISPLAYMODE_PR ? true : false ||
                                                            dsSpo2.spo2Setting.displayFormat
                                                            === Enumerations.SPO2_DISPLAYMODE_PI_PR_PVI ? true : false ||
                                                                                                          dsSpo2.spo2Setting.displayFormat
                                                                                                          === Enumerations.SPO2_DISPLAYMODE_PI_PVI_PR ? true : false ||
                                                                                                                                                        dsSpo2.spo2Setting.displayFormat
                                                                                                                                                        === Enumerations.SPO2_DISPLAYMODE_PR_PVI_PI ? true : false
            opacity: visible ? 1 : 0
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                id:txtparam2
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("PR")
                font.family: QConst.T_FONT_ANTON
                color: root.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:param2
                font.pixelSize:
                    dsSpo2.spo2Setting.displayFormat === Enumerations.SPO2_DISPLAYMODE_PI_PR_PVI || dsSpo2.spo2Setting.displayFormat ===Enumerations.SPO2_DISPLAYMODE_PI_PVI_PR || dsSpo2.spo2Setting.displayFormat ===Enumerations.SPO2_DISPLAYMODE_PR_PVI_PI
                    ? root.minimumPixelSize * (paramScale * 2) : root.minimumPixelSize * (paramScale * 3)
                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
        //        Row {
        //            spacing: 5
        //            visible: dsSpo2.spo2Setting.displayFormat
        //                     === Enumerations.SPO2_DISPLAYMODE_PVI ? true : false ||
        //                                                             dsSpo2.spo2Setting.displayFormat
        //                                                             === Enumerations.SPO2_DISPLAYMODE_PI_PR_PVI ? true : false ||
        //                                                                                                           dsSpo2.spo2Setting.displayFormat
        //                                                                                                           === Enumerations.SPO2_DISPLAYMODE_PI_PVI_PR ? true : false ||
        //                                                                                                                                                         dsSpo2.spo2Setting.displayFormat
        //                                                                                                                                                         === Enumerations.SPO2_DISPLAYMODE_PR_PVI_PI ? true : false
        //            opacity: visible ? 1 : 0
        //            Behavior on opacity {
        //                NumberAnimation {
        //                    duration: 100
        //                }
        //            }
        //            QText {
        //                id:txtparam3
        //                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
        //                text: "PVI"
        //                font.family: QConst.T_FONT_ANTON
        //                color: root.color
        //                anchors.bottom: parent.bottom
        //            }
        //            QText {
        //                id:param3
        //                font.pixelSize:                     dsSpo2.spo2Setting.displayFormat === Enumerations.SPO2_DISPLAYMODE_PI_PR_PVI || dsSpo2.spo2Setting.displayFormat ===Enumerations.SPO2_DISPLAYMODE_PI_PVI_PR || dsSpo2.spo2Setting.displayFormat ===Enumerations.SPO2_DISPLAYMODE_PR_PVI_PI
        //                                                    ? root.minimumPixelSize * (paramScale * 2) : root.minimumPixelSize * (paramScale * 3)
        //                text: "pvi"
        //                font.family: QConst.T_FONT_ANTON
        //                color: root.color
        //            }
        //        }
    }

    Connections {
        target: dsAlarm
       // enabled: root.enabled
        function onSpo2EnableChanged(){
            spo2_range.enabled = dsAlarm.getSpo2Enable(Enumerations.ALARM_SPO2_ITEM_SETTING_SPO2)
        }
        function onActiveAlarmChanged()
        {
            spo2AlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.MASIMO_PHYS_SPO2_HIGH)
            spo2AlarmHighBlink = dsAlarm.alarmBlink(Enumerations.MASIMO_PHYS_SPO2_HIGH)
            spo2AlarmHighLevel = dsAlarm.alarmLevel(Enumerations.MASIMO_PHYS_SPO2_HIGH)
            spo2AlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.MASIMO_PHYS_SPO2_LOW)
            spo2AlarmLowBlink = dsAlarm.alarmBlink(Enumerations.MASIMO_PHYS_SPO2_LOW)
            spo2AlarmLowLevel = dsAlarm.alarmLevel(Enumerations.MASIMO_PHYS_SPO2_LOW)

            spo2.status = (spo2AlarmHighEnabled || spo2AlarmLowEnabled)

            spo2.alarmColor = spo2AlarmLowEnabled ? spo2.getColor(spo2AlarmLowLevel) : spo2.getColor(spo2AlarmHighLevel)


            spo2_range.isMaxAlarm = spo2AlarmHighEnabled
            spo2_range.isMinAlarm = spo2AlarmLowEnabled
            spo2_range.isMinfreez = !spo2AlarmLowBlink
            spo2_range.isMaxfreez = !spo2AlarmHighBlink
            spo2_range.levelMin = spo2AlarmLowLevel
            spo2_range.levelMax = spo2AlarmHighLevel

        }

        function onTriggered(isReady) {


            spo2.freeze = spo2AlarmHighEnabled ? !spo2AlarmHighBlink : !spo2AlarmLowBlink

            spo2.triggered(isReady)
            spo2_range.triggered(isReady)
        }
    }

    Connections {
        target: dsSpo2
       //  enabled: root.enabled
        function onSpo2ParamResultChanged(value) {
            spo2.text = value.spo2 === QConst.T_SPO2_INVALID_NUMBER ? "--" : value.spo2

            switch(dsSpo2.spo2Setting.displayFormat){
            case Enumerations.SPO2_DISPLAYMODE_PI_PR_PVI:
                txtparam2.text = qsTr("PR")
                param2.text = value.pr === 0 ? "--" : value.pr
                txtparam1.text = qsTr("PI")
                param1.text = formatPi(value.pi)
                //  txtparam3.text = "PVI"
                //  param3.text = value.pvi === 0 ? "--" : value.pvi
                break;
            case Enumerations.SPO2_DISPLAYMODE_PI_PVI_PR:
                //   txtparam3.text = "PR"
                //  param3.text = value.pr === 0 ? "--" : value.pr
                txtparam1.text = qsTr("PI")
                param1.text = formatPi(value.pi)
                txtparam2.text = qsTr("PVI")
                param2.text = value.pvi === 0 ? "--" : value.pvi
                break;
            case Enumerations.SPO2_DISPLAYMODE_PR_PVI_PI:
                txtparam1.text = qsTr("PR")
                param1.text = value.pr === 0 ? "--" : value.pr
                //   txtparam3.text = "PI"
                //   param3.text = value.pi === 0 ? "--" : round(value.pi, 2)
                txtparam2.text = qsTr("PVI")
                param2.text = value.pvi === 0 ? "--" : value.pvi
                break;
            case Enumerations.SPO2_DISPLAYMODE_PI:
                txtparam1.text = qsTr("PR")
                param1.text = value.pr === 0 ? "--" : value.pr
                break;
            case Enumerations.SPO2_DISPLAYMODE_PR:
                txtparam2.text = qsTr("PR")
                param2.text = value.pr === 0 ? "--" : value.pr
                break;
            case Enumerations.SPO2_DISPLAYMODE_PVI:
                //   txtparam3.text = "PVI"
                //   param3.text = value.pvi === 0 ? "--" : value.pvi
                break;
            case Enumerations.SPO2_DISPLAYMODE_OFF:

                break;
            }



        }
    }
}
