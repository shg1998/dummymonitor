import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/style"
import "qrc:/setting"


Item{
    id:root
    property QtObject setting
    property bool bigMode: false
    property bool longPressed: false
    property color color: QConst.ECG_COLOR
    signal doubleClicked
    property int minimumPixelSize: 100
    property int lablePixelSize: minimumPixelSize * 0.145
    property alias label: param_name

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
        backgroundColor: QConst.ECG_COLOR
        largText: qsTr("Arrhy")+mytrans.emptyString
        width: parent.width * 0.20
        height: 27//parent.height * 0.17
        smallText: qsTr("/min")+mytrans.emptyString
        textScale: 0.7
    }

    property int textSize: 15

    property string pvcs: "--"
    property string vpbs: "--"
    property string pauses: "--"
    property string couplets: "--"
    property string missed_beats: "--"
    property string r_on_ts: "--"
    property string pncs: "--"
    property string pnps: "--"

    function validator(value) {
        if (value === -1 || value === null || value === undefined)
            return "--"
        else
            return value
    }

    GridLayout {
        id: grid
        columns: 3
        rows: 2
        columnSpacing: 15
        rowSpacing: 5

        property int labelWidth: 30
        property int valueWidth: 40

        width: parent.width * 0.75

        anchors.left: parent.left
        anchors.leftMargin: 110
        anchors.top: parent.top
        anchors.topMargin: 20

        // PVCs
        RowLayout {
            spacing: 5

            QText {
                Layout.preferredWidth: grid.labelWidth

                text: qsTr("PVCs") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight

                QIconLabel {
                    id: iconPVCs
                    visible: dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin)
                    icon.icon.name: "/alarm/alarm-off"
                    icon.display: AbstractButton.IconOnly
                    icon.icon.color: "red"
                    iconSize: 20
                    elevationEffect: false
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 5
                }
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth

                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_PVC)
                color: QConst.ECG_COLOR
            }
        }

        // VPBs
        RowLayout {
            spacing: 5

            QText {
                Layout.preferredWidth: grid.labelWidth
                text: qsTr("VPBs") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth
                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_VPB)
                color: QConst.ECG_COLOR
            }
        }

        // Pauses
        RowLayout {
            spacing: 5
            visible: !dsEcg.ecgSetting.paceDetect

            QText {
                Layout.preferredWidth: grid.labelWidth
                text: qsTr("Pauses") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight

                QIconLabel {
                    id:iconPauses
                    visible:dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin)
                    icon.icon.name: "/alarm/alarm-off"
                    icon.display: AbstractButton.IconOnly
                    icon.icon.color: "red"
                    iconSize: 20
                    elevationEffect: false
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 5
                }
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth
                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_PAUSE)
                color: QConst.ECG_COLOR
            }
        }

        // PNPs
        RowLayout {
            spacing: 5
            visible: dsEcg.ecgSetting.paceDetect

            QText {
                Layout.preferredWidth: grid.labelWidth
                text: qsTr("PNPs") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth
                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_PNP)
                color: QConst.ECG_COLOR
            }
        }

        // R on Ts
        RowLayout {
            spacing: 5

            QText {
                Layout.preferredWidth: grid.labelWidth
                text: qsTr("R on Ts") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth
                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_RONT)
                color: QConst.ECG_COLOR
            }
        }

        // Couplets
        RowLayout {
            spacing: 5

            QText {
                Layout.preferredWidth: grid.labelWidth
                text: qsTr("Couplets") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth
                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_COUPLET)
                color: QConst.ECG_COLOR
            }
        }

        // Missed beats
        RowLayout {
            spacing: 5
            visible: !dsEcg.ecgSetting.paceDetect

            QText {
                Layout.preferredWidth: grid.labelWidth
                text: qsTr("Missed beats") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth
                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_MISSED_BEAT)
                color: QConst.ECG_COLOR
            }
        }

        // PNCs
        RowLayout {
            spacing: 5
            visible: dsEcg.ecgSetting.paceDetect

            QText {
                Layout.preferredWidth: grid.labelWidth
                text: qsTr("PNCs") + mytrans.emptyString
                font.pixelSize: root.textSize
                color: QConst.ECG_COLOR
                horizontalAlignment: Text.AlignRight
            }

            AlarmText {
                Layout.preferredWidth: grid.valueWidth
                minFontSize: root.textSize + 10
                text: validator(dsEcg.arrPerMinValue.ECG_ARR_PER_MIN_VALUE_PNC)
                color: QConst.ECG_COLOR
            }
        }
    }
    Connections {
        target: dsAlarm
        //  enabled: root.enabled
        function onAlarmEcgSettingChanged() {
            iconPVCs.visible = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin)
            iconPauses.visible = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin)
        }
    }

}


