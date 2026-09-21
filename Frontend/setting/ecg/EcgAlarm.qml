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


    function updatelevel_hr_pr(level){
        _level_hr_pr.currentSelection = level
    }

    RowLayout {
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 10

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("HR/PR")+ mytrans.emptyString
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 10

            Switch {
                id: _enabled_hr_pr
                checked: enabled_hr_pr
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_hr_pr = _enabled_hr_pr.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR,enabled_hr_pr)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/alarm/enabled_hr_pr",enabled_hr_pr,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0
            ComboBox {
                id: _tachyRate
                font.pixelSize: 30
                currentIndex: model.indexOf(tachyRate)
                model: getFilteredExtremeTachBrady(bradyRate + 1, extremeTachyRate - 1)
                unit: "bpm"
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
                onActivated:
                {
                    selectionHappened = true
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    tachyRate = _tachyRate.acceptedValue()

                    updateModelExtremeTachBrady(_bradyRate, getFilteredExtremeTachBrady(extremeBradyRate + 1, tachyRate - 1), bradyRate);
                    updateModelExtremeTachBrady(_extremeTachyRate, getFilteredExtremeTachBrady(tachyRate + 1, modelExtremeTachBrady[modelExtremeTachBrady.length - 1]), extremeTachyRate);


                    dsAlarm.alarmEcgSetting.tachyRate = tachyRate
                    dsAlarm.emit_alarmEcgSetting()

                    SettingsManager.setValue("ecg/alarm/tachyRate",tachyRate,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30
            ComboBox {
                id: _bradyRate
                font.pixelSize: 30
                model: getFilteredExtremeTachBrady(extremeBradyRate + 1, tachyRate - 1)
                currentIndex: model.indexOf(bradyRate)
                unit: "bpm"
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
                onActivated:
                {
                    selectionHappened = true
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    bradyRate = _bradyRate.acceptedValue()

                    updateModelExtremeTachBrady(_extremeBradyRate, getFilteredExtremeTachBrady(modelExtremeTachBrady[0], bradyRate - 1), extremeBradyRate);
                    updateModelExtremeTachBrady(_tachyRate, getFilteredExtremeTachBrady(bradyRate + 1, extremeTachyRate - 1), tachyRate);

                    dsAlarm.alarmEcgSetting.bradyRate = bradyRate
                    dsAlarm.emit_alarmEcgSetting()

                    SettingsManager.setValue("ecg/alarm/bradyRate",bradyRate,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30

            LevelButton {
                id: _level_hr_pr
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_hr_pr
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                  //  level_hr_pr = _level_hr_pr.currentSelection
                    levelTachyBradyCallback(currentSelection)
//                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR,level_hr_pr)
//                    dsAlarm.emit_alarmEcgSetting()
//                    SettingsManager.setValue("ecg/alarm/level_hr_pr",level_hr_pr,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30
            Switch {
                id: ecgRecordID
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    //saveCallback()
                }
            }
        }

    }

    RowLayout {
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Extreme Tachy")+ mytrans.emptyString
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 20

            Switch {
                id: _enabled_extreme_tachy
                enabled: false
                anchors.verticalCenter: parent.verticalCenter
                checked: enabled_extreme_tachy
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_extreme_tachy = _enabled_extreme_tachy.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY,enabled_extreme_tachy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/alarm/enabled_extreme_tachy",enabled_extreme_tachy,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0
            ComboBox {
                id: _extremeTachyRate
                font.pixelSize: 30
                currentIndex: model.indexOf(extremeTachyRate)
                model: getFilteredExtremeTachBrady(tachyRate + 1, modelExtremeTachBrady[modelExtremeTachBrady.length - 1])
                unit: "bpm"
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
                onActivated:
                {
                    selectionHappened = true
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    extremeTachyRate = _extremeTachyRate.acceptedValue()

                    updateModelExtremeTachBrady(_tachyRate, getFilteredExtremeTachBrady(bradyRate + 1, extremeTachyRate - 1), tachyRate);

                    dsAlarm.alarmEcgSetting.extremeTachyRate = extremeTachyRate
                    dsAlarm.emit_alarmEcgSetting()

                    SettingsManager.setValue("ecg/alarm/extremeTachyRate",extremeTachyRate,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30

            QText {
                font.pixelSize: 30
                text: qsTr("")
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30

            LevelButton {
                id: _level_extreme_tachy
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_extreme_tachy
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_extreme_tachy = _level_extreme_tachy.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY,level_extreme_tachy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/alarm/level_extreme_tachy",level_extreme_tachy,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30

            Switch {
                anchors.verticalCenter: parent.verticalCenter
                // onClicked: saveCallback()
            }
        }
    }

    RowLayout {
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Extreme Brady")+ mytrans.emptyString
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 20

            Switch {
                id: _enabled_extreme_brady
                enabled: false
                anchors.verticalCenter: parent.verticalCenter
                checked: enabled_extreme_brady
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_extreme_brady = _enabled_extreme_brady.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY,enabled_extreme_brady)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/alarm/enabled_extreme_brady",enabled_extreme_brady,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            QText {
                font.pixelSize: 30
                text: qsTr("")
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30
            ComboBox {
                id: _extremeBradyRate
                font.pixelSize: 30
                currentIndex: model.indexOf(extremeBradyRate)
                model: getFilteredExtremeTachBrady(modelExtremeTachBrady[0], bradyRate - 1)
                unit: "bpm"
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
                onActivated:
                {
                    selectionHappened = true
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    extremeBradyRate = _extremeBradyRate.acceptedValue()

                    updateModelExtremeTachBrady(_bradyRate, getFilteredExtremeTachBrady(extremeBradyRate + 1, tachyRate - 1), bradyRate);

                    dsAlarm.alarmEcgSetting.extremeBradyRate = extremeBradyRate
                    dsAlarm.emit_alarmEcgSetting()

                    SettingsManager.setValue("ecg/alarm/extremeBradyRate",extremeBradyRate,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30

            LevelButton {
                id: _level_extreme_brady
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_extreme_brady
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_extreme_brady = _level_extreme_brady.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY,level_extreme_brady)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/alarm/level_extreme_brady",level_extreme_brady,"Ecg")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 30

            Switch {
                anchors.verticalCenter: parent.verticalCenter
                // onClicked: saveCallback()
            }
        }
    }
    function updateModelExtremeTachBrady(comboBox, newModel, oldValue) {
        comboBox.model = newModel;
        let index = newModel.indexOf(oldValue);
        comboBox.currentIndex = index !== -1 ? index : 0;  // اگر مقدار قبلی موجود نیست، مقدار اول انتخاب شود
    }
    function syncRates() {
        updateModelExtremeTachBrady(_tachyRate,
            getFilteredExtremeTachBrady(bradyRate + 1, extremeTachyRate - 1), tachyRate)
        updateModelExtremeTachBrady(_bradyRate,
            getFilteredExtremeTachBrady(extremeBradyRate + 1, tachyRate - 1), bradyRate)
        updateModelExtremeTachBrady(_extremeTachyRate,
            getFilteredExtremeTachBrady(tachyRate + 1, modelExtremeTachBrady[modelExtremeTachBrady.length - 1]), extremeTachyRate)
        updateModelExtremeTachBrady(_extremeBradyRate,
            getFilteredExtremeTachBrady(modelExtremeTachBrady[0], bradyRate - 1), extremeBradyRate)
    }

    Component.onCompleted: {
       // console.log("***EcgAlarm")
        syncRates()
    }

}

