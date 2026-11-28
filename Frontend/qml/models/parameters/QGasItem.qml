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
    property real paramScale: 0.15
    property int lablePixelSize: minimumPixelSize * 0.135
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property alias label: param_name
    property bool longPressed: false
    property int min: 12
    property int max: 16
    property int alarmleftMargin: 10
    property int alarmMinPixelSize: root.minimumPixelSize / 5.5

    property color color: QConst.GAS_COLOR
    property bool bigMode: false

    property bool etco2AlarmHighEnabled: false
    property bool etco2AlarmHighBlink: false
    property int etco2AlarmHighLevel: -1
    property bool etco2AlarmLowEnabled: false
    property bool etco2AlarmLowBlink: false
    property int etco2AlarmLowLevel: -1


    Component.onCompleted: {
       root.setting = GasSetting
    }

    QMouseArea {
        // change this with tap handler
        id: gasmousearea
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
        largText: qsTr("CO2")+ mytrans.emptyString
        smallText: qsTr(QConverter.gasCO2UnitTypeToString(dsGas.gasSetting.co2Unit))+ mytrans.emptyString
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
        visible: !gas_range.visible
    }

    AlarmRangeText {
        id: gas_range
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        anchors.leftMargin: 5
        enabled: dsAlarm.getGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_EtCO2)
        visible: enabled
        color: Qt.darker(root.color, Math.abs(1.5))
        minValue: dsGas.gasSetting.co2Unit === Enumerations.GAS_CO2_UNIT_mmHg
                  ? Math.round(dsAlarm.alarmGasSetting.etCo2Low).toString()
                  : dsAlarm.alarmGasSetting.etCo2Low.toFixed(1)
        maxValue: dsGas.gasSetting.co2Unit === Enumerations.GAS_CO2_UNIT_mmHg
                  ? Math.round(dsAlarm.alarmGasSetting.etCo2High).toString()
                  : dsAlarm.alarmGasSetting.etCo2High.toFixed(1)
    }

    AlarmText {
        id: co2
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

    QText {
        id: co2_et_label
        text: "Et"
        font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
        font.family: QConst.T_FONT_ANTON
        color: root.color
        anchors.right: co2.left
        anchors.rightMargin: 4
        anchors.bottom: co2.bottom
        anchors.bottomMargin: 4
        z: 1
    }

    Column {
        spacing: 5
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        // به لبه‌ی راست خودِ عدد بزرگ (co2) انکر می‌شود تا مستقل از عرض واقعی
        // کارت (که بین Normal/FullParameter/BigNumeric خیلی متفاوت است) درست بماند
        anchors.left: co2.right
        anchors.leftMargin: 10
        visible: true

        Row {
            spacing: 5
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                id:txtparam1
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("Fi")+ mytrans.emptyString
                font.family: QConst.T_FONT_ANTON
                color: root.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:param1
                font.pixelSize: root.minimumPixelSize * (paramScale * 2)

                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
        Row {
            spacing: 5
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                id:txtparam3
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("awRR")+ mytrans.emptyString
                font.family: QConst.T_FONT_ANTON
                color: root.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:param3
                font.pixelSize: root.minimumPixelSize * (paramScale * 2)
                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
    }
    Connections {
        target: dsGas
      //  enabled: root.enabled
        function onGasResultChanged(value) {

            if (!value.isConnected) {
                   co2.text = "--"
                   param1.text = "--"
                   param3.text = "--"
                   return
               }

            function formatCO2Value(value, unit) {
                 if (value === 255) return "--"
                 let number = parseFloat(value)
                switch(unit) {
                case Enumerations.GAS_CO2_UNIT_V:
                case Enumerations.GAS_CO2_UNIT_KPa:
                   return number.toFixed(1)
                case Enumerations.GAS_CO2_UNIT_mmHg:
                    return Math.round(number).toString()
                default:
                    return number.toString()
                }
            }
            co2.text = formatCO2Value(value.expvals_co2, dsGas.gasSetting.co2Unit)
            param1.text = value.inspvals_co2 === 255 ? "--" : value.inspvals_co2.toFixed(1)
            param3.text = value.respiratoryrate === 255 ? "--" : value.respiratoryrate
        }
    }

    Connections {
        target: dsAlarm
      //  enabled: root.enabled
        function onGasEnableChanged(){
            gas_range.enabled = dsAlarm.getGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_EtCO2)
        }
        function onActiveAlarmChanged()
        {
            etco2AlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.GAS_PHYS_EtCO2_HIGH)
            etco2AlarmHighBlink = dsAlarm.alarmBlink(Enumerations.GAS_PHYS_EtCO2_HIGH)
            etco2AlarmHighLevel = dsAlarm.alarmLevel(Enumerations.GAS_PHYS_EtCO2_HIGH)

            etco2AlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.GAS_PHYS_EtCO2_LOW)
            etco2AlarmLowBlink = dsAlarm.alarmBlink(Enumerations.GAS_PHYS_EtCO2_LOW)
            etco2AlarmLowLevel = dsAlarm.alarmLevel(Enumerations.GAS_PHYS_EtCO2_LOW)

            co2.status = (etco2AlarmHighEnabled || etco2AlarmLowEnabled)
            co2.alarmColor = etco2AlarmLowEnabled ? co2.getColor(etco2AlarmLowLevel) : co2.getColor(etco2AlarmHighLevel)

            gas_range.isMaxAlarm = etco2AlarmHighEnabled
            gas_range.isMinAlarm = etco2AlarmLowEnabled
            gas_range.isMinfreez = !etco2AlarmLowBlink
            gas_range.isMaxfreez = !etco2AlarmHighBlink
            gas_range.levelMin = etco2AlarmLowLevel
            gas_range.levelMax = etco2AlarmHighLevel
        }

        function onTriggered(isReady) {

            co2.freeze = etco2AlarmHighEnabled ? !etco2AlarmHighBlink : !etco2AlarmLowBlink

            co2.triggered(isReady)
            gas_range.triggered(isReady)
        }
    }

}
