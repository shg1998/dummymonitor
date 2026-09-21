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
    property alias tempT1Enabled:_enabled_temp_1.checked
    //    property alias tempT1Low:_tempT1low
    //    property alias tempT1High:_tempT1high
    property alias tempT1Level:_level_temp_1.currentSelection
    property alias tempT2Enabled:_enabled_temp_2.checked
//    property alias tempT2Low:_tempT2.lowValue
//    property alias tempT2High:_tempT2.highValue
    property alias tempT2Level:_level_temp_2.currentSelection
    property alias tempDTEnabled:_enabled_temp_dt.checked
//    property alias tempDTLow:_tempDT.lowValue
//    property alias tempDTHigh:_tempDT.highValue
    property alias tempDTLevel:_level_temp_dt.currentSelection

    property int tempT1EnabledValue
    property real tempT1LowValue
    property real tempT1HighValue
    property int tempT1LevelValue
    property int tempT2EnabledValue
    property real tempT2LowValue
    property real tempT2HighValue
    property int tempT2LevelValue
    property int tempDTEnabledValue
    property real tempDTLowValue
    property real tempDTHighValue
    property int tempDTLevelValue

    //    onTempT1LowValueChanged: {
    //        _tempT1low.currentValue = tempT1LowValue
    //    }
    //    onTempT1HighValueChanged: {
    //        _tempT1high.currentValue = tempT1HighValue
    //    }
//    onTempT2LowValueChanged: {
//        _tempT2.lowValue = tempT2LowValue
//    }
//    onTempT2HighValueChanged: {
//        _tempT2.highValue = tempT2HighValue
//    }
//    onTempDTLowValueChanged: {
//        _tempDT.lowValue = tempDTLowValue
//    }
//    onTempDTHighValueChanged: {
//        _tempDT.highValue = tempDTHighValue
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
                Layout.leftMargin:  0
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "T1"
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.rightMargin: 0
                Switch {
                    id: _enabled_temp_1
                    checked: tempT1EnabledValue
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
                Layout.leftMargin: 0
                ComboBox {
                    id: _tempT1high
                    font.pixelSize: 30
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
                        tempT1High =  _tempT1high.model[currentIndex];

                        updateModel(_tempT1low,
                                    getFilteredValues(modelList[0],tempT1High - 0.5),
                                    tempT1Low);

                        dsAlarm.alarmTempSetting.tempT1High = tempT1High
                        dsAlarm.emit_alarmTempSetting()
                        SettingsManager.setValue("temp/alarm/t1high",tempT1High,"Temp")
                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                ComboBox {
                    id: _tempT1low
                    font.pixelSize: 30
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
                        tempT1Low =  _tempT1low.model[currentIndex];

                        updateModel(_tempT1high,
                                    getFilteredValues(tempT1Low + 0.5 , modelList[modelList.length - 1]),
                                    tempT1High);

                        dsAlarm.alarmTempSetting.tempT1Low = tempT1Low
                        dsAlarm.emit_alarmTempSetting()
                        SettingsManager.setValue("temp/alarm/t1low",tempT1Low,"Temp")
                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                LevelButton {
                    id: _level_temp_1
                    currentSelection: tempT1LevelValue
                    anchors.verticalCenter: parent.verticalCenter
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        //  saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                Switch {
                    id: _record_temp_1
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
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  0
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "T2"
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  0
                Switch {
                    id: _enabled_temp_2
                    checked: tempT2EnabledValue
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
                Layout.leftMargin:  0
                ComboBox {
                    id: _tempT2high
                    font.pixelSize: 30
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
                        tempT2High =  _tempT2high.model[currentIndex];
                        updateModel(_tempT2low, getFilteredValues(modelList[0],tempT2High - 0.5), tempT2Low);

                        dsAlarm.alarmTempSetting.tempT2High = tempT2High
                        dsAlarm.emit_alarmTempSetting()
                        SettingsManager.setValue("temp/alarm/t2high",tempT2High,"Temp")
                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                ComboBox {
                    id: _tempT2low
                    font.pixelSize: 30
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
                        tempT2Low =  _tempT2low.model[currentIndex];

                        updateModel(_tempT2high, getFilteredValues(tempT2Low + 0.5 , modelList[modelList.length - 1]), tempT2High);

                        dsAlarm.alarmTempSetting.tempT2Low = tempT2Low
                        dsAlarm.emit_alarmTempSetting()
                        SettingsManager.setValue("temp/alarm/t2low",tempT2Low,"Temp")
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                LevelButton {
                    id: _level_temp_2
                    currentSelection: tempT2LevelValue
                    anchors.verticalCenter: parent.verticalCenter
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        //saveCallback()
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                Switch {
                    id: _record_temp_2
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
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin:  0
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "DT"
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                Switch {
                    id: _enabled_temp_dt
                    checked: tempDTEnabledValue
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
                Layout.leftMargin: 0
                ComboBox {
                    id: _tempDThigh
                    font.pixelSize: 30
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
                        tempDTHigh =  _tempDThigh.model[currentIndex];
                        updateModel(_tempDTlow, getFilteredValues(modelList[0],tempDTHigh - 0.5), tempDTLow);

                        dsAlarm.alarmTempSetting.tempDTHigh = tempDTHigh
                        dsAlarm.emit_alarmTempSetting()
                        SettingsManager.setValue("temp/alarm/dthigh",tempDTHigh,"Temp")
                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                ComboBox {
                    id: _tempDTlow
                    font.pixelSize: 30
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
                        tempDTLow =  _tempDTlow.model[currentIndex];

                        updateModel(_tempDThigh, getFilteredValues(tempDTLow + 0.5 , modelList[modelList.length - 1]), tempDTHigh);

                        dsAlarm.alarmTempSetting.tempDTLow = tempDTLow
                        dsAlarm.emit_alarmTempSetting()
                        SettingsManager.setValue("temp/alarm/dtlow",tempDTLow,"Temp")
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0
                LevelButton {
                    id: _level_temp_dt
                    currentSelection: tempDTLevelValue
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
                Layout.leftMargin: 0
                Switch {
                    id: record_temp_dt
                    anchors.verticalCenter: parent.verticalCenter
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        //  saveCallback()
                    }
                }
            }
        }

    }
    Component.onCompleted: {
        updateModel(_tempT1low,
                    getFilteredValues(modelList[0],tempT1High - 0.5),
                    tempT1Low);

        updateModel(_tempT1high,
                    getFilteredValues(tempT1Low + 0.5 , modelList[modelList.length - 1]),
                    tempT1High);

        updateModel(_tempT2low, getFilteredValues(modelList[0],tempT2High - 0.5), tempT2Low);
        updateModel(_tempT2high, getFilteredValues(tempT2Low + 0.5 , modelList[modelList.length - 1]), tempT2High);

        updateModel(_tempDTlow, getFilteredValues(modelList[0],tempDTHigh - 0.5), tempDTLow);
        updateModel(_tempDThigh, getFilteredValues(tempDTLow + 0.5 , modelList[modelList.length - 1]), tempDTHigh);
    }

}
