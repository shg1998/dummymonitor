import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "../../../qml/models" as HrPrComponents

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
//        _sys_range.lowValue = sysLowValue
//    }
//    onSysHighValueChanged: {
//        _sys_range.highValue = sysHighValue
//    }
//    onDiaLowValueChanged: {
//        _dia_range.lowValue = diaLowValue
//    }
//    onDiaHighValueChanged: {
//        _dia_range.highValue = diaHighValue
//    }
//    onMapLowValueChanged: {
//        _map_range.lowValue = mapLowValue
//    }
//    onMapHighValueChanged: {
//        _map_range.highValue = mapHighValue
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
                    // SYS
                    text: qsTr("IBP-S") + "\n"
                          + QConverter.ibpPressureUnitText(dsIbp.ibp2Setting.unit)

                    font.pixelSize: 20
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
                IbpPressureComboBox {
                    id: _highValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    pressureUnit: dsIbp.ibp2Setting.unit
                    unit: ""

                    onActivated: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        ibpSYSHigh =  _highValue.model[currentIndex];

                        updateModel(_lowValue,
                                    getFilteredValues(modelList[0],ibpSYSHigh - 1),
                                    ibpSYSLow);

                        dsAlarm.alarmIbp2Setting.ibpSYSHigh = ibpSYSHigh
                        dsAlarm.emit_alarmIbp2Setting()
                        SettingsManager.setValue("ibp2/alarm/syshigh",ibpSYSHigh,"IBP")



                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                IbpPressureComboBox {
                    id: _lowValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    pressureUnit: dsIbp.ibp2Setting.unit
                    unit: ""
                    onActivated: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        ibpSYSLow =  _lowValue.model[currentIndex];

                        updateModel(_highValue,
                                    getFilteredValues(ibpSYSLow + 1 ,modelList[modelList.length - 1]),
                                    ibpSYSHigh);

                        dsAlarm.alarmIbp2Setting.ibpSYSLow = ibpSYSLow
                        dsAlarm.emit_alarmIbp2Setting()
                        SettingsManager.setValue("ibp2/alarm/syslow",ibpSYSLow,"IBP")


                    }
                }
            }


            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10
                LevelButton {
                    id: _level_sys
                    currentSelection: sysLevelValue
                    anchors.verticalCenter: parent.verticalCenter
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
                id: _record_sys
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
                    // DIA
                    text: qsTr("IBP-D") + "\n"
                          + QConverter.ibpPressureUnitText(dsIbp.ibp2Setting.unit)

                    font.pixelSize: 20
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
                        // saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                IbpPressureComboBox {
                    id: _highDiaValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    pressureUnit: dsIbp.ibp2Setting.unit
                    unit: ""
                    onActivated: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        ibpDIAHigh =  _highDiaValue.model[currentIndex];

                        updateModel(_lowDiaValue,
                                    getFilteredValues(modelList[0],ibpDIAHigh - 1),
                                    ibpDIALow);

                        dsAlarm.alarmIbp2Setting.ibpDIAHigh = ibpDIAHigh
                        dsAlarm.emit_alarmIbp2Setting()
                        SettingsManager.setValue("ibp2/alarm/diahigh",ibpDIAHigh,"IBP")



                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                IbpPressureComboBox {
                    id: _lowDiaValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    pressureUnit: dsIbp.ibp2Setting.unit
                    unit: ""
                    onActivated: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        ibpDIALow =  _lowDiaValue.model[currentIndex];

                        updateModel(_highDiaValue,
                                    getFilteredValues(ibpDIALow + 1 ,modelList[modelList.length - 1]),
                                    ibpDIAHigh);

                        dsAlarm.alarmIbp2Setting.ibpDIALow = ibpDIALow
                        dsAlarm.emit_alarmIbp2Setting()
                        SettingsManager.setValue("ibp2/alarm/dialow",ibpDIALow,"IBP")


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
                    id: _record_dia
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
                Layout.leftMargin:  10
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    // MEAN
                    text: qsTr("IBP-M") + "\n"
                          + QConverter.ibpPressureUnitText(dsIbp.ibp2Setting.unit)

                    font.pixelSize: 20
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
                        // saveCallback()
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                IbpPressureComboBox {
                    id: _highMAPValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    pressureUnit: dsIbp.ibp2Setting.unit
                    unit: ""
                    onActivated: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        ibpMAPHigh =  _highMAPValue.model[currentIndex];

                        updateModel(_lowMAPValue,
                                    getFilteredValues(modelList[0],ibpMAPHigh - 1),
                                    ibpMAPLow);

                        dsAlarm.alarmIbp2Setting.ibpMEANHigh = ibpMAPHigh
                        dsAlarm.emit_alarmIbp2Setting()
                        SettingsManager.setValue("ibp2/alarm/maphigh",ibpMAPHigh,"IBP")



                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                IbpPressureComboBox {
                    id: _lowMAPValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    pressureUnit: dsIbp.ibp2Setting.unit
                    unit: ""
                    onActivated: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        ibpMAPLow =  _lowMAPValue.model[currentIndex];

                        updateModel(_highMAPValue,
                                    getFilteredValues(ibpMAPLow + 1 ,modelList[modelList.length - 1]),
                                    ibpMAPHigh);

                        dsAlarm.alarmIbp2Setting.ibpMEANLow = ibpMAPLow
                        dsAlarm.emit_alarmIbp2Setting()
                        SettingsManager.setValue("ibp2/alarm/maplow",ibpMAPLow,"IBP")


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
                      //  saveCallback()

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10
                Switch {
                    id: _record_mean
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }

    }
    Component.onCompleted: {
        updateModel(_lowValue,
                    getFilteredValues(modelList[0], ibpSYSHigh - 1),
                    ibpSYSLow);

        updateModel(_highValue,
                    getFilteredValues(ibpSYSLow + 1, modelList[modelList.length - 1]),
                    ibpSYSHigh);

        updateModel(_lowDiaValue,
                    getFilteredValues(modelList[0], ibpDIAHigh - 1),
                    ibpDIALow);

        updateModel(_highDiaValue,
                    getFilteredValues(ibpDIALow + 1, modelList[modelList.length - 1]),
                    ibpDIAHigh);

        updateModel(_lowMAPValue,
                    getFilteredValues(modelList[0], ibpMAPHigh - 1),
                    ibpMAPLow);

        updateModel(_highMAPValue,
                    getFilteredValues(ibpMAPLow + 1, modelList[modelList.length - 1]),
                    ibpMAPHigh);
    }
}
