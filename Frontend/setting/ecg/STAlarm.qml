import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"

ObjectModel {
    id: parent

    property bool limitsReady: false

    function stRows() {
        // name, lead, alarm key, enable switch, level button, high box, low box
        return [
            ["I", Enumerations.ECG_LEAD_I,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_I,
             _enabled_lead_I, _level_lead_I, _high_lead_I, _low_lead_I],

            ["II", Enumerations.ECG_LEAD_II,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_II,
             _enabled_lead_II, _level_lead_II, _high_lead_II, _low_lead_II],

            ["III", Enumerations.ECG_LEAD_III,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_III,
             _enabled_lead_III, _level_lead_III, _high_lead_III, _low_lead_III],

            ["aVR", Enumerations.ECG_LEAD_aVR,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVR,
             _enabled_lead_aVR, _level_lead_aVR, _high_lead_aVR, _low_lead_aVR],

            ["aVL", Enumerations.ECG_LEAD_aVL,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVL,
             _enabled_lead_aVL, _level_lead_aVL, _high_lead_aVL, _low_lead_aVL],

            ["aVF", Enumerations.ECG_LEAD_aVF,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVF,
             _enabled_lead_aVF, _level_lead_aVF, _high_lead_aVF, _low_lead_aVF],

            ["V1", Enumerations.ECG_LEAD_V1,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_V1,
             _enabled_lead_V1, _level_lead_V1, _high_lead_V1, _low_lead_V1],

            ["V2", Enumerations.ECG_LEAD_V2,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_V2,
             _enabled_lead_V2, _level_lead_V2, _high_lead_V2, _low_lead_V2],

            ["V3", Enumerations.ECG_LEAD_V3,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_V3,
             _enabled_lead_V3, _level_lead_V3, _high_lead_V3, _low_lead_V3],

            ["V4", Enumerations.ECG_LEAD_V4,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_V4,
             _enabled_lead_V4, _level_lead_V4, _high_lead_v4, _low_lead_v4],

            ["V5", Enumerations.ECG_LEAD_V5,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_V5,
             _enabled_lead_V5, _level_lead_V5, _high_lead_V5, _low_lead_V5],

            ["V6", Enumerations.ECG_LEAD_V6,
             Enumerations.ALARM_ECG_ITEM_SETTING_ST_V6,
             _enabled_lead_V6, _level_lead_V6, _high_lead_V6, _low_lead_V6]
        ]
    }

    function validLimits(high, low) {
        if (!isFinite(high) || !isFinite(low))
            return false

        var h = Math.round(high * 10)
        var l = Math.round(low * 10)

        return l >= -20
                && h <= 20
                && h - l >= 2
                && Math.abs(high - h / 10) < 0.000001
                && Math.abs(low - l / 10) < 0.000001
    }

    function refreshStRow(row) {
        var highBox = row[5]
        var lowBox = row[6]

        highBox.model = StAlarmManager.getHighRangeData(row[1])
        lowBox.model = StAlarmManager.getLowRangeData(row[1])

        // Restore indices explicitly after replacing the models.
        highBox.currentIndex = StAlarmManager.getHighIndex(row[1])
        lowBox.currentIndex = StAlarmManager.getLowIndex(row[1])

        ecgSetting["high_lead_" + row[0]] = highBox.currentIndex
        ecgSetting["low_lead_" + row[0]] = lowBox.currentIndex
    }

    function initializeStLimits() {
        var rows = stRows()

        for (var i = 0; i < rows.length; ++i) {
            var row = rows[i]

            var pair = SettingsManager.getValue(
                        "ecg/st/alarm/limits_lead_" + row[0],
                        ["0.2", "-0.2"],
                        Enumerations.QSETTING_TYPE_List,
                        "Ecg")

            var high = pair.length === 2 ? Number(pair[0]) : 0.2
            var low = pair.length === 2 ? Number(pair[1]) : -0.2

            if (validLimits(high, low)
                    && StAlarmManager.setLimits(row[1], low, high)) {
                refreshStRow(row)
            } else {
                console.warn(
                            "Invalid stored ST limits; review lead",
                            row[0], high, low)
            }
        }

        limitsReady = true
    }

    function updateStLimits(lead) {
        if (!limitsReady)
            return

        var rows = stRows()

        for (var i = 0; i < rows.length; ++i) {
            var row = rows[i]

            if (row[1] !== lead)
                continue

            // Capture both values before either model is replaced.
            var high = Number(row[5].acceptedValue())
            var low = Number(row[6].acceptedValue())

            if (!validLimits(high, low)
                    || !StAlarmManager.setLimits(lead, low, high)) {
                console.warn("Rejected invalid ST limits", row[0], high, low)
                refreshStRow(row)
                return
            }

            refreshStRow(row)

            // Store the actual pair together.
            SettingsManager.setValue(
                        "ecg/st/alarm/limits_lead_" + row[0],
                        [high.toFixed(1), low.toFixed(1)],
                        "Ecg")

            // Preserve compatibility with existing index properties.
            SettingsManager.setValue(
                        "ecg/st/alarm/high_lead_" + row[0],
                        row[5].currentIndex,
                        "Ecg")

            SettingsManager.setValue(
                        "ecg/st/alarm/low_lead_" + row[0],
                        row[6].currentIndex,
                        "Ecg")

            sendStAlarm(row[2], row[3], row[4], row[5], row[6])
            return
        }
    }

    function setStAlarm(key, enableSwitch, levelButton, highBox, lowBox) {
        if (!limitsReady
                || !validLimits(Number(highBox.acceptedValue()),
                                Number(lowBox.acceptedValue())))
            return false

        dsAlarm.setEcgEnable(key, enableSwitch.checked)
        dsAlarm.setEcgLevel(key, levelButton.currentSelection)

        dsAlarm.setEcgStLimit(
                    key,
                    Number(highBox.acceptedValue()),
                    Number(lowBox.acceptedValue()))

        return true
    }

    function sendStAlarm(key, enableSwitch, levelButton, highBox, lowBox) {
        if (setStAlarm(key, enableSwitch, levelButton, highBox, lowBox))
            dsAlarm.emit_alarmEcgSetting()
    }

    function applyStAlarms() {
        if (!limitsReady)
            return

        var rows = stRows()

        for (var i = 0; i < rows.length; ++i) {
            if (!validLimits(Number(rows[i][5].acceptedValue()),
                             Number(rows[i][6].acceptedValue())))
                return
        }

        for (var j = 0; j < rows.length; ++j) {
            var row = rows[j]
            setStAlarm(row[2], row[3], row[4], row[5], row[6])
        }

        dsAlarm.emit_alarmEcgSetting()
    }

    Component.onCompleted: initializeStLimits()

    RowLayout {
        // ROW 1
        width: parent.width
        height:40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-I")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_I
                checked: enabled_lead_I
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_I = _enabled_lead_I.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_I",enabled_lead_I,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_I, _enabled_lead_I, _level_lead_I, _high_lead_I, _low_lead_I)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_I
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_I)
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                currentIndex: high_lead_I
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_I)
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_I
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_I)
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                currentIndex: low_lead_I
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_I)
            }
        }
        Item {

            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_I
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_lead_I
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_I = _level_lead_I.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_I",level_lead_I,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_I, _enabled_lead_I, _level_lead_I, _high_lead_I, _low_lead_I)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-II")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_II
                checked: enabled_lead_II
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_II = _enabled_lead_II.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_II",enabled_lead_II,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_II, _enabled_lead_II, _level_lead_II, _high_lead_II, _low_lead_II)
                }
            }
        }
        Item {
            width: 150
            height: parent.height

            ComboBox {
                id: _high_lead_II
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_II)
                currentIndex: high_lead_II
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_II)
            }
        }
        Item {
            width: 150
            height: parent.height

            ComboBox {
                id: _low_lead_II
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_II)
                currentIndex: low_lead_II
               onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_II)
            }
        }

        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_II
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_II
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_II = _level_lead_II.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_II",level_lead_II,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_II, _enabled_lead_II, _level_lead_II, _high_lead_II, _low_lead_II)
                }
            }
        }

        Item {
            width: 150
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-III")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_III
                checked: enabled_lead_III
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_III = _enabled_lead_III.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_III",enabled_lead_III,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_III, _enabled_lead_III, _level_lead_III, _high_lead_III, _low_lead_III)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_III
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_III)
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                currentIndex: high_lead_III
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_III)
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_III
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_III)
                currentIndex: low_lead_III
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_III)

            }
        }

        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_III
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_III
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_III = _level_lead_III.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_III",level_lead_III,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_III, _enabled_lead_III, _level_lead_III, _high_lead_III, _low_lead_III)
                }
            }
        }

        Item {
            width: 150
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_5 || dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-aVR")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_aVR
                checked: enabled_lead_aVR
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_aVR = _enabled_lead_aVR.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_aVR",enabled_lead_aVR,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVR, _enabled_lead_aVR, _level_lead_aVR, _high_lead_aVR, _low_lead_aVR)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_aVR
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_aVR)
                currentIndex: high_lead_aVR
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_aVR)

            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_aVR
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_aVR)
                currentIndex: low_lead_aVR
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_aVR)

            }
        }

        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_aVR
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_aVR
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_aVR = _level_lead_aVR.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_aVR",level_lead_aVR,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVR, _enabled_lead_aVR, _level_lead_aVR, _high_lead_aVR, _low_lead_aVR)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_5 || dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-aVL")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_aVL
                checked: enabled_lead_aVL
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_aVL = _enabled_lead_aVL.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_aVL",enabled_lead_aVL,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVL, _enabled_lead_aVL, _level_lead_aVL, _high_lead_aVL, _low_lead_aVL)
                }
            }
        }

        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_aVL
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_aVL)
                currentIndex: high_lead_aVL
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_aVL)
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_aVL
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_aVL)
                currentIndex: low_lead_aVL
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_aVL)
            }
        }
        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_aVL
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_aVL
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_aVL = _level_lead_aVL.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_aVL",level_lead_aVL,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVL, _enabled_lead_aVL, _level_lead_aVL, _high_lead_aVL, _low_lead_aVL)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter

            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_5 || dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-aVF")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_aVF
                checked: enabled_lead_aVF
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_aVF = _enabled_lead_aVF.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_aVF",enabled_lead_aVF,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVF, _enabled_lead_aVF, _level_lead_aVF, _high_lead_aVF, _low_lead_aVF)
                }
            }
        }

        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_aVF
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_aVF)
                currentIndex: high_lead_aVF
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_aVF)
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_aVF
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_aVF)
                currentIndex: low_lead_aVF
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_aVF)
            }
        }
        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_aVF
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_aVF
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_aVF = _level_lead_aVF.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_aVF",level_lead_aVF,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_AVF, _enabled_lead_aVF, _level_lead_aVF, _high_lead_aVF, _low_lead_aVF)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_5 || dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text:  dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_5? qsTr("ST-V") : qsTr("ST-V1")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_V1
                checked: enabled_lead_V1
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_V1 = _enabled_lead_V1.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_V1",enabled_lead_V1,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V1, _enabled_lead_V1, _level_lead_V1, _high_lead_V1, _low_lead_V1)
                }
            }
        }

        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_V1
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V1)
                currentIndex: high_lead_V1
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V1)
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_V1
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V1)
                currentIndex: low_lead_V1
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V1)
            }
        }
        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_V1
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_V1
                onCurrentSelectionChanged:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_V1 = _level_lead_V1.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_V1",level_lead_V1,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V1, _enabled_lead_V1, _level_lead_V1, _high_lead_V1, _low_lead_V1)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-V2")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_V2
                checked: enabled_lead_V2
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_V2 = _enabled_lead_V2
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_V2",enabled_lead_V2,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V2, _enabled_lead_V2, _level_lead_V2, _high_lead_V2, _low_lead_V2)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_V2
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V2)
                currentIndex: high_lead_V2
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V2)
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_V2
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V2)
                currentIndex: low_lead_V2
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V2)
            }
        }
        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_V2
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_V2
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_V2 = _level_lead_V2.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_V2",level_lead_V2,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V2, _enabled_lead_V2, _level_lead_V2, _high_lead_V2, _low_lead_V2)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-V3")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_V3
                checked: enabled_lead_V3
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_V3 = _enabled_lead_V3.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_V3",enabled_lead_V3,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V3, _enabled_lead_V3, _level_lead_V3, _high_lead_V3, _low_lead_V3)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_V3
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V3)
                currentIndex: high_lead_V3
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V3)
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_V3
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V3)
                currentIndex: low_lead_V3
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V3)

            }
        }
        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_V3
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_V3
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_V3 = _level_lead_V3.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_V3",level_lead_V3,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V3, _enabled_lead_V3, _level_lead_V3, _high_lead_V3, _low_lead_V3)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-V4")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_V4
                checked: enabled_lead_V4
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_V4 = _enabled_lead_V4.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_V4",enabled_lead_V4,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V4, _enabled_lead_V4, _level_lead_V4, _high_lead_v4, _low_lead_v4)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_v4
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V4)
                currentIndex: high_lead_V4
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V4)

            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_v4
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V4)
                currentIndex:low_lead_V4
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V4)

            }
        }

        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_V4
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_V4
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_V4 = _level_lead_V4.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_V4",level_lead_V4,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V4, _enabled_lead_V4, _level_lead_V4, _high_lead_v4, _low_lead_v4)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-V5")
            }
        }

        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_V5
                checked: enabled_lead_V5
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_V5 = _enabled_lead_V5.checkable
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_V5",enabled_lead_V5,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V5, _enabled_lead_V5, _level_lead_V5, _high_lead_V5, _low_lead_V5)
                }
            }
        }

        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_V5
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V5)
                currentIndex: high_lead_V5
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V5)

            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_V5
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V5)
                currentIndex: low_lead_V5
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V5)

            }
        }
        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_V5
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_lead_V5
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_V5 = _level_lead_V5.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_V5",level_lead_V5,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V5, _enabled_lead_V5, _level_lead_V5, _high_lead_V5, _low_lead_V5)
                }
            }
        }

        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        visible:dsEcg.ecgSetting.wire===Enumerations.ECG_WIRE_10 ?true:false
        Item {
            width: 70
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST-V6")
            }
        }
        Item {
            width: 120
            height: parent.height
            Switch {
                id: _enabled_lead_V6
                checked: enabled_lead_V6
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_lead_V6 = _enabled_lead_V6.checked
                    SettingsManager.setValue("ecg/st/alarm/enabled_lead_V6",enabled_lead_V6,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V6, _enabled_lead_V6, _level_lead_V6, _high_lead_V6, _low_lead_V6)
                }
            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _high_lead_V6
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V6)
                currentIndex: high_lead_V6
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V6)

            }
        }
        Item {
            width: 150
            height: parent.height
            ComboBox {
                id: _low_lead_V6
                font.pixelSize: 30
                anchors.verticalCenter: parent.verticalCenter
                model: StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V6)
                currentIndex: low_lead_V6
                onUserAccepted: updateStLimits(Enumerations.ECG_LEAD_V6)

            }
        }
        Item {
            width: 150
            height: parent.height
            LevelButton {
                id: _level_lead_V6
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_lead_V6
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_lead_V6 = _level_lead_V6.currentSelection
                    SettingsManager.setValue("ecg/st/alarm/level_lead_V6",level_lead_V6,"Ecg")
                    sendStAlarm(Enumerations.ALARM_ECG_ITEM_SETTING_ST_V6, _enabled_lead_V6, _level_lead_V6, _high_lead_V6, _low_lead_V6)
                }
            }
        }
        Item {
            width: 100
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
}





