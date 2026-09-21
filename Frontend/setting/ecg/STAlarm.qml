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
                onUserAccepted: {
                    high_lead_I = _high_lead_I.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_I,Number(currentText))
                    _low_lead_I.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_I)
                    low_lead_I = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_I)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_I",high_lead_I,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_I = _low_lead_I.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_I,Number(currentText))
                    _high_lead_I.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_I)
                    high_lead_I = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_I)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_I",low_lead_I,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_II = _high_lead_II.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_II,Number(currentText))
                    _low_lead_II.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_II)
                    low_lead_II = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_II)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_II",high_lead_II,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_II = _low_lead_II.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_II,Number(currentText))
                    _high_lead_II.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_II)
                    high_lead_II = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_II)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_II",low_lead_II,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_III = _high_lead_III.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_III,Number(currentText))
                    _low_lead_I.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_III)
                    low_lead_I = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_III)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_III",high_lead_III,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_III = _low_lead_III.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_III,Number(currentText))
                    _high_lead_III.model = StAlarmManager.getHighRangeData( Enumerations.ECG_LEAD_III)
                    high_lead_III = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_III)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_III",low_lead_III,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_aVR = _high_lead_aVR.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_aVR,Number(currentText))
                    _low_lead_aVR.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_aVR)
                    low_lead_aVR = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_aVR)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_aVR",high_lead_aVR,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_aVR = _low_lead_aVR.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_aVR,Number(currentText))
                    _high_lead_aVR.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_aVR)
                    high_lead_aVR = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_aVR)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_aVR",low_lead_aVR,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_aVL = _high_lead_aVL.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_aVL,Number(currentText))
                    _low_lead_aVL.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_aVL)
                    low_lead_aVL = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_aVL)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_aVL",high_lead_aVL,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_aVL = _low_lead_aVL.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_aVL,Number(currentText))
                    _high_lead_aVL.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_aVL)
                    high_lead_aVL = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_aVL)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_aVL",low_lead_aVL,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_aVF = _high_lead_aVF.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_aVF,Number(currentText))
                    _low_lead_aVF.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_aVF)
                    low_lead_aVF = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_aVF)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_aVF",high_lead_aVF,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_aVF = _low_lead_aVF.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_aVF,Number(currentText))
                    _high_lead_aVF.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_aVF)
                    high_lead_aVF.currentIndex = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_aVF)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_aVF",low_lead_aVF,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_V1 = _high_lead_V1.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_V1,Number(currentText))
                    _low_lead_V1.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V1)
                    low_lead_V1 = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_V1)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_V1",high_lead_V1,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_V1 = _low_lead_V1.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_V1,Number(currentText))
                    _high_lead_V1.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V1)
                    high_lead_V1 = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_V1)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_V1",low_lead_V1,"Ecg")
                }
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
                onUserAccepted: {
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_V2,Number(currentText))
                    _low_lead_V2.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V2)
                    low_lead_V2 = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_V2)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_V2",high_lead_V2,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_V2 = _low_lead_V2.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_V2,Number(currentText))
                    _high_lead_V2.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V2)
                    high_lead_V2 = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_V2)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_V2",low_lead_V2,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_V3 = _high_lead_V3.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_V3,Number(currentText))
                    _low_lead_V3.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V3)
                    low_lead_V3 = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_V3)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_V3",high_lead_V3,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_V3 = _low_lead_V3.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_V3,Number(currentText))
                    _high_lead_V3.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V3)
                    high_lead_V3 = StAlarmManager.getHighIndex( Enumerations.ECG_LEAD_V3)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_V3",low_lead_V3,"Ecg")
                }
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
                model: StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_v4)
                currentIndex: high_lead_V4
                onUserAccepted: {
                    high_lead_V4= _high_lead_v4.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_v4,Number(currentText))
                    _low_lead_v4.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_v4)
                    low_lead_V4 = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_v4)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_V4",high_lead_V4,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_V4 = _low_lead_v4.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_V4,Number(currentText))
                    _high_lead_v4.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V4)
                    high_lead_V4 = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_V4)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_V4",low_lead_V4,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_V5 = _high_lead_V5.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_V5,Number(currentText))
                    _low_lead_V5.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V5)
                    low_lead_V5 = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_V5)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_V5",high_lead_V5,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_V5 = _low_lead_V5.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_V5,Number(currentText))
                    _high_lead_V5.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V5)
                    high_lead_V5 = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_V5)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_V5",low_lead_V5,"Ecg")
                }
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
                onUserAccepted: {
                    high_lead_V6 = _high_lead_V6.currentIndex
                    StAlarmManager.setHigh(Enumerations.ECG_LEAD_V6,Number(currentText))
                    _low_lead_V6.model = StAlarmManager.getLowRangeData(Enumerations.ECG_LEAD_V6)
                    low_lead_V6 = StAlarmManager.getLowIndex(Enumerations.ECG_LEAD_V6)
                    SettingsManager.setValue("ecg/st/alarm/high_lead_V6",high_lead_V6,"Ecg")
                }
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
                onUserAccepted: {
                    low_lead_V6 = _low_lead_V6.currentIndex
                    StAlarmManager.setLow(Enumerations.ECG_LEAD_V6,Number(currentText))
                    _high_lead_V6.model = StAlarmManager.getHighRangeData(Enumerations.ECG_LEAD_V6)
                    high_lead_V6 = StAlarmManager.getHighIndex(Enumerations.ECG_LEAD_V6)
                    SettingsManager.setValue("ecg/st/alarm/low_lead_V6",low_lead_V6,"Ecg")
                }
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





