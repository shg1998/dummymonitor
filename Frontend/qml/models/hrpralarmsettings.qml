import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"

RowLayout {
    id: root

    width: parent.width
    height: 40
    z: 0

    Layout.preferredHeight: 40
    Layout.alignment: Qt.AlignHCenter

    // SpO2 and IBP currently use different column margins.
    property bool spo2Layout: false

    spacing: spo2Layout ? 5 : 40

    function values(minimum, maximum) {
        return QConst.EXTREME_TACHY_BRADY.filter(
            function(v) {
                return v >= minimum && v <= maximum
            }
        )
    }

    function sync() {
        var setting = dsAlarm.alarmEcgSetting

        rateEnable.checked = dsAlarm.getEcgEnable(
            Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR
        )

        highRate.model = values(
            setting.bradyRate + 1,
            setting.extremeTachyRate - 1
        )

        highRate.currentIndex =
                highRate.model.indexOf(setting.tachyRate)

        lowRate.model = values(
            setting.extremeBradyRate + 1,
            setting.tachyRate - 1
        )

        lowRate.currentIndex =
                lowRate.model.indexOf(setting.bradyRate)

        rateLevel.currentSelection = dsAlarm.getEcgLevel(
            Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR
        )
    }

    function saveLevel(level) {
        dsAlarm.setEcgLevel(
            Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR,
            level
        )

        dsAlarm.setEcgLevel(
            Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy,
            level
        )

        dsAlarm.setEcgLevel(
            Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady,
            level
        )

        SettingsManager.setValue(
            "ecg/alarm/level_hr_pr",
            level,
            "Ecg"
        )

        SettingsManager.setValue(
            "ecg/arralarm/tachy_level",
            level,
            "Ecg"
        )

        SettingsManager.setValue(
            "ecg/arralarm/brady_level",
            level,
            "Ecg"
        )

        dsAlarm.emit_alarmEcgSetting()
    }

    Component.onCompleted: sync()

    Connections {
        target: dsAlarm

        function onAlarmEcgSettingChanged() {
            root.sync()
        }
    }

    // Parameter name
    Item {
        width: 110
        height: parent.height

        Layout.leftMargin: 10

        QText {
            anchors.verticalCenter: parent.verticalCenter

            text: qsTr("HR/PR") + mytrans.emptyString
        }
    }

    // Enable
    Item {
        width: 110
        height: parent.height

        Layout.leftMargin: root.spo2Layout ? 20 : 0

        Switch {
            id: rateEnable

            anchors.verticalCenter: parent.verticalCenter

            onClicked: {
                dsDevice.playeSound(3)

                dsAlarm.setEcgEnable(
                    Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR,
                    checked
                )

                SettingsManager.setValue(
                    "ecg/alarm/enabled_hr_pr",
                    checked,
                    "Ecg"
                )

                dsAlarm.emit_alarmEcgSetting()
            }
        }
    }

    // High limit
    Item {
        width: 110
        height: parent.height

        Layout.leftMargin: root.spo2Layout ? 10 : 0

        ComboBox {
            id: highRate

            font.pixelSize: 30
            anchors.verticalCenter: parent.verticalCenter

            onActivated: {
                if (currentIndex < 0) {
                    return
                }

                dsDevice.playeSound(3)

                var value = model[currentIndex]

                dsAlarm.alarmEcgSetting.tachyRate = value

                SettingsManager.setValue(
                    "ecg/alarm/tachyRate",
                    value,
                    "Ecg"
                )

                dsAlarm.emit_alarmEcgSetting()
            }
        }
    }

    // Low limit
    Item {
        width: 110
        height: parent.height

        Layout.leftMargin: root.spo2Layout ? 40 : 0

        ComboBox {
            id: lowRate

            font.pixelSize: 30
            anchors.verticalCenter: parent.verticalCenter

            onActivated: {
                if (currentIndex < 0) {
                    return
                }

                dsDevice.playeSound(3)

                var value = model[currentIndex]

                dsAlarm.alarmEcgSetting.bradyRate = value

                SettingsManager.setValue(
                    "ecg/alarm/bradyRate",
                    value,
                    "Ecg"
                )

                dsAlarm.emit_alarmEcgSetting()
            }
        }
    }

    // Alarm level
    Item {
        width: 110
        height: parent.height

        Layout.leftMargin: root.spo2Layout ? 40 : 10

        LevelButton {
            id: rateLevel

            anchors.verticalCenter: parent.verticalCenter

            filter: [
                Enumerations.ALARM_LEVEL_1,
                Enumerations.ALARM_LEVEL_2
            ]

            onSelectionChanged: {
                root.saveLevel(currentSelection)
            }
        }
    }

    // Reserve the existing Record column.
    Item {
        width: 110
        height: parent.height

        Layout.leftMargin: root.spo2Layout ? 100 : 10
    }
}
