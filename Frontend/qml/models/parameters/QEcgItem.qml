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
    property int lableheight: 27
    property alias label: param_name
    property bool longPressed: false
    property int alarmleftMargin: 10
    property int alarmMinPixelSize: root.minimumPixelSize / 5.5

    property color color: QConst.ECG_COLOR
    property bool bigMode: false

    signal doubleClicked

    property var ecgValue: QConst.T_ECG_INVALID_NUMBER
    property var spo2Value: QConst.T_SPO2_INVALID_NUMBER
    property var ibpValue: QConst.T_IBP_INVALID_NUMBER
    property var ibp2Value: QConst.T_IBP_INVALID_NUMBER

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
        updateHeartRate()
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
        largText: qsTr("ECG") + mytrans.emptyString
        smallText: qsTr("bpm") + mytrans.emptyString
        textScale: 0.7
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
        anchors.verticalCenterOffset:
            bigMode ? -50 : (rateSourceLabel.visible ? -8 : 0)

        minFontSize: root.minimumPixelSize + Math.round(
            Math.sqrt(parent.width * 0.5 + parent.height * 0.5)
        )

        color: root.color
        leftPadding: 5
        rightPadding: 8
        heightPadding: 0.36
        radius: 12
        z: 1
    }
    QText {
        id: rateSourceLabel

        // Page 3: beside the number.
        anchors.left: root.bigMode ? hr.right : undefined
        anchors.leftMargin: root.bigMode ? 8 : 0
        anchors.verticalCenter: root.bigMode
            ? hr.verticalCenter
            : undefined

        // Other pages: at the bottom of the panel.
        anchors.bottom: root.bigMode ? undefined : parent.bottom
        anchors.bottomMargin: root.bigMode ? 0 : 4
        anchors.horizontalCenter: root.bigMode
            ? undefined
            : parent.horizontalCenter

        width: root.bigMode
            ? Math.max(0, root.width - hr.x - hr.width - 12)
            : Math.max(0, Math.min(implicitWidth, root.width - 8))

        horizontalAlignment: root.bigMode
            ? Text.AlignLeft
            : Text.AlignHCenter

        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.NoWrap
        fontSizeMode: Text.HorizontalFit
        minimumPixelSize: Math.min(10, root.lablePixelSize)

        color: hr.color
        font.pixelSize: root.lablePixelSize

        visible: false
        text: ""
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

        ColorOverlay {
            anchors.fill: heart_icon
            source: heart_icon
            color: hr.color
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
            text: qsTr("Pace %1".arg(
                           dsEcg.ecgSetting.paceDetect ? "On" : "Off"))
                  + mytrans.emptyString
            minimumPixelSize: 12
            font.pixelSize: minimumPixelSize + Math.round(
                                Math.sqrt(parent.width * 0.2
                                          + parent.height * 0.2))
            color: root.color
        }

        QIconLabel {
            id: st
            property int minimumPixelSize: 10
            color: "transparent"
            icon.icon.name: "/alarm/alarm-off"
            icon.icon.color: "red"
            icon.color: root.color
            width: 130

            text: "ST-%1:%2(mV)"
                .arg(QConverter.ecgLeadTypeToString(dsEcg.ecgSetting.lead))
                .arg(dsEcg.ecgSetting.stAnalyze
                     ? dsEcg.stValue[dsEcg.ecgSetting.lead] === 9999
                       ? "--"
                       : dsEcg.stValue[dsEcg.ecgSetting.lead].toFixed(2)
                     : "OFF")

            iconSize: parent.width * 0.18
            elevationEffect: false
            visible: dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_3
                     && dsEcg.ecgSetting.stAnalyze
            fontSize: minimumPixelSize + Math.round(
                          Math.sqrt(parent.width * 0.2
                                    + parent.height * 0.2))
        }

        QIconLabel {
            id: pvcs
            property int minimumPixelSize: 10
            color: "transparent"
            icon.icon.name: "/alarm/alarm-off"
            icon.icon.color: "red"
            text: qsTr("PVCs OFF") + mytrans.emptyString
            iconSize: parent.width * 0.18
            elevationEffect: false
            visible: false
            fontSize: minimumPixelSize + Math.round(
                          Math.sqrt(parent.width * 0.2
                                    + parent.height * 0.2))
        }
    }

    AlarmRangeText {
        id: range_hr
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        enabled: dsAlarm.getEcgEnable(
                     Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR)
        visible: enabled
        color: Qt.darker(hr.color, Math.abs(1.5))
        minValue: dsAlarm.alarmEcgSetting.bradyRate
        maxValue: dsAlarm.alarmEcgSetting.tachyRate
    }

    Connections {
        target: dsAlarm

        function onAlarmEcgSettingChanged() {
            range_hr.enabled = dsAlarm.getEcgEnable(
                        Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR)
        }

        function onActiveAlarmChanged() {
            hrHighEnabled = dsAlarm.alarmEnabled(
                        Enumerations.ECG_PHYS_HR_HIGH)
            hrHighBlink = dsAlarm.alarmBlink(
                        Enumerations.ECG_PHYS_HR_HIGH)
            hrHighLevel = dsAlarm.alarmLevel(
                        Enumerations.ECG_PHYS_HR_HIGH)

            hrLowEnabled = dsAlarm.alarmEnabled(
                        Enumerations.ECG_PHYS_HR_LOW)
            hrLowBlink = dsAlarm.alarmBlink(
                        Enumerations.ECG_PHYS_HR_LOW)
            hrLowLevel = dsAlarm.alarmLevel(
                        Enumerations.ECG_PHYS_HR_LOW)

            asysEnabled = dsAlarm.alarmEnabled(
                        Enumerations.ARR_PHYS_ASYSTOLE)
            asysBlink = dsAlarm.alarmBlink(
                        Enumerations.ARR_PHYS_ASYSTOLE)
            asysLevel = dsAlarm.alarmLevel(
                        Enumerations.ARR_PHYS_ASYSTOLE)

            hr.status = hrHighEnabled || hrLowEnabled || asysEnabled

            hr.alarmColor = hrLowEnabled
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
            hr.freeze = hrHighEnabled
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

        function onEcgSettingChanged() {
            heart_anim.stop()
            heart_icon.scale = 1
            updateHeartRate()
        }

        function onHeartBeatChanged(value) {
            // Ignore the initial property value.
            if (value.counter <= 0)
                return

            var activeSource = activeHeartRateSource()

            if (activeSource !== -1 && value.source === activeSource)
                heart_anim.restart()
        }

        function onEcgParamResultChanged(value) {
            ecgValue = value.heartRate

            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO ||
                dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_ECG) {
                updateHeartRate()
            }

            if (value.pvc !== pvcs.text) {
                pvcs.text = "PVCs %1".arg(value.pvc)
            }
        }
    }

    Connections {
        target: dsSpo2

        function onSpo2ParamResultChanged(value) {
            spo2Value = value.pr

            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO ||
                dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_SPO2) {
                updateHeartRate()
            }
        }
    }

    Connections {
        target: dsIbp

        function onIbp1ResultChanged(value) {
            ibpValue = validIbpRate(value.rtoR)
                    ? value.rtoR : QConst.T_IBP_INVALID_NUMBER

            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO ||
                dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_IBP1) {
                updateHeartRate()
            }
        }

        function onIbp2ResultChanged(value) {
            ibp2Value = validIbpRate(value.rtoR)
                    ? value.rtoR : QConst.T_IBP_INVALID_NUMBER

            if (dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_AUTO ||
                dsEcg.ecgSetting.source === Enumerations.ECG_SOURCE_IBP2) {
                updateHeartRate()
            }
        }
    }

    function validIbpRate(value) {
        return value !== undefined && value !== null &&
                value !== QConst.T_IBP_INVALID_NUMBER &&
                value !== QConst.T_IBP_BLANK_NUMBER
    }

    function activeHeartRateSource() {
        return QConst.selectHeartRateSource(
            dsEcg.ecgSetting.source,
            ecgValue,
            spo2Value,
            ibpValue,
            ibp2Value
        )
    }

    function updateHeartRate() {
        var active = activeHeartRateSource()
        var requested = dsEcg.ecgSetting.source

        var displaySource = active !== -1
                ? active
                : (requested === Enumerations.ECG_SOURCE_AUTO
                   ? Enumerations.ECG_SOURCE_ECG
                   : requested)

        var names = [
            "Auto",
            "ECG",
            "SpO2",
            "IBP1",
            "IBP2"
        ]

        rateSourceLabel.visible = displaySource === Enumerations.ECG_SOURCE_SPO2
                || displaySource === Enumerations.ECG_SOURCE_IBP1
                || displaySource === Enumerations.ECG_SOURCE_IBP2

        rateSourceLabel.text = rateSourceLabel.visible
                ? "Source: " + names[displaySource]
                : ""

        hr.text =
                active === Enumerations.ECG_SOURCE_ECG
                ? ecgValue
                : active === Enumerations.ECG_SOURCE_SPO2
                  ? spo2Value
                  : active === Enumerations.ECG_SOURCE_IBP1
                    ? ibpValue
                    : active === Enumerations.ECG_SOURCE_IBP2
                      ? ibp2Value
                      : "--"

        hr.color =
                displaySource === Enumerations.ECG_SOURCE_SPO2
                ? QConst.SPO2_COLOR
                : displaySource === Enumerations.ECG_SOURCE_IBP1
                  ? QConst.IBP1_COLOR
                  : displaySource === Enumerations.ECG_SOURCE_IBP2
                    ? QConst.IBP2_COLOR
                    : QConst.ECG_COLOR

        if (active === -1) {
            heart_anim.stop()
            heart_icon.scale = 1
        }
    }
}
