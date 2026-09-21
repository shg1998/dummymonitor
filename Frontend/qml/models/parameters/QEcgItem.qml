//import QtMultimedia 5.15
import QtQuick 2.15
//import QtQuick.Controls 2.15
//import QtQuick.Controls.impl 2.15
import QtGraphicalEffects 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/style"
import "qrc:/setting"

Item {
    id: root
    enabled: false
    width: parent.width
    height: parent.height
    property QtObject setting
    property int minimumPixelSize: 100
    property int lablePixelSize: minimumPixelSize * 0.145
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property alias label: param_name
    property bool longPressed: false
    property int alarmleftMargin: 10
    property int alarmMinPixelSize: root.minimumPixelSize / 5.5

    property color color: QConst.ECG_COLOR
    property bool bigMode: false
    signal doubleClicked

    property var  ecgValue: QConst.T_ECG_INVALID_NUMBER
    property var  spo2Value: QConst.T_SPO2_INVALID_NUMBER
    property var  ibpValue: QConst.T_IBP_INVALID_NUMBER
    property var  ibp2Value: QConst.T_IBP_INVALID_NUMBER

    property bool hrHighEnabled: false
    property bool hrHighBlink: false
    property int hrHighLevel: -1

    property bool hrLowEnabled: false
    property bool hrLowBlink: false
    property int hrLowLevel: -1

    property bool asysEnabled: false
    property bool asysBlink: false
    property int asysLevel: -1

    Component.onCompleted: {
        root.setting = EcgSetting
    }

    QMouseArea {
        pressAndHoldInterval: Constants.interval.pressAndHold
        onDoubleClicked: root.doubleClicked()
        onLongPressedChanged: root.longPressed = longPressed

        OpenMenu {
            id: menu
            longPressedMode: true
            setting: root.setting
        }
    }

    QParamLable {
        id: param_name
        minimumPixelSize: root.lablePixelSize
        backgroundColor: root.color
        width: root.lableWidth
        height: root.lableheight
        largText: qsTr("ECG")+ mytrans.emptyString
        smallText: qsTr("bpm")+ mytrans.emptyString
        textScale: 0.7

//        Behavior on backgroundColor {
//            ColorAnimation {
//                duration: 100
//            }
//        }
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
        visible: !range_hr.enabled
    }

    AlarmText {
        id: hr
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
      //  antialiasing: true

        ColorOverlay {
          //  antialiasing: true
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
                duration: 30
                easing.amplitude: 0
                easing.period: 0
            }

            NumberAnimation {
                target: heart_icon
                property: "scale"
                easing.type: Easing.Linear
                from: 0.5
                to: 1
                duration: 30
                easing.amplitude: 0
                easing.period: 0
            }
        }
    }

    Column {
        anchors.top: heart_icon.bottom
        anchors.topMargin: 10
        anchors.right: parent.right
        anchors.rightMargin: 5
        spacing: -8
        height: parent.height * 0.8

        QText {
            id: txtpace
            leftPadding: 10
            bottomPadding: 10
            text: qsTr("Pace %1".arg(dsEcg.ecgSetting.paceDetect ? "On" : "Off")) + mytrans.emptyString
            minimumPixelSize: 12
            font.pixelSize: minimumPixelSize + Math.round(
                                Math.sqrt(
                                    parent.width * 0.2 + parent.height * 0.2))
            color: root.color
        }

        QIconLabel {
            id: st
            property int minimumPixelSize: 10
            color: "transparent"
            icon.icon.name: "/alarm/alarm-off"
            icon.icon.color: "red"
            icon.color: root.color
            width:130
            text: "ST-%1:%2(mV)".arg(QConverter.ecgLeadTypeToString(dsEcg.ecgSetting.lead)).arg(
                      dsEcg.ecgSetting.stAnalyze ? dsEcg.stValue[dsEcg.ecgSetting.lead] === 9999 ? "--" : dsEcg.stValue[dsEcg.ecgSetting.lead].toFixed(2) : "OFF")

            iconSize: parent.width * 0.18
            elevationEffect: false
            visible: dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_3 && dsEcg.ecgSetting.stAnalyze ? true : false
            fontSize: minimumPixelSize + Math.round(
                          Math.sqrt(parent.width * 0.2 + parent.height * 0.2))
        }

        QIconLabel {
            id: pvcs
            property int minimumPixelSize: 10
            color: "transparent"
            icon.icon.name: "/alarm/alarm-off"
            icon.icon.color: "red"
            text: qsTr("PVCs OFF")+ mytrans.emptyString
            iconSize: parent.width * 0.18
            elevationEffect: false
            visible: false
            fontSize: minimumPixelSize + Math.round(
                          Math.sqrt(parent.width * 0.2 + parent.height * 0.2))
        }
    }

    AlarmRangeText {
        id: range_hr
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        enabled: dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR)
        visible: enabled
        color: Qt.darker(root.color, Math.abs(1.5))
        minValue: dsAlarm.alarmEcgSetting.bradyRate
        maxValue: dsAlarm.alarmEcgSetting.tachyRate
    }
    Connections {
        target: dsAlarm
      //  enabled: root.enabled
        function onAlarmEcgSettingChanged() {
            range_hr.enabled = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR)

        }
        function onActiveAlarmChanged()
        {
            hrHighEnabled =
                    dsAlarm.alarmEnabled(
                        Enumerations.ECG_PHYS_HR_HIGH)

            hrHighBlink =
                    dsAlarm.alarmBlink(
                        Enumerations.ECG_PHYS_HR_HIGH)

            hrHighLevel =
                    dsAlarm.alarmLevel(
                        Enumerations.ECG_PHYS_HR_HIGH)

            hrLowEnabled =
                    dsAlarm.alarmEnabled(
                        Enumerations.ECG_PHYS_HR_LOW)

            hrLowBlink =
                    dsAlarm.alarmBlink(
                        Enumerations.ECG_PHYS_HR_LOW)

            hrLowLevel =
                    dsAlarm.alarmLevel(
                        Enumerations.ECG_PHYS_HR_LOW)

            asysEnabled =
                    dsAlarm.alarmEnabled(
                        Enumerations.ARR_PHYS_ASYSTOLE)

            asysBlink =
                    dsAlarm.alarmBlink(
                        Enumerations.ARR_PHYS_ASYSTOLE)

            asysLevel =
                    dsAlarm.alarmLevel(
                        Enumerations.ARR_PHYS_ASYSTOLE)

            hr.status =
                    hrHighEnabled ||
                    hrLowEnabled ||
                    asysEnabled

            hr.alarmColor =
                    hrLowEnabled
                    ? hr.getColor(hrLowLevel)
                    : hrHighEnabled
                      ? hr.getColor(hrHighLevel)
                      : hr.getColor(asysLevel)

            range_hr.isMaxAlarm = hrHighEnabled
            range_hr.isMinAlarm = hrLowEnabled

            range_hr.levelMax = hrHighLevel
            range_hr.levelMin = hrLowLevel
        }
        function onTriggered(isReady) {
            hr.freeze =
                    hrHighEnabled
                    ? !hrHighBlink
                    : hrLowEnabled
                      ? !hrLowBlink
                      : !asysBlink

            range_hr.isMaxfreez = !hrHighBlink
            range_hr.isMinfreez = !hrLowBlink

            hr.triggered(isReady)
            range_hr.triggered(isReady)
        }
    }
    Connections {
        target: dsEcg
      //  enabled: root.enabled
        function onEcgParamResultChanged(value) {
            ecgValue = value.heartRate
            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO || dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_ECG) {
                updateHeartRate()
            }
            if (value.pvc !== pvcs.text) {
                pvcs.text = "PVCs %1".arg(value.pvc);
            }
            if (value.beatSet) {
                heart_anim.restart()
            }
        }

    }

    Connections {
        target: dsSpo2
      //  enabled: root.enabled
        function onSpo2ParamResultChanged(value) {
            spo2Value = value.pr
            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO || dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_SPO2) {
                updateHeartRate()
            }
        }
    }

    Connections {
        target: dsIbp
      //  enabled: root.enabled
        function onIbp1ResultChanged(value) {
            if (value.pulseRate !== undefined && value.pulseRate !== null) {
                ibpValue = value.pulseRate
            } else {
                ibpValue = QConst.T_IBP_INVALID_NUMBER
            }
            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO || dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_IBP1) {
                updateHeartRate()
            }
        }
        function onIbp2ResultChanged(value) {
            if (value.pulseRate !== undefined && value.pulseRate !== null) {
                ibp2Value = value.pulseRate
            } else {
                ibp2Value = QConst.T_IBP_INVALID_NUMBER
            }
            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO || dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_IBP2) {
                updateHeartRate()
            }
        }
    }

    function updateHeartRate() {


        var source = dsEcg.ecgSetting.source


        if (source === Enumerations.ECG_SOURCE_ECG || source === Enumerations.ECG_SOURCE_AUTO) {
            if (ecgValue !== QConst.T_ECG_INVALID_NUMBER) {
                hr.text = ecgValue;
                hr.color = QConst.ECG_COLOR
            } else if (spo2Value !== QConst.T_SPO2_INVALID_NUMBER) {
                hr.text = spo2Value;
                hr.color = QConst.SPO2_COLOR
            } else if (ibpValue !== QConst.T_IBP_INVALID_NUMBER) {
                hr.text = ibpValue;
                hr.color = QConst.IBP1_COLOR
            } else if (ibp2Value !== QConst.T_IBP_INVALID_NUMBER) {
                hr.text = ibp2Value;
                hr.color = QConst.IBP2_COLOR
            }else {
                hr.text = "--";
                hr.color = QConst.ECG_COLOR
            }
        }
        else if (source === Enumerations.ECG_SOURCE_SPO2) {
            hr.text = (spo2Value === QConst.T_SPO2_INVALID_NUMBER) ? "--" : spo2Value;
            hr.color = QConst.SPO2_COLOR
        }
        else if (source === Enumerations.ECG_SOURCE_IBP1) {
            hr.text = (ibpValue === QConst.T_IBP_INVALID_NUMBER) ? "--" : ibpValue;
            hr.color = QConst.IBP1_COLOR
        }

    }

}



