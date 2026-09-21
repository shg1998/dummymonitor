import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"

Item {

    property alias sysEnabled: _enabled_sys.checked
//    property alias sysLow: _sys_range.lowValue
//    property alias sysHigh: _sys_range.highValue
    property alias sysLevel: _level_sys.currentSelection
    property alias diaEnabled: _enabled_dia.checked
//    property alias diaLow:_dia_range.lowValue
//    property alias diaHigh:_dia_range.highValue
    property alias diaLevel:_level_dia.currentSelection
    property alias mapEnabled:_enabled_map.checked
//    property alias mapLow:_map_range.lowValue
//    property alias mapHigh:_map_range.highValue
    property alias mapLevel:_level_map.currentSelection

    property int sysEnabledValue
    property int sysLowValue
    property int sysHighValue
    property int sysLevelValue
    property int diaEnabledValue
    property int diaLowValue
    property int diaHighValue
    property int diaLevelValue
    property int mapEnabledValue
    property int mapLowValue
    property int mapHighValue
    property int mapLevelValue

//    onSysLowValueChanged: {
//    _sys_range.lowValue = sysLowValue
//    }
//    onSysHighValueChanged: {
//         _sys_range.highValue = sysHighValue
//    }
//    onDiaLowValueChanged: {
//        _dia_range.lowValue = diaLowValue
//    }
//    onDiaHighValueChanged: {
//        _dia_range.highValue = diaHighValue
//    }
//    onMapLowValueChanged: {
//    _map_range.lowValue = mapLowValue
//    }
//    onMapHighValueChanged: {
//     _map_range.highValue = mapHighValue
//    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 25
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  10

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("NIBP-S")
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0


                Switch {
                    id: _enabled_sys
                    checked: sysEnabledValue
                    anchors.verticalCenter: parent.verticalCenter
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0

                ComboBox {
                    id: _highValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false

                    onActivated: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        nibpSYSHigh =  _highValue.model[currentIndex];

                        updateModel(_lowValue,
                                    getFilteredValues(modelList[0],nibpSYSHigh - 1),
                                    nibpSYSLow);

                        dsAlarm.alarmNibpSetting.nibpSYSHigh = nibpSYSHigh
                        dsAlarm.emit_alarmNibpSetting()
                        SettingsManager.setValue("nibp/alarm/syshigh",nibpSYSHigh,"Nibp")



                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                ComboBox {
                    id: _lowValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    onActivated: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        nibpSYSLow =  _lowValue.model[currentIndex];

                        updateModel(_highValue,
                                    getFilteredValues(nibpSYSLow + 1 ,modelList[modelList.length - 1]),
                                    nibpSYSHigh);

                        dsAlarm.alarmNibpSetting.nibpSYSLow = nibpSYSLow
                        dsAlarm.emit_alarmNibpSetting()
                        SettingsManager.setValue("nibp/alarm/syslow",nibpSYSLow,"Nibp")


                    }
                }
            }


            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10
                LevelButton {
                    anchors.verticalCenter: parent.verticalCenter
                    id: _level_sys
                    currentSelection: sysLevelValue
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                id: _nibpRecordID
                Layout.leftMargin: 10
                Switch {
                    anchors.verticalCenter: parent.verticalCenter
                    onEnabledChanged: {
                        //  saveCallback()
                    }
                }
            }
        }
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  10
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("NIBP-D")
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0

                Switch {
                    anchors.verticalCenter: parent.verticalCenter
                    id: _enabled_dia
                    checked: diaEnabledValue
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        //  saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0

                ComboBox {
                    id: _highDiaValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false

                    onActivated: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        nibpDIAHigh =  _highDiaValue.model[currentIndex];

                        updateModel(_lowDiaValue,
                                    getFilteredValues(modelList[0],nibpDIAHigh - 1),
                                    nibpDIALow);

                        dsAlarm.alarmNibpSetting.nibpDIAHigh = nibpDIAHigh
                        dsAlarm.emit_alarmNibpSetting()
                        SettingsManager.setValue("nibp/alarm/diahigh",nibpDIAHigh,"Nibp")



                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                ComboBox {
                    id: _lowDiaValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    onActivated: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        nibpDIALow =  _lowDiaValue.model[currentIndex];

                        updateModel(_highDiaValue,
                                    getFilteredValues(nibpDIALow + 1 ,modelList[modelList.length - 1]),
                                    nibpDIAHigh);

                        dsAlarm.alarmNibpSetting.nibpDIALow = nibpDIALow
                        dsAlarm.emit_alarmNibpSetting()
                        SettingsManager.setValue("nibp/alarm/dialow",nibpDIALow,"Nibp")


                    }
                }
            }


            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10

                LevelButton {
                    anchors.verticalCenter: parent.verticalCenter
                    id: _level_dia
                    currentSelection: diaLevelValue
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10
                Switch {
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("NIBP-M")
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0

                Switch {
                    id: _enabled_map
                    checked: mapEnabledValue
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        //  saveCallback()
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0

                ComboBox {
                    id: _highMAPValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false

                    onActivated: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        nibpMAPHigh =  _highMAPValue.model[currentIndex];

                        updateModel(_lowMAPValue,
                                    getFilteredValues(modelList[0],nibpMAPHigh - 1),
                                    nibpMAPLow);

                        dsAlarm.alarmNibpSetting.nibpMAPHigh = nibpMAPHigh
                        dsAlarm.emit_alarmNibpSetting()
                        SettingsManager.setValue("nibp/alarm/maphigh",nibpMAPHigh,"Nibp")



                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                ComboBox {
                    id: _lowMAPValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    onActivated: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        nibpMAPLow =  _lowMAPValue.model[currentIndex];

                        updateModel(_highMAPValue,
                                    getFilteredValues(nibpMAPLow + 1 ,modelList[modelList.length - 1]),
                                    nibpMAPHigh);

                        dsAlarm.alarmNibpSetting.nibpMAPLow = nibpMAPLow
                        dsAlarm.emit_alarmNibpSetting()
                        SettingsManager.setValue("nibp/alarm/maplow",nibpMAPLow,"Nibp")


                    }
                }
            }


            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10

                LevelButton {
                    anchors.verticalCenter: parent.verticalCenter
                    id: _level_map
                    currentSelection: mapLevelValue
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10

                Switch {
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }
        //        RowLayout {
        //            width: parent.width
        //            height: 40
        //            z: 0
        //            Layout.alignment: Qt.AlignHCenter

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 10

        //                QText {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                    text: "NIBP-S Extreme"
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 0

        //                Switch {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 105

        //                QAlarmRange {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                    spacing: 70
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 10

        //                LevelButton {
        //                    filter: [Enumerations.ALARM_LEVEL_1]
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height

        //                Switch {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }
        //        }
        //        RowLayout {
        //            width: parent.width
        //            height: 40
        //            z: 0
        //            Layout.alignment: Qt.AlignHCenter

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 10

        //                QText {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                    text: "NIBP-D Extreme"
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 0

        //                Switch {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 105

        //                QAlarmRange {

        //                    anchors.verticalCenter: parent.verticalCenter
        //                    spacing: 70
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 10

        //                LevelButton {
        //                    filter: [Enumerations.ALARM_LEVEL_1]
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height

        //                Switch {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }
        //        }
        //        RowLayout {
        //            width: parent.width
        //            height: 40
        //            z: 0
        //            Layout.alignment: Qt.AlignHCenter

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 10

        //                QText {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                    text: "NIBP-M Extreme"
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 0

        //                Switch {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 105

        //                QAlarmRange {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                    spacing: 70
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height
        //                Layout.rightMargin: 10

        //                LevelButton {
        //                    filter: [Enumerations.ALARM_LEVEL_1]
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }

        //            Item {
        //                width: 110
        //                height: parent.height

        //                Switch {
        //                    anchors.verticalCenter: parent.verticalCenter
        //                }
        //            }
        //        }

    }
    Component.onCompleted: {
        updateModel(_lowValue,
                    getFilteredValues(modelList[0], nibpSYSHigh - 1),
                    nibpSYSLow);

        updateModel(_highValue,
                    getFilteredValues(nibpSYSLow + 1, modelList[modelList.length - 1]),
                    nibpSYSHigh);

        updateModel(_lowDiaValue,
                    getFilteredValues(modelList[0], nibpDIAHigh - 1),
                    nibpDIALow);

        updateModel(_highDiaValue,
                    getFilteredValues(nibpDIALow + 1, modelList[modelList.length - 1]),
                    nibpDIAHigh);

        updateModel(_lowMAPValue,
                    getFilteredValues(modelList[0], nibpMAPHigh - 1),
                    nibpMAPLow);

        updateModel(_highMAPValue,
                    getFilteredValues(nibpMAPLow + 1, modelList[modelList.length - 1]),
                    nibpMAPHigh);
    }
}
