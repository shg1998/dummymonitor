import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QSetting 1.0
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "../../qml/models" as HrPrComponents

Item {
    property alias alarmEnabled: _enabled_spo2.checked


    property alias level: _level_spo2.currentSelection

    property int alarmEnabledValue
    property int lowValueValue
    property int highValueValue
    property int levelValue


    ColumnLayout {
        anchors.fill: parent
        spacing: 25



        RowLayout {
            width: parent.width
            height: 40
            z: 0
          //  spacing: 40
            Layout.alignment: Qt.AlignHCenter


            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  10

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("SpO2")
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 20

                Switch {
                    id: _enabled_spo2
                    checked: alarmEnabledValue
                    onActionChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        //  Qt.callLater(saveCallback)
                    }

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10
                ComboBox {
                    id: _highValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false

                    onActivated: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        highValue =  _highValue.model[currentIndex];

                        updateModel(_lowValue,
                                    getFilteredValues(modelList[0],highValue - 1),
                                    lowValue);

                        dsAlarm.alarmSpo2Setting.spo2High = highValue
                        dsAlarm.emit_alarmSpo2Setting()
                        SettingsManager.setValue("spo2/alarm/highValue",highValue,"Spo2")



                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 40
                ComboBox {
                    id: _lowValue
                    font.pixelSize: 30
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    onActivated: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        lowValue =  _lowValue.model[currentIndex];

                        updateModel(_highValue,
                                    getFilteredValues(lowValue + 1 ,modelList[modelList.length - 1]),
                                    highValue);

                        dsAlarm.alarmSpo2Setting.spo2Low = lowValue
                        dsAlarm.emit_alarmSpo2Setting()
                        SettingsManager.setValue("spo2/alarm/lowValue",lowValue,"Spo2")


                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 40

                LevelButton {
                    id: _level_spo2
                    currentSelection: levelValue
                    anchors.verticalCenter: parent.verticalCenter
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        //  Qt.callLater(saveCallback)
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 100

                Switch {
                    id: record_spo2
                    anchors.verticalCenter: parent.verticalCenter
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        //  Qt.callLater(saveCallback)
                    }
                }
            }
        }

    }

    Component.onCompleted: {
        updateModel(_lowValue,
                    getFilteredValues(modelList[0], highValue - 1),
                    lowValue);

        updateModel(_highValue,
                    getFilteredValues(lowValue + 1, modelList[modelList.length - 1]),
                    highValue);
    }

}
