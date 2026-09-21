
import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"
import "qrc:/src/js/utilitis.js" as JSUtils

Item {
    id: root
    width: parent.width
    height: parent.height
    enabled: false
    property int minimumPixelSize: 110
    property int lablePixelSize: minimumPixelSize * 0.20
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property int alarmMinPixelSize: root.minimumPixelSize / 3.5
    property int pixelSize: minimumPixelSize + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
    property alias label: param_name
    property int alarmMargin: 10
    property int alarmBottomMargin: 10
    property bool longPressed: false
    property QtObject setting//: NibpSetting
    property color color: QConst.NIBP_COLOR
    property bool dataExpired: false
    property bool bigMode: false
    property bool enabled_sys: dsAlarm.getNibpEnable( Enumerations.ALARM_NIBP_ITEM_SETTING_S)
    property bool enabled_dia: dsAlarm.getNibpEnable( Enumerations.ALARM_NIBP_ITEM_SETTING_D)
    property bool enabled_map: dsAlarm.getNibpEnable( Enumerations.ALARM_NIBP_ITEM_SETTING_M)
    property string timeStamp: "--:--"
    property int unit: Enumerations.NIBP_UNIT_mmHg
    property bool isMeasuring:false
    property int sysValue
    property int diaValue
    property int mapValue
    property int nibpTimeout:SettingsManager.getValue("maintenance/other/nibpTimeout",Enumerations.NIBP_TIMEOUT_5,Enumerations.QSETTING_TYPE_INT,"Maintenance")
    property int timeout:QConverter.nibpTimeoutToList()[nibpTimeout]

    property bool sysAlarmHighEnabled: false
    property bool sysAlarmHighBlink: false
    property int sysAlarmHighLevel: -1
    property bool sysAlarmLowEnabled: false
    property bool sysAlarmLowBlink: false
    property int sysAlarmLowLevel: -1

    property bool diaAlarmHighEnabled: false
    property bool diaAlarmHighBlink: false
    property int diaAlarmHighLevel: -1
    property bool diaAlarmLowEnabled: false
    property bool diaAlarmLowBlink: false
    property int diaAlarmLowLevel: -1

    property bool dtAlarmHighEnabled: false
    property bool dtAlarmHighBlink: false
    property int dtAlarmHighLevel: -1
    property bool dtAlarmLowEnabled: false
    property bool dtAlarmLowBlink: false
    property int dtAlarmLowLevel: -1




    Component.onCompleted: {
        root.setting = NibpSetting
    }

    function getTimeString(timeMs) {
        return Qt.formatTime(new Date(timeMs), "hh:mm:ss")
    }

    Timer {
        id: dataExpireTimer
        interval: timeout * Constants.interval.min
        repeat: false
        onTriggered: {
            root.dataExpired = true
        }
    }
    QMouseArea {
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
        largText: qsTr("NIBP")+ mytrans.emptyString
        smallText: qsTr("mmHg")+ mytrans.emptyString
        textScale: 0.8
    }

    QIconLabel {
        height: param_name.height
        width: bigMode ? 40 : 30
        enabled: true
        icon.icon.name: "/alarm/alarm-off"
        text: ""
        icon.icon.color: "red"
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        padding: 2
        anchors.rightMargin: 4
        iconSize: width
        visible: !enabled_dia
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
        padding: 2
        anchors.leftMargin: 2
        iconSize: width
        visible: !enabled_sys
    }

    AlarmRangeText {
        id: sys_range
        visible: enabled_sys
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        minValue: dsAlarm.alarmNibpSetting.nibpSYSLow
        maxValue: dsAlarm.alarmNibpSetting.nibpSYSHigh
        color: Qt.darker(root.color, Math.abs(1.5))
    }
    AlarmRangeText {
        id: dia_range
        visible: enabled_dia
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        minValue: dsAlarm.alarmNibpSetting.nibpDIALow
        maxValue: dsAlarm.alarmNibpSetting.nibpDIAHigh
        color: Qt.darker(root.color, Math.abs(1.5))
    }

    QText {
        minimumPixelSize: root.lablePixelSize
        font.pixelSize: minimumPixelSize + Math.round(
                            Math.sqrt(parent.width * 0.1 + parent.height * 0.1))

        color: root.color
        text: {
            var baseText = dsNibp.nibpSetting.state === Enumerations.NIBP_STATE_STAT
                    ? qsTr("STAT")+ mytrans.emptyString
                    : qsTr(QConverter.nibpIntervalTypeToString(dsNibp.nibpSetting.interval));
            if (isMeasuring) {
                baseText += " (" + qsTr("measuring") + mytrans.emptyString+ ")";
            }
            return baseText;
        }
        anchors.right: parent.right
        anchors.rightMargin: 2
        anchors.topMargin: 2
        anchors.top: parent.top
        font.family: QConst.T_FONT_ANTON
        QText {
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            anchors.bottomMargin: -15
            font.pixelSize: parent.font.pixelSize * 0.7
            text: dsNibp.nibpSetting.state === Enumerations.NIBP_STATE_STAT ? qsTr("5sec")+ mytrans.emptyString : dsNibp.nibpSetting.interval === Enumerations.NIBP_INTERVL_AUTO ? qsTr(QConverter.nibpAutoTimeToString(dsNibp.nibpSetting.intervalAutoTime)) : ""
            font.family: QConst.T_FONT_ANTON
        }
    }

    Row {
        id: row1ID
        spacing: 1
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.topMargin: root.bigMode ? 65 : 5
        padding: 0
        AlarmText {
            id: sys
            minFontSize: root.pixelSize
            text: "--"
            color: dataExpired ? "gray" : root.color
            dataExpired: root.dataExpired
            backgroundColor: Colors.theme.background
            borderColor: Colors.theme.foreground
            font: QConst.T_FONT_ANTON
            leftPadding: 5
            rightPadding: 8
            heightPadding: 0.35
            radius: 12
            anchors.verticalCenter: parent.verticalCenter
        }
        QText {
            minimumPixelSize: root.minimumPixelSize
            font.pixelSize: minimumPixelSize + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
            text: " / "
            color: root.color
            font.family: QConst.T_FONT_ANTON
        }

        AlarmText {
            id: dia
            minFontSize: root.pixelSize
            text: "--"
            backgroundColor: Colors.theme.background
            borderColor: Colors.theme.foreground
            font: QConst.T_FONT_ANTON
            color: dataExpired ? "gray" : root.color
            dataExpired: root.dataExpired
            leftPadding: 5
            rightPadding: 8
            heightPadding: 0.36
            radius: 12
            anchors.verticalCenter: parent.verticalCenter
        }
    }
    Row {
        spacing: 5
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: row1ID.bottom
        anchors.topMargin: root.bigMode ? 2 : -5
        padding: 0
        QText {
            anchors.verticalCenter: parent.verticalCenter
            minimumPixelSize: root.minimumPixelSize
            font.pixelSize: sys.enabled ? root.pixelSize * 0.6 : root.pixelSize
            text: "("
            color: root.color
            font.family: QConst.T_FONT_ANTON
            AlarmRangeText {
                id: map_range
                anchors.right: parent.left
                anchors.rightMargin: 25
                anchors.verticalCenter: parent.verticalCenter
                visible: enabled_map
                spacing: -1
                minValue: dsAlarm.alarmNibpSetting.nibpMAPLow
                maxValue: dsAlarm.alarmNibpSetting.nibpMAPHigh
                color: Qt.darker(root.color, Math.abs(1.5))
            }

            QIconLabel {
                height: param_name.height
                width: bigMode ? 35 : 25
                elevationEffect: false
                icon.icon.name: "/alarm/alarm-off"
                text: ""
                z: 1
                icon.icon.color: "red"
                anchors.right: parent.left
                anchors.rightMargin: 25
                anchors.topMargin: 30
                padding: 2
                visible: !enabled_map
                smooth: true
                iconSize: width
            }
        }
        AlarmText {
            id: map
            minFontSize: sys.enabled ? root.pixelSize * 0.6 : root.pixelSize
            text: "--"
            backgroundColor: Colors.theme.background
            borderColor: Colors.theme.foreground
            font: QConst.T_FONT_ANTON
            leftPadding: 5
            rightPadding: 8
            heightPadding: 0.34
            radius: 10
            anchors.verticalCenter: parent.verticalCenter
            color: dataExpired ? "gray" :root.color
            dataExpired: root.dataExpired
        }
        QText {
            anchors.verticalCenter: parent.verticalCenter
            minimumPixelSize: root.minimumPixelSize
            font.pixelSize: sys.enabled ? root.pixelSize * 0.6 : root.pixelSize
            text: ")"
            color: root.color
            font.family: QConst.T_FONT_ANTON
        }
    }

    QText {
        id: time_stamp
        text: qsTr(timeStamp)
        anchors.top: row1ID.bottom
        anchors.right: row1ID.right
        anchors.rightMargin: -12
        anchors.topMargin: -12
        font.pixelSize: root.pixelSize * 0.3
        color: root.color
    }

    Row {
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.leftMargin: 30
        spacing: 5
        visible: isMeasuring
        enabled: visible
        opacity: visible ? 1 : 0
        Behavior on opacity {
            OpacityAnimator {
                duration: 100
            }
        }
        QText {
            font.pixelSize: root.pixelSize * 0.25
            text: qsTr("Cuff")+ mytrans.emptyString + " :"
            anchors.verticalCenter: parent.verticalCenter
            color: root.color
        }
        QText {
            id: rtcp
            minimumPixelSize: root.minimumPixelSize
            font.pixelSize: root.pixelSize * 0.5
            text: "--"
            font.family: QConst.T_FONT_ANTON
            anchors.verticalCenter: parent.verticalCenter
            color: root.color
        }
    }

    Row {
        id: displayPR
        anchors.bottom: parent.bottom
        anchors.right: parent.right
        anchors.bottomMargin: -5
        anchors.rightMargin: 70
        spacing: 5

        enabled: visible
        opacity: visible ? 1 : 0
        Behavior on opacity {
            OpacityAnimator {
                duration: 100
            }
        }
        QText {
            font.pixelSize: root.pixelSize * 0.25
            text: qsTr("PR")+ mytrans.emptyString + ": "
            font.family: QConst.T_FONT_ANTON
            anchors.verticalCenter: parent.verticalCenter
            color: root.color
        }
        QText {
            id: pr
            font.pixelSize: root.pixelSize * 0.5
            text: "--"
            font.family: QConst.T_FONT_ANTON
            anchors.verticalCenter: parent.verticalCenter
            color: dataExpired ? "gray" : root.color
            style: dataExpired ? Text.Outline : Text  .Normal
            font.weight: dataExpired ? Font.Light : Font.Bold
            styleColor: dataExpired ? root.color : "transparent"
        }
    }

    Connections {
        target: dsAlarm
        //  enabled: root.enabled
        function onNibpEnableChanged(){
            enabled_sys = dsAlarm.getNibpEnable( Enumerations.ALARM_NIBP_ITEM_SETTING_S)
            enabled_dia = dsAlarm.getNibpEnable( Enumerations.ALARM_NIBP_ITEM_SETTING_D)
            enabled_map = dsAlarm.getNibpEnable( Enumerations.ALARM_NIBP_ITEM_SETTING_M)
        }
        function onActiveAlarmChanged()
        {

            sysAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.NIBP_PHYS_SYS_HIGH)
            sysAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.NIBP_PHYS_SYS_HIGH)
            sysAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.NIBP_PHYS_SYS_HIGH)

            sysAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.NIBP_PHYS_SYS_LOW)
            sysAlarmLowBlink = dsAlarm.alarmBlink(Enumerations.NIBP_PHYS_SYS_LOW)
            sysAlarmLowLevel = dsAlarm.alarmLevel(Enumerations.NIBP_PHYS_SYS_LOW)

            sys.status = (sysAlarmHighEnabled || sysAlarmLowEnabled)
            sys.alarmColor = sysAlarmLowEnabled ? sys.getColor(sysAlarmLowLevel) : sys.getColor(sysAlarmHighLevel)


            sys_range.isMaxAlarm = sysAlarmHighEnabled
            sys_range.isMinAlarm = sysAlarmLowEnabled
            sys_range.isMinfreez = !sysAlarmLowBlink
            sys_range.isMaxfreez = !sysAlarmHighBlink
            sys_range.levelMin = sysAlarmLowLevel
            sys_range.levelMax = sysAlarmHighLevel

            diaAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.NIBP_PHYS_DIA_HIGH)
            diaAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.NIBP_PHYS_DIA_HIGH)
            diaAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.NIBP_PHYS_DIA_HIGH)

            diaAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.NIBP_PHYS_DIA_LOW)
            diaAlarmLowBlink = dsAlarm.alarmBlink(Enumerations.NIBP_PHYS_DIA_LOW)
            diaAlarmLowLevel = dsAlarm.alarmLevel(Enumerations.NIBP_PHYS_DIA_LOW)

            dia.status = (diaAlarmHighEnabled || diaAlarmLowEnabled)
            dia.alarmColor = diaAlarmLowEnabled ? dia.getColor(diaAlarmLowLevel) : dia.getColor(diaAlarmHighLevel)


            dia_range.isMaxAlarm = diaAlarmHighEnabled
            dia_range.isMinAlarm = diaAlarmLowEnabled
            dia_range.isMinfreez = !diaAlarmLowBlink
            dia_range.isMaxfreez = !diaAlarmHighBlink
            dia_range.levelMin = diaAlarmLowLevel
            dia_range.levelMax = diaAlarmHighLevel


            dtAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.NIBP_PHYS_MAP_HIGH)
            dtAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.NIBP_PHYS_MAP_HIGH)
            dtAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.NIBP_PHYS_MAP_HIGH)

            dtAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.NIBP_PHYS_MAP_LOW)
            dtAlarmLowBlink = dsAlarm.alarmBlink(Enumerations.NIBP_PHYS_MAP_LOW)
            dtAlarmLowLevel = dsAlarm.alarmLevel(Enumerations.NIBP_PHYS_MAP_LOW)

            map.status = (dtAlarmHighEnabled || dtAlarmLowEnabled)
            map.alarmColor = dtAlarmLowEnabled ? map.getColor(dtAlarmLowLevel) : map.getColor(dtAlarmHighLevel)

            map_range.isMaxAlarm = dtAlarmHighEnabled
            map_range.isMinAlarm = dtAlarmLowEnabled
            map_range.isMinfreez = !dtAlarmLowBlink
            map_range.isMaxfreez = !dtAlarmHighBlink
            map_range.levelMin = dtAlarmLowLevel
            map_range.levelMax = dtAlarmHighLevel

        }

        function onTriggered(isReady) {

            sys.freeze = sysAlarmHighEnabled ? !sysAlarmHighBlink : !sysAlarmLowBlink
            dia.freeze = diaAlarmHighEnabled ? !diaAlarmHighBlink : !diaAlarmLowBlink
            map.freeze = dtAlarmHighEnabled ? !dtAlarmHighBlink : !dtAlarmLowBlink

            // call blink animations
            sys.triggered(isReady)
            sys_range.triggered(isReady)

            dia.triggered(isReady)
            dia_range.triggered(isReady)

            map.triggered(isReady)
            map_range.triggered(isReady)
        }
    }

    Connections {
        target: dsNibp
        // enabled: root.enabled
        function onNibpResultChanged(value) {
            isMeasuring = false;
            // console.log(value.moduleStatus);
            if (value.moduleStatus === Enumerations.NIBP_MODULE_STATUS_NO_ERROR_NOT_AUTOSTART) {

                dataExpireTimer.stop();
                root.dataExpired = false
                dataExpireTimer.start();

                sysValue = value.sys
                diaValue = value.dia
                mapValue = value.map
                sys.text = unit==Enumerations.NIBP_UNIT_mmHg?sysValue:QConverter.unitPressureConvert(Enumerations.NIBP_UNIT_mmHg,Enumerations.IBP_UNIT_KPa,sysValue)
                dia.text = unit==Enumerations.NIBP_UNIT_mmHg?diaValue:QConverter.unitPressureConvert(Enumerations.NIBP_UNIT_mmHg,Enumerations.IBP_UNIT_KPa,diaValue)
                map.text = unit==Enumerations.NIBP_UNIT_mmHg?mapValue:QConverter.unitPressureConvert(Enumerations.NIBP_UNIT_mmHg,Enumerations.IBP_UNIT_KPa,mapValue)

                sys.text = sys.text == "0" ? "--": sys.text
                dia.text = dia.text == "0" ? "--": dia.text
                map.text = map.text == "0" ? "--": map.text

                pr.text = value.pulseRate

                // var date = new Date(value.timestamp)
                // date.setMinutes(date.getMinutes() + date.getTimezoneOffset())

                timeStamp = Qt.formatTime(new Date(), "hh:mm")

            } else if (value.moduleStatus === Enumerations.NIBP_MODULE_STATUS_ERROR) {

                dataExpireTimer.stop();
                root.dataExpired = true;

                sysValue = -1
                diaValue = -1
                mapValue = -1

                sys.text = sysValue == -1? "x" : sysValue
                dia.text = diaValue == -1? "x" : diaValue
                map.text = mapValue == -1? "x" : mapValue
                pr.text = "x"
                timeStamp = "00:00"
            }
            rtcp.text = "--"
        }
        function onNibpRtcpResultChanged(value) {
            isMeasuring = true;
            rtcp.text = value.pressure
        }
        function onNibpSettingChanged(){
            unit =  dsNibp.nibpSetting.unit
            if(unit == Enumerations.NIBP_UNIT_mmHg){
                param_name.smallText = "mmHg";
                sys.text = sysValue == -1? "x" : sysValue
                dia.text = diaValue == -1? "x" : diaValue
                map.text = mapValue == -1? "x" : mapValue
            }else{
                param_name.smallText = "kPa";

                if(sysValue != -1)
                    sys.text = QConverter.unitPressureConvert(Enumerations.NIBP_UNIT_mmHg,Enumerations.IBP_UNIT_KPa,sysValue)
                if(diaValue != -1)
                    dia.text = QConverter.unitPressureConvert(Enumerations.NIBP_UNIT_mmHg,Enumerations.IBP_UNIT_KPa,diaValue)
                if(mapValue != -1)
                    map.text = QConverter.unitPressureConvert(Enumerations.NIBP_UNIT_mmHg,Enumerations.IBP_UNIT_KPa,mapValue)
            }
            sys.text = sys.text == "0" ? "--": sys.text
            dia.text = dia.text == "0" ? "--": dia.text
            map.text = map.text == "0" ? "--": map.text

            if(dsNibp.nibpSetting.showPr){
                displayPR.visible = true

            }else{
                displayPR.visible = false
            }
        }

        function onTimeoutChanged(){
            // console.log("dsNibp.timeout :"+dsNibp.timeout)
            timeout = dsNibp.timeout
        }

    }

}
