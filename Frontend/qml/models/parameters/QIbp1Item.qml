import QtQuick 2.15
import Bedside.Io.Extra 1.15
import QtQuick.Controls.impl 2.15
import QtGraphicalEffects 1.15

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
    property QtObject setting//: ibpchannel === Enumerations.IBP_CHANNEL_1 ? Ibp1Setting : Ibp2Setting
    property int  ibpchannel: Enumerations.IBP_CHANNEL_1
    property int minimumPixelSize: 90
    property bool alightmentCenter: !sys.enabled
    property int lablePixelSize: minimumPixelSize * 0.19
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property int alarmMinPixelSize: root.minimumPixelSize / 3.5
    property int ppvbuttomMargin: 5
    property int pixelSize: minimumPixelSize + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))

    property alias label: param_name
    property int alarmMargin: 10
    property int alarmBottomMargin: 10
    property bool longPressed: false

    property color color: ibpchannel === Enumerations.IBP_CHANNEL_1 ? QConst.IBP1_COLOR : QConst.IBP2_COLOR
    property bool bigMode: false
    property bool enabledIbp1_sys: dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
    property bool enabledIbp1_dia: dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
    property bool enabledIbp1_mean: dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)
    property bool enabledIbp2_sys: dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
    property bool enabledIbp2_dia: dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
    property bool enabledIbp2_mean: dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)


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

    property bool meanAlarmHighEnabled: false
    property bool meanAlarmHighBlink: false
    property int meanAlarmHighLevel: -1
    property bool meanAlarmLowEnabled: false
    property bool meanAlarmLowBlink: false
    property int meanAlarmLowLevel: -1



    Component.onCompleted: {
        root.setting = ibpchannel === Enumerations.IBP_CHANNEL_1 ? Ibp1Setting : Ibp2Setting//resolveSetting(ibpchannel)
    }
    function resolveSetting(channel) {
        return channel === Enumerations.IBP_CHANNEL_1 ? Ibp1Setting : Ibp2Setting
    }
    QMouseArea {
        id: mouseAreaID
        OpenMenu {
            longPressedMode: true
            setting: root.setting
        }
        pressAndHoldInterval: Constants.interval.pressAndHold
        onLongPressedChanged: root.longPressed = longPressed
    }

    QParamLable {
        id: param_name
        minimumPixelSize: root.lablePixelSize
        backgroundColor: root.color
        width: root.lableWidth
        height: root.lableheight
        largText: ibpchannel === Enumerations.IBP_CHANNEL_1 ? qsTr(QConverter.ibpLabelTypeToString(dsIbp.ibp1Setting.label)):qsTr(QConverter.ibpLabelTypeToString(dsIbp.ibp2Setting.label))
        smallText: ibpchannel === Enumerations.IBP_CHANNEL_1 ? qsTr(QConverter.ibpUnitTypeToString(dsIbp.ibp1Setting.unit)) : qsTr(QConverter.ibpUnitTypeToString(dsIbp.ibp2Setting.unit))
        textScale: 0.7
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
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        padding: 2
        anchors.rightMargin: 4
        iconSize: width
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? !enabledIbp1_dia : !enabledIbp2_dia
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
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? !enabledIbp1_sys : !enabledIbp2_sys
    }

    AlarmRangeText {
        id: sys_range
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ?
                     [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(dsIbp.ibp1Setting.label) && enabledIbp1_sys :
                     [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(dsIbp.ibp2Setting.label) && enabledIbp2_sys
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        minValue: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsAlarm.alarmIbp1Setting.ibpSYSLow : dsAlarm.alarmIbp2Setting.ibpSYSLow
        maxValue: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsAlarm.alarmIbp1Setting.ibpSYSHigh : dsAlarm.alarmIbp2Setting.ibpSYSHigh
        color: Qt.darker(root.color, Math.abs(1.5))
    }
    AlarmRangeText {
        id: dia_range
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(
                                                                 dsIbp.ibp1Setting.label) && enabledIbp1_dia : [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(
                                                                 dsIbp.ibp2Setting.label) && enabledIbp2_dia

        minValue: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsAlarm.alarmIbp1Setting.ibpDIALow : dsAlarm.alarmIbp2Setting.ibpDIALow
        maxValue: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsAlarm.alarmIbp1Setting.ibpDIAHigh : dsAlarm.alarmIbp2Setting.ibpDIAHigh

        color: Qt.darker(root.color, Math.abs(1.5))
    }

    Column {
        id: sys_dia_Col
        spacing: -25
        anchors.horizontalCenter: root.alightmentCenter ? undefined : parent.horizontalCenter
        anchors.bottom: root.alightmentCenter ? undefined : parent.bottom
        anchors.centerIn: root.alightmentCenter ? parent : undefined
        anchors.bottomMargin: -5
        Row {
            spacing: 1
            anchors.horizontalCenter: parent.horizontalCenter
            visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(
                                                                     dsIbp.ibp1Setting.label) : [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(
                                                                     dsIbp.ibp2Setting.label)
            enabled: visible
            AlarmText {
                id: sys
                minFontSize: root.minimumPixelSize + Math.round(
                                 Math.sqrt(
                                     parent.width * 0.4 + parent.height * 0.4))
                text: "--"
                color: root.color
                leftPadding: 5
                rightPadding: 8
                heightPadding: 0.35
                radius: 12
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }
            QText {
                minimumPixelSize: root.minimumPixelSize
                font.pixelSize: minimumPixelSize + Math.round(
                                    Math.sqrt(
                                        parent.width * 0.5 + parent.height * 0.5))
                text: " / "
                color: root.color
                font.family: QConst.T_FONT_ANTON
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }

            AlarmText {
                id: dia
                minFontSize: root.minimumPixelSize + Math.round(
                                 Math.sqrt(
                                     parent.width * 0.4 + parent.height * 0.4))
                text: "--"
                color: root.color
                leftPadding: 5
                rightPadding: 8
                heightPadding: 0.36
                radius: 12
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }
        }
        Row {
            spacing: 5
            anchors.horizontalCenter: parent.horizontalCenter
            QText {
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
                minimumPixelSize: root.minimumPixelSize
                font.pixelSize: sys.enabled ? root.pixelSize * 0.6 : root.pixelSize
                text: "("
                color: root.color
                font.family: QConst.T_FONT_ANTON
                z: 0
                AlarmRangeText {
                    id: mean_range
                    anchors.right: parent.left
                    anchors.rightMargin: 25
                    anchors.verticalCenter: parent.verticalCenter
                   // anchors.verticalCenterOffset: bigMode ? -50 : 0
                    visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? enabledIbp1_mean : enabledIbp2_mean
                    spacing: -1
                    minValue: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsAlarm.alarmIbp1Setting.ibpMEANLow : dsAlarm.alarmIbp2Setting.ibpMEANLow
                    maxValue: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsAlarm.alarmIbp1Setting.ibpMEANHigh: dsAlarm.alarmIbp2Setting.ibpMEANHigh

                    color: Qt.darker(root.color, Math.abs(1.5))
                }

                QIconLabel {
                    height: param_name.height
                    width: bigMode ? 35 : 25
                    icon.icon.name: "/alarm/alarm-off"
                    text: ""
                    z: 1
                    icon.icon.color: "red"
                    anchors.right: parent.left
                    anchors.rightMargin: 25
                    anchors.topMargin: 30
                    padding: 2
                    visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? !enabledIbp1_mean : !enabledIbp2_mean
                    smooth: true
                    iconSize: width
                }
            }

            AlarmText {
                id: mean
                minFontSize: sys.enabled ? root.pixelSize * 0.6 : root.pixelSize
                text: "--"
                color: root.color
                leftPadding: 5
                rightPadding: 8
                heightPadding: 0.34
                radius: 10
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }
            QText {
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
                minimumPixelSize: root.minimumPixelSize
                font.pixelSize: sys.enabled ? root.pixelSize * 0.6 : root.pixelSize
                text: ")"
                color: root.color
                font.family: QConst.T_FONT_ANTON
            }
        }
    }

    Row {
        anchors.left: parent.left
        anchors.leftMargin: 15
        anchors.bottom: parent.bottom
        anchors.bottomMargin: ppvbuttomMargin
        spacing: 10
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsIbp.ibp1Setting.ppvMeasurement
                                                             && dsIbp.ibp1Setting.label === Enumerations.IBP_LABEL_ART : dsIbp.ibp2Setting.ppvMeasurement
                                                             && dsIbp.ibp2Setting.label === Enumerations.IBP_LABEL_ART
        opacity: visible ? 1 : 0
        scale: visible ? 1 : 0.9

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
        QText {
            font.pixelSize: root.minimumPixelSize * 0.2 + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
            font.letterSpacing: 1.2
            text: "%PPV"
            font.family: QConst.T_FONT_ANTON
            color: root.color
            anchors.bottom: parent.bottom
        }
        QText {
            id: ppv
            font.pixelSize: root.minimumPixelSize * 0.45 + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
            font.letterSpacing: 1.2
            text: "--"
            font.family: QConst.T_FONT_ANTON
            color: root.color
        }
    }
    Row {
        anchors.right: parent.right
        anchors.rightMargin: 15
        anchors.bottom: parent.bottom
        anchors.bottomMargin: ppvbuttomMargin
        spacing: 10
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsIbp.ibp1Setting.showPr : dsIbp.ibp2Setting.showPr
        opacity: visible ? 1 : 0
        scale: visible ? 1 : 0.90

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

        QText {
            font.pixelSize: root.minimumPixelSize * 0.2 + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
            font.letterSpacing: 1.2
            text: qsTr("PR ")+ mytrans.emptyString
            font.family: QConst.T_FONT_ANTON
            color: root.color
            anchors.bottom: parent.bottom
        }
        QText {
            id: pr
            font.pixelSize: root.minimumPixelSize * 0.45 + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
            font.letterSpacing: 1.2
            text: "--"
            font.family: QConst.T_FONT_ANTON
            color: root.color
        }
    }

    Image {
        id: heart_icon
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.topMargin: 10
        anchors.rightMargin: 10
        width: 28
        height: 28
        source: "qrc:/icons/iconpack/scalable/heart.svg"
        sourceSize: Qt.size(28, 28)
        smooth: true
        cache: true
        //antialiasing: true
        visible: false

        ColorOverlay {
            //antialiasing: true
            anchors.fill: heart_icon
            source: heart_icon
            color: root.color
        }

        SequentialAnimation {
            id: heart_anim
            running: false

            NumberAnimation {
                target: heart_icon
                property: "scale"
                easing.type: Easing.Linear
                from: 1
                to: 0.5
                duration: 25
                easing.amplitude: 0
                easing.period: 0
            }

            NumberAnimation {
                target: heart_icon
                property: "scale"
                easing.type: Easing.Linear
                from: 0.5
                to: 1
                duration: 25
                easing.amplitude: 0
                easing.period: 0
            }
        }
    }

    Connections {
        target: dsAlarm
      //  enabled: root.enabled
        function onIbp1EnableChanged(){
            if(ibpchannel == Enumerations.IBP_CHANNEL_1){
                enabledIbp1_sys = dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
                enabledIbp1_dia = dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
                enabledIbp1_mean = dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)
            }
        }
        function onIbp2EnableChanged(){
            if(ibpchannel == Enumerations.IBP_CHANNEL_2){
                enabledIbp2_sys = dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
                enabledIbp2_dia = dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
                enabledIbp2_mean = dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)
            }
        }
        function onActiveAlarmChanged()
        {

            if(ibpchannel == Enumerations.IBP_CHANNEL_1){
                sysAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_SYS_HIGH)
                sysAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_SYS_HIGH)
                sysAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_SYS_HIGH)
                sysAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_SYS_LOW)
                sysAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_SYS_LOW)
                sysAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_SYS_LOW)

                sys.status = (sysAlarmHighEnabled || sysAlarmLowEnabled)
                sys.alarmColor = sysAlarmLowEnabled ? sys.getColor(sysAlarmLowLevel) : sys.getColor(sysAlarmHighLevel)


                sys_range.isMaxAlarm = sysAlarmHighEnabled
                sys_range.isMinAlarm = sysAlarmLowEnabled
                sys_range.isMinfreez = !sysAlarmLowBlink
                sys_range.isMaxfreez = !sysAlarmHighBlink
                sys_range.levelMin = sysAlarmLowLevel
                sys_range.levelMax = sysAlarmHighLevel

                diaAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_DIA_HIGH)
                diaAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_DIA_HIGH)
                diaAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_DIA_HIGH)
                diaAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_DIA_LOW)
                diaAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_DIA_LOW)
                diaAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_DIA_LOW)

                dia.status = (diaAlarmHighEnabled || diaAlarmLowEnabled)
                dia.alarmColor = diaAlarmLowEnabled ? dia.getColor(diaAlarmLowLevel) : dia.getColor(diaAlarmHighLevel)


                dia_range.isMaxAlarm = diaAlarmHighEnabled
                dia_range.isMinAlarm = diaAlarmLowEnabled
                dia_range.isMinfreez = !diaAlarmLowBlink
                dia_range.isMaxfreez = !diaAlarmHighBlink
                dia_range.levelMin = diaAlarmLowLevel
                dia_range.levelMax = diaAlarmHighLevel


                meanAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_MEAN_HIGH)
                meanAlarmHighBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_MEAN_HIGH)
                meanAlarmHighLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_MEAN_HIGH)
                meanAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_MEAN_LOW)
                meanAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_MEAN_LOW)
                meanAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_MEAN_LOW)

                mean.status = (meanAlarmHighEnabled || meanAlarmLowEnabled)
                mean.alarmColor = meanAlarmLowEnabled ? mean.getColor(meanAlarmLowLevel) : mean.getColor(meanAlarmHighLevel)

                mean_range.isMaxAlarm = meanAlarmHighEnabled
                mean_range.isMinAlarm = meanAlarmLowEnabled
                mean_range.isMinfreez = !meanAlarmLowBlink
                mean_range.isMaxfreez = !meanAlarmHighBlink
                mean_range.levelMin = meanAlarmLowLevel
                mean_range.levelMax = meanAlarmHighLevel

            }
            if(ibpchannel == Enumerations.IBP_CHANNEL_2){
                sysAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_SYS_HIGH)
                sysAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_SYS_HIGH)
                sysAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_SYS_HIGH)
                sysAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_SYS_LOW)
                sysAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_SYS_LOW)
                sysAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_SYS_LOW)

                sys.status = (sysAlarmHighEnabled || sysAlarmLowEnabled)
                sys.alarmColor = sysAlarmLowEnabled ? sys.getColor(sysAlarmLowLevel) : sys.getColor(sysAlarmHighLevel)


                sys_range.isMaxAlarm = sysAlarmHighEnabled
                sys_range.isMinAlarm = sysAlarmLowEnabled
                sys_range.isMinfreez = !sysAlarmLowBlink
                sys_range.isMaxfreez = !sysAlarmHighBlink
                sys_range.levelMin = sysAlarmLowLevel
                sys_range.levelMax = sysAlarmHighLevel

                diaAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_DIA_HIGH)
                diaAlarmHighBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_DIA_HIGH)
                diaAlarmHighLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_DIA_HIGH)
                diaAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_DIA_LOW)
                diaAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_DIA_LOW)
                diaAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_DIA_LOW)

                dia.status = (diaAlarmHighEnabled || diaAlarmLowEnabled)
                dia.alarmColor = diaAlarmLowEnabled ? dia.getColor(diaAlarmLowLevel) : dia.getColor(diaAlarmHighLevel)


                dia_range.isMaxAlarm = diaAlarmHighEnabled
                dia_range.isMinAlarm = diaAlarmLowEnabled
                dia_range.isMinfreez = !diaAlarmLowBlink
                dia_range.isMaxfreez = !diaAlarmHighBlink
                dia_range.levelMin = diaAlarmLowLevel
                dia_range.levelMax = diaAlarmHighLevel


                meanAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_MEAN_HIGH)
                meanAlarmHighBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_MEAN_HIGH)
                meanAlarmHighLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_MEAN_HIGH)
                meanAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_MEAN_LOW)
                meanAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_MEAN_LOW)
                meanAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_MEAN_LOW)

                mean.status = (meanAlarmHighEnabled || meanAlarmLowEnabled)
                mean.alarmColor = meanAlarmLowEnabled ? mean.getColor(meanAlarmLowLevel) : mean.getColor(meanAlarmHighLevel)

                mean_range.isMaxAlarm = meanAlarmHighEnabled
                mean_range.isMinAlarm = meanAlarmLowEnabled
                mean_range.isMinfreez = !meanAlarmLowBlink
                mean_range.isMaxfreez = !meanAlarmHighBlink
                mean_range.levelMin = meanAlarmLowLevel
                mean_range.levelMax = meanAlarmHighLevel
            }
        }

        function onTriggered(isReady) {
            if(ibpchannel == Enumerations.IBP_CHANNEL_1){

                sys.freeze = sysAlarmHighEnabled ? !sysAlarmHighBlink : !sysAlarmLowBlink
                dia.freeze = diaAlarmHighEnabled ? !diaAlarmHighBlink : !diaAlarmLowBlink
                mean.freeze = meanAlarmHighEnabled ? !meanAlarmHighBlink : !meanAlarmLowBlink
                // call blink animations
                sys.triggered(isReady)
                sys_range.triggered(isReady)

                dia.triggered(isReady)
                dia_range.triggered(isReady)

                mean.triggered(isReady)
                mean_range.triggered(isReady)
            }

            if(ibpchannel == Enumerations.IBP_CHANNEL_2){

                sys.freeze = sysAlarmHighEnabled ? !sysAlarmHighBlink : !sysAlarmLowBlink
                dia.freeze = diaAlarmHighEnabled ? !diaAlarmHighBlink : !diaAlarmLowBlink
                mean.freeze = meanAlarmHighEnabled ? !meanAlarmHighBlink : !meanAlarmLowBlink
                // call blink animations
                sys.triggered(isReady)
                sys_range.triggered(isReady)

                dia.triggered(isReady)
                dia_range.triggered(isReady)

                mean.triggered(isReady)
                mean_range.triggered(isReady)
            }

        }
    }

    Connections {
        target: dsIbp
      //  enabled: root.enabled
        function onIbp1ResultChanged(value) {
            if(ibpchannel == Enumerations.IBP_CHANNEL_1){
                switch (value.sys) {
                case QConst.T_IBP_BLANK_NUMBER:
                case QConst.T_IBP_INVALID_NUMBER:
                    sys.text = "--"
                    break
                default:
                    var sysValue = QConverter.unitPressureConvert(
                                Enumerations.IBP_UNIT_mmHg, dsIbp.ibp1Setting.unit,
                                value.sys)
                    if (dsIbp.ibp1Setting.unit === Enumerations.IBP_UNIT_KPa) {
                        if (JSUtils.hasDecimalPoint(sysValue) === false) {
                            sysValue = JSUtils.addZeroPoint(sysValue)
                        }
                    }
                    sys.text = sysValue
                    break
                }

                switch (value.dia) {
                case QConst.T_IBP_BLANK_NUMBER:
                    dia.text = "--"
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    dia.text = "--"
                    break
                default:
                    var diaValue = QConverter.unitPressureConvert(
                                Enumerations.IBP_UNIT_mmHg, dsIbp.ibp1Setting.unit,
                                value.dia)
                    if (dsIbp.ibp1Setting.unit === Enumerations.IBP_UNIT_KPa) {
                        if (JSUtils.hasDecimalPoint(diaValue) === false) {
                            diaValue = JSUtils.addZeroPoint(diaValue)
                        }
                    }
                    dia.text = diaValue
                    break
                }

                switch (value.mean) {
                case QConst.T_IBP_BLANK_NUMBER:
                case QConst.T_IBP_INVALID_NUMBER:
                    mean.text = "--"
                    break
                default:
                    var meanValue = QConverter.unitPressureConvert(
                                Enumerations.IBP_UNIT_mmHg, dsIbp.ibp1Setting.unit,
                                value.mean)

                    if (dsIbp.ibp1Setting.unit === Enumerations.IBP_UNIT_KPa) {
                        if (JSUtils.hasDecimalPoint(meanValue) === false) {
                            meanValue = JSUtils.addZeroPoint(meanValue)
                        }
                    }
                    mean.text = meanValue
                    break
                }

                switch (value.ppv) {
                case QConst.T_IBP_BLANK_NUMBER:
                    ppv.text = "--"
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    ppv.text = "--"
                    break
                default:
                    ppv.text = ("%1".arg(value.ppv))
                    break
                }

                switch (value.rtoR) {
                case QConst.T_IBP_BLANK_NUMBER:
                    pr.text = " "
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    pr.text = "--"
                    break
                default:
                    pr.text = value.rtoR
                    break
                }

                if (value.beatSet && heart_icon.visible)
                    heart_anim.restart()
            }
        }

        function onIbp2ResultChanged(value) {
            if(ibpchannel == Enumerations.IBP_CHANNEL_2){
                switch (value.sys) {
                case QConst.T_IBP_BLANK_NUMBER:
                case QConst.T_IBP_INVALID_NUMBER:
                    sys.text = "--"
                    break
                default:
                    var sysValue = QConverter.unitPressureConvert(
                                Enumerations.IBP_UNIT_mmHg, dsIbp.ibp2Setting.unit,
                                value.sys)
                    if (dsIbp.ibp2Setting.unit === Enumerations.IBP_UNIT_KPa) {
                        if (JSUtils.hasDecimalPoint(sysValue) === false) {
                            sysValue = JSUtils.addZeroPoint(sysValue)
                        }
                    }
                    sys.text = sysValue
                    break
                }

                switch (value.dia) {
                case QConst.T_IBP_BLANK_NUMBER:
                    dia.text = "--"
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    dia.text = "--"
                    break
                default:
                    var diaValue = QConverter.unitPressureConvert(
                                Enumerations.IBP_UNIT_mmHg, dsIbp.ibp2Setting.unit,
                                value.dia)
                    if (dsIbp.ibp2Setting.unit === Enumerations.IBP_UNIT_KPa) {
                        if (JSUtils.hasDecimalPoint(diaValue) === false) {
                            diaValue = JSUtils.addZeroPoint(diaValue)
                        }
                    }
                    dia.text = diaValue
                    break
                }

                switch (value.mean) {
                case QConst.T_IBP_BLANK_NUMBER:
                case QConst.T_IBP_INVALID_NUMBER:
                    mean.text = "--"
                    break
                default:
                    var meanValue = QConverter.unitPressureConvert(
                                Enumerations.IBP_UNIT_mmHg, dsIbp.ibp2Setting.unit,
                                value.mean)

                    if (dsIbp.ibp2Setting.unit === Enumerations.IBP_UNIT_KPa) {
                        if (JSUtils.hasDecimalPoint(meanValue) === false) {
                            meanValue = JSUtils.addZeroPoint(meanValue)
                        }
                    }
                    mean.text = meanValue
                    break
                }

                switch (value.ppv) {
                case QConst.T_IBP_BLANK_NUMBER:
                    ppv.text = "--"
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    ppv.text = "--"
                    break
                default:
                    ppv.text = ("%1".arg(value.ppv))
                    break
                }

                switch (value.rtoR) {
                case QConst.T_IBP_BLANK_NUMBER:
                    pr.text = " "
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    pr.text = "--"
                    break
                default:
                    pr.text = value.rtoR
                    break
                }

                if (value.beatSet && heart_icon.visible)
                    heart_anim.restart()
            }
        }

    }
}
