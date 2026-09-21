import QtQuick 2.15
import Bedside.Io.Extra 1.15
import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"

import "qrc:/src/js/utilitis.js" as JSUtils

Item {
    id: root
    enabled: false
    width: parent.width
    height: parent.height
    property QtObject setting
    property bool bigMode: false
    property int minimumPixelSize: bigMode ? 110 : 60
    property int lableheight: 27//height * 0.20
    property int lableWidth: width * 0.20
    property int lablePixelSize: minimumPixelSize * 4
    property bool longPressed: false
    property int alarmMinPixelSize: bigMode ? minimumPixelSize / 4 : minimumPixelSize / 5.5
    property int labelSize: bigMode ? minimumPixelSize * 0.40 : minimumPixelSize * 0.45
    property alias label: param_name
    property color color: QConst.TEMP_COLOR
    property bool temp_t1_enabled: dsAlarm.getTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_1)
    property bool temp_t2_enabled: dsAlarm.getTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_2)
    property bool temp_dt_enabled: dsAlarm.getTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_DELTA)
    property int unit: Enumerations.TEMP_UNIT_C
    property int t1Label: 0
    property int t2Label: 0
    property real  t1Value
    property real  t2Value
    property real  dtValue
    property string higher:"\u2191"//↑
    property string lower:"\u2193"//↓


    property bool t1AlarmHighEnabled: false
    property bool t1AlarmHighBlink: false
    property int t1AlarmHighLevel: -1
    property bool t1AlarmLowEnabled: false
    property bool t1AlarmLowBlink: false
    property int t1AlarmLowLevel: -1

    property bool t2AlarmHighEnabled: false
    property bool t2AlarmHighBlink: false
    property int t2AlarmHighLevel: -1
    property bool t2AlarmLowEnabled: false
    property bool t2AlarmLowBlink: false
    property int t2AlarmLowLevel: -1

    property bool dtAlarmHighEnabled: false
    property bool dtAlarmHighBlink: false
    property int dtAlarmHighLevel: -1
    property bool dtAlarmLowEnabled: false
    property bool dtAlarmLowBlink: false
    property int dtAlarmLowLevel: -1

    Component.onCompleted: {
        root.setting = TempSetting
    }

    QMouseArea {
        id: tempMousearea
        pressAndHoldInterval: Constants.interval.pressAndHold
        OpenMenu {
            longPressedMode: true
            setting: root.setting
        }
        onLongPressedChanged: root.longPressed = longPressed
    }

    QParamLable {
        id: param_name
        font.pixelSize: root.lablePixelSize
      //  radius: 5
        width: root.lableWidth
        height: root.lableheight
        largText: qsTr("TEMP")+ mytrans.emptyString
        smallText: "\u00B0C"
        backgroundColor: root.color
        textScale: 1
    }

    Row {
        anchors.centerIn: parent
        spacing: 60

        Column {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 0
            topPadding: 20
            AlarmText {
                id: temp_1
                text: "--"
                minFontSize: root.minimumPixelSize
                color: root.color
                backgroundColor: Colors.theme.background
                borderColor: Colors.theme.foreground
                font: QConst.T_FONT_ANTON
                leftPadding: 6
                rightPadding: 8
                heightPadding: 0.36
                radius: 10
                anchors.horizontalCenter: parent.horizontalCenter
                AlarmRangeText {
                    id: temp_1_range
                    visible: temp_t1_enabled
                    minValue: dsAlarm.alarmTempSetting.tempT1Low
                    maxValue: dsAlarm.alarmTempSetting.tempT1High
                    anchors.right: parent.left
                    anchors.rightMargin: 10
                    anchors.verticalCenter: parent.verticalCenter
                    color: Qt.darker(root.color, Math.abs(1.5))
                }
                QIconLabel {
                    height: param_name.height
                    width: bigMode ? 35 : 25
                    enabled: true
                    icon.icon.name: "/alarm/alarm-off"
                    text: ""
                    icon.icon.color: "red"
                    anchors.right: parent.left
                    anchors.rightMargin: 10
                    anchors.topMargin: 30
                    padding: 2
                    iconSize: width
                    visible: !temp_t1_enabled
                }
            }
            QText {
                id: temp_1_label
                font.pixelSize: root.labelSize
                text: qsTr("T1")
                color: root.color
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }

        Column {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 0
            topPadding: 20
            AlarmText {
                id: temp_2
                minFontSize: root.minimumPixelSize
                color: root.color
                backgroundColor: Colors.theme.background
                borderColor: Colors.theme.foreground
                font: QConst.T_FONT_ANTON
                leftPadding: 6
                rightPadding: 8
                heightPadding: 0.36
                radius: 10
                anchors.horizontalCenter: parent.horizontalCenter
                AlarmRangeText {
                    id: temp_2_range
                    visible: temp_t2_enabled
                    anchors.right: parent.left
                    anchors.rightMargin: 10
                    anchors.verticalCenter: parent.verticalCenter
                    minValue: dsAlarm.alarmTempSetting.tempT2Low
                    maxValue: dsAlarm.alarmTempSetting.tempT2High
                    color: Qt.darker(root.color, Math.abs(1.5))
                }
                QIconLabel {
                    height: param_name.height
                    width: bigMode ? 35 : 25
                    enabled: true
                    icon.icon.name: "/alarm/alarm-off"
                    text: ""
                    icon.icon.color: "red"
                    anchors.right: parent.left
                    anchors.rightMargin: 10
                    anchors.topMargin: 30
                    padding: 2
                    iconSize: width
                    visible: !temp_t2_enabled
                }
            }
            QText {
                id: temp_2_label
                font.pixelSize: root.labelSize
                text: qsTr("T2")
                color: root.color
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }

        Column {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 0
            topPadding: 20
            AlarmText {
                id: temp_dt
                text: "--"
                minFontSize: root.minimumPixelSize
                backgroundColor: Colors.theme.background
                borderColor: Colors.theme.foreground
                color: root.color
                font: QConst.T_FONT_ANTON
                leftPadding: 6
                rightPadding: 8
                heightPadding: 0.36
                radius: 10
                anchors.horizontalCenter: parent.horizontalCenter
                AlarmRangeText {
                    id: temp_dt_range
                    visible: temp_dt_enabled && parent.visible
                    anchors.right: parent.left
                    anchors.rightMargin: 10
                    anchors.verticalCenter: parent.verticalCenter
                    minValue: dsAlarm.alarmTempSetting.tempDTLow
                    maxValue: dsAlarm.alarmTempSetting.tempDTHigh
                    color: Qt.darker(root.color, Math.abs(1.5))
                }
                QIconLabel {
                    height: param_name.height
                    width: bigMode ? 35 : 25
                    enabled: true
                    icon.icon.name: "/alarm/alarm-off"
                    text: ""
                    icon.icon.color: "red"
                    anchors.right: parent.left
                    anchors.rightMargin: 10
                    anchors.topMargin: 30
                    padding: 2
                    iconSize: width
                    visible: !temp_dt_enabled && parent.visible
                }
            }

            QText {
                id: temp_dt_label
                font.pixelSize: root.labelSize
                text: "\u0394T"
                color: root.color
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }
    }
    function formatTemperature(temp,Label) {
        if (temp === 255  ) return "--";
        if(temp < 30 && Label !== Enumerations.TEMP_T1_LABEL_T_AMB) return lower;
        if(temp > 45 && Label !== Enumerations.TEMP_T1_LABEL_T_AMB) return higher;
        let formattedTemp = unit === Enumerations.TEMP_UNIT_C ? temp : QConverter.unitTempConvert(Enumerations.TEMP_UNIT_F, temp);
        return formattedTemp.toFixed(1);
    }
    function formatDtTemperature(t1, t2, dt) {
        if (dt === 255) return "--";
        if (t1 === lower || t1 === higher || t2 === lower || t2 === higher) return "X";
        if (dt < 0 || dt > 9.99) return "X";
        let formattedDt = unit === Enumerations.TEMP_UNIT_C ? dt : QConverter.unitTempConvert(Enumerations.TEMP_UNIT_F, dt);
        return formattedDt.toFixed(1);
    }
    Connections {
        target: dsAlarm
      //  enabled: root.enabled
        function onAlarmTempSettingChanged(){
            temp_t1_enabled = dsAlarm.getTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_1)
            temp_t2_enabled = dsAlarm.getTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_2)
            temp_dt_enabled = dsAlarm.getTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_DELTA)
        }

        function onActiveAlarmChanged()
        {
            t1AlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.TEMP_PHYS_T1_HIGH)
            t1AlarmHighBlink = dsAlarm.alarmBlink(Enumerations.TEMP_PHYS_T1_HIGH)
            t1AlarmHighLevel = dsAlarm.alarmLevel(Enumerations.TEMP_PHYS_T1_HIGH)
            t1AlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.TEMP_PHYS_T1_LOW)
            t1AlarmLowBlink = dsAlarm.alarmBlink(Enumerations.TEMP_PHYS_T1_LOW)
            t1AlarmLowLevel = dsAlarm.alarmLevel(Enumerations.TEMP_PHYS_T1_LOW)

            temp_1.status = (t1AlarmHighEnabled  || t1AlarmLowEnabled)
            temp_1.alarmColor = t1AlarmLowEnabled ? temp_1.getColor(t1AlarmLowLevel) : temp_1.getColor(t1AlarmHighLevel)


            temp_1_range.isMaxAlarm = t1AlarmHighEnabled
            temp_1_range.isMinAlarm = t1AlarmLowEnabled
            temp_1_range.isMinfreez = !t1AlarmLowBlink
            temp_1_range.isMaxfreez = !t1AlarmHighBlink
            temp_1_range.levelMin = t1AlarmLowLevel
            temp_1_range.levelMax = t1AlarmHighLevel

            t2AlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.TEMP_PHYS_T2_HIGH)
            t2AlarmHighBlink = dsAlarm.alarmBlink(Enumerations.TEMP_PHYS_T2_HIGH)
            t2AlarmHighLevel = dsAlarm.alarmLevel(Enumerations.TEMP_PHYS_T2_HIGH)
            t2AlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.TEMP_PHYS_T2_LOW)
            t2AlarmLowBlink = dsAlarm.alarmBlink(Enumerations.TEMP_PHYS_T2_LOW)
            t2AlarmLowLevel = dsAlarm.alarmLevel(Enumerations.TEMP_PHYS_T2_LOW)

            temp_2.status = (t2AlarmHighEnabled || t2AlarmLowEnabled)
            temp_2.alarmColor = t2AlarmLowEnabled ? temp_2.getColor(t2AlarmLowLevel) : temp_2.getColor(t2AlarmHighLevel)


            temp_2_range.isMaxAlarm = t2AlarmHighEnabled
            temp_2_range.isMinAlarm = t2AlarmLowEnabled
            temp_2_range.isMinfreez = !t2AlarmLowBlink
            temp_2_range.isMaxfreez = !t2AlarmHighBlink
            temp_2_range.levelMin = t2AlarmLowLevel
            temp_2_range.levelMax = t2AlarmHighLevel

            dtAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.TEMP_PHYS_DT_HIGH)
            dtAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.TEMP_PHYS_DT_HIGH)
            dtAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.TEMP_PHYS_DT_HIGH)
            dtAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.TEMP_PHYS_DT_LOW)
            dtAlarmLowBlink = dsAlarm.alarmBlink(Enumerations.TEMP_PHYS_DT_LOW)
            dtAlarmLowLevel = dsAlarm.alarmLevel(Enumerations.TEMP_PHYS_DT_LOW)

            temp_dt.status = (dtAlarmHighEnabled || dtAlarmLowEnabled)
            temp_dt.alarmColor = dtAlarmLowEnabled ? temp_dt.getColor(dtAlarmLowLevel) : temp_dt.getColor(dtAlarmHighLevel)


            temp_dt_range.isMaxAlarm = dtAlarmHighEnabled
            temp_dt_range.isMinAlarm = dtAlarmLowEnabled
            temp_dt_range.isMinfreez = !dtAlarmLowBlink
            temp_dt_range.isMaxfreez = !dtAlarmHighBlink
            temp_dt_range.levelMin = dtAlarmLowLevel
            temp_dt_range.levelMax = dtAlarmHighLevel

        }

        function onTriggered(isReady) {


            temp_1.freeze = t1AlarmHighEnabled ? !t1AlarmHighBlink : !t1AlarmLowBlink
            temp_2.freeze = t2AlarmHighEnabled ? !t2AlarmHighBlink : !t2AlarmLowBlink
            temp_dt.freeze = dtAlarmHighEnabled ? !dtAlarmHighBlink : !dtAlarmLowBlink
            // call blink animations
            temp_1.triggered(isReady)
            temp_1_range.triggered(isReady)

            temp_2.triggered(isReady)
            temp_2_range.triggered(isReady)

            temp_dt.triggered(isReady)
            temp_dt_range.triggered(isReady)
        }
    }
    Connections {
        target: dsTemp
     //   enabled: root.enabled
        function onTempSettingChanged(value) {
            temp_1_label.text = QConverter.tempT1TypeToString(value.t1Label)
            temp_2_label.text = QConverter.tempT2TypeToString(value.t2Label)

            unit = dsTemp.tempSetting.unit
            t1Label=  dsTemp.tempSetting.t1Label
            t2Label=  dsTemp.tempSetting.t2Label
            param_name.smallText = "\u00B0" + QConverter.tempUnitTypeToString(unit);

            let t1Formatted = formatTemperature(t1Value,t1Label);
            let t2Formatted = formatTemperature(t2Value,t2Label);
            let dtFormatted = formatDtTemperature(t1Formatted, t2Formatted, dtValue);

            temp_1.text = t1Formatted;
            temp_2.text = t2Formatted;
            temp_dt.text = dtFormatted;

        }

        function onTempResultChanged(value) {
            t1Value = value.t1
            t2Value = value.t2
            dtValue = value.td

            let t1Formatted = formatTemperature(value.t1,t1Label);
            let t2Formatted = formatTemperature(value.t2,t2Label);
            let dtFormatted = formatDtTemperature(t1Formatted, t2Formatted, value.td);

            temp_1.text = t1Formatted;
            temp_2.text = t2Formatted;
            temp_dt.text = dtFormatted;
        }
    }
}
