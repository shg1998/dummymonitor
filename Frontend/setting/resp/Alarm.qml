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

    property alias alarmEnabled: _enabled_resp.checked
  //  property alias lowValue: _resp_range.lowValue
  //  property alias highValue: _resp_range.highValue
    property alias level: _level_resp.currentSelection
    property alias alarmEnabledApnea: _enabled_apnea.checked
    property alias levelApnea: _level_apnea.currentSelection

    property int alarmEnabledValue
    property int lowValueValue
    property int highValueValue
    property int levelValue
    property int alarmEnabledApneaValue
    property int levelApneaValue

//    onLowValueValueChanged: {
//        _resp_range.lowValue=lowValueValue
//    }
//    onHighValueValueChanged: {
//        _resp_range.highValue=highValueValue
//    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 25
        RowLayout {
            width: parent.width
            height: 40
            z: 0
         //   spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  10

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("RR")+ mytrans.emptyString
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 20

                Switch {
                    id: _enabled_resp
                    checked: alarmEnabledValue
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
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

                        dsAlarm.alarmRespSetting.respHigh = highValue
                        dsAlarm.emit_alarmRespSetting()
                        SettingsManager.setValue("resp/alarm/highValue",highValue,"Resp")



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

                        dsAlarm.alarmRespSetting.respLow = lowValue
                        dsAlarm.emit_alarmRespSetting()
                        SettingsManager.setValue("resp/alarm/lowValue",lowValue,"Resp")


                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 40

                LevelButton {
                    id: _level_resp
                    currentSelection: levelValue
                    anchors.verticalCenter: parent.verticalCenter
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 100
                Switch {
                    id: _record_resp
                    anchors.verticalCenter: parent.verticalCenter
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                }
            }
        }

        RowLayout {
            width: parent.width
            height: 40
            z: 0
           // spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  10
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Apnea")+ mytrans.emptyString
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 20
                Switch {
                    id: _enabled_apnea
                    checked: alarmEnabledApneaValue
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10
                Item {

                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 40
                Item {

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 40
                LevelButton {
                    id: _level_apnea
                    filter: [Enumerations.ALARM_LEVEL_1]
                    currentSelection: levelApneaValue
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 100
                Switch {
                    id: _record_apnea
                    anchors.verticalCenter: parent.verticalCenter
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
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

            Rectangle {
                Layout.fillWidth: true
                height: 5
                Layout.leftMargin: 10
                Layout.alignment: Qt.AlignHCenter
                color: Qt.darker(Colors.theme.mute, 1.2)
                radius: 5
            }

        }

        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignLeft

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  10
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Apnea Delay")+ mytrans.emptyString
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.rightMargin: 10
                ComboBox {
                    id: _apneaDelay
                    unit: "Sec"
                    font.pixelSize: 30
                    currentIndex: apneaDelay
                    model: QConst.RESP_APNEADELAY
                    anchors.verticalCenter: parent.verticalCenter
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        apneaDelay = _apneaDelay.currentIndex
                        dsAlarm.alarmRespSetting.apneaDelay = apneaDelay;
                        dsAlarm.emit_alarmRespSetting()
                        SettingsManager.setValue("resp/alarm/apneaDelay",apneaDelay,"Resp")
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
