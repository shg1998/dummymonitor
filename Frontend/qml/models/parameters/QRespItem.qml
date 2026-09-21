import QtQuick 2.15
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
    property int minimumPixelSize: 95
    property int lablePixelSize: minimumPixelSize * 0.135
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property alias label: param_name
    property bool longPressed: false
    property int min: 12
    property int max: 16
    property int alarmleftMargin: 10
    property int alarmMinPixelSize: root.minimumPixelSize / 5.5

    property color color: QConst.RESP_COLOR
    property bool bigMode: false

    property bool respAlarmHighEnabled: false
    property bool respAlarmHighBlink: false
    property int respAlarmHighLevel: -1

    property bool respAlarmLowEnabled: false
    property bool respAlarmLowBlink: false
    property int respAlarmLowLevel: -1


    Component.onCompleted: {
        root.setting = RespSetting
    }

    QMouseArea {
        id: respmousearea
        pressAndHoldInterval: Constants.interval.pressAndHold
        OpenMenu {
            longPressedMode: true
            setting: root.setting
        }
        onLongPressedChanged: root.longPressed = longPressed
    }

    QParamLable {
        id: param_name
        minimumPixelSize: root.lablePixelSize
        backgroundColor: root.color
        width: root.lableWidth
        height: root.lableheight
        largText: qsTr("RESP")+ mytrans.emptyString
        smallText: qsTr("rpm")+ mytrans.emptyString
        textScale: 0.7
        padding: 5
    }

    QIconLabel {
        height: param_name.height
        width: bigMode ? 40 : 30
        enabled: true
        icon.icon.name: "/alarm/alarm-off"
        text: ""
        icon.icon.color: "red"
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        padding: 2
        anchors.leftMargin: 2
        iconSize: width
        visible: !resp_range.visible
    }

    AlarmRangeText {
        id: resp_range
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        anchors.leftMargin: 5
        enabled: dsAlarm.getRespEnable(Enumerations.ALARM_RESP_ITEM_SETTING_RESP_RATE)
        visible: enabled
        color: Qt.darker(root.color, Math.abs(1.5))
        minValue: dsAlarm.alarmRespSetting.respLow
        maxValue: dsAlarm.alarmRespSetting.respHigh
    }
    AlarmText {
        id: resp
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
    }

    Row {
        //   visible: dsResp.respSetting.showApena
        spacing: 10
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        anchors.right: parent.right
        anchors.rightMargin: 10
        opacity: visible ? 1 : 0
        scale: visible ? 1 : 0.95

        Behavior on opacity {
            NumberAnimation {
                duration: 100
            }
        }
        Behavior on scale {
            NumberAnimation {
                duration: 100
            }
        }
        //        QText {
        //            font.pixelSize: root.minimumPixelSize * 0.18
        //            text: "Apnea"
        //            font.family: QConst.T_FONT_ANTON
        //            color: root.color
        //            anchors.bottom: parent.bottom
        //        }
        //        QText {
        //            id:apnea
        //            font.pixelSize: root.minimumPixelSize * 0.5
        //            text: "--"
        //            font.family: QConst.T_FONT_ANTON
        //            color: root.color
        //        }
    }

    Connections {
        target: dsResp
     //   enabled: root.enabled
        function onRespResultChanged(value) {
           // console.log(value.respRate)
            if(value.respRate === QConst.T_RESP_BLANK_NUMBER || value.respRate === QConst.T_RESP_INVALID_NUMBER ){
                resp.text = "--"
            }else{
                resp.text = value.respRate
            }


           // resp.text = value.respRate >= 254 ? "--" : value.respRate
            //  apnea.text= value.apnea
        }
    }

    Connections {
        target: dsAlarm
     //   enabled: root.enabled
        function onRespEnableChanged(){
            resp_range.visible = dsAlarm.getRespEnable(Enumerations.ALARM_RESP_ITEM_SETTING_RESP_RATE)
        }
        function onActiveAlarmChanged()
        {

            respAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.RESP_PHYS_RATE_HIGH)
            respAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.RESP_PHYS_RATE_HIGH)
            respAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.RESP_PHYS_RATE_HIGH)

            respAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.RESP_PHYS_RATE_LOW)
            respAlarmLowBlink = dsAlarm.alarmBlink(Enumerations.RESP_PHYS_RATE_LOW)
            respAlarmLowLevel = dsAlarm.alarmLevel(Enumerations.RESP_PHYS_RATE_LOW)

            resp.status = (respAlarmHighEnabled || respAlarmLowEnabled)
            resp.alarmColor = respAlarmLowEnabled ? resp.getColor(respAlarmLowLevel) : resp.getColor(respAlarmHighLevel)

            resp_range.isMaxAlarm = respAlarmHighEnabled
            resp_range.isMinAlarm = respAlarmLowEnabled
            resp_range.isMinfreez = !respAlarmLowBlink
            resp_range.isMaxfreez = !respAlarmHighBlink
            resp_range.levelMin = respAlarmLowLevel
            resp_range.levelMax = respAlarmHighLevel

        }

        function onTriggered(isReady) {

            resp.freeze = respAlarmHighEnabled ? !respAlarmHighBlink : !respAlarmLowBlink

            resp.triggered(isReady)
            resp_range.triggered(isReady)
        }
    }
}
