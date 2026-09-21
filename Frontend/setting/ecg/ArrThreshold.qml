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
    property bool isActive: false
    Component.onCompleted: isActive = true
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Asystole Delay")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _asystoleID
                font.pixelSize: 30
                currentIndex: asystoleDelay
                model: QConst.ASYSTOLE_DELAY
                unit: "Sec"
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

                    asystoleDelay = _asystoleID.currentIndex

                    dsAlarm.alarmEcgSetting.asystoleDelay = asystoleDelay
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arrthreshold/asystoleDelay",asystoleDelay,"Ecg")
                }
            }

        }
        Item {
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "Multif PVCs Window"
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _multiformWindow
                anchors.verticalCenter: parent.verticalCenter
                font.pixelSize: 30
                currentIndex: multiformWindow
                model: QConst.MULTI_PVCS
                unit: "beats"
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

                    multiformWindow = _multiformWindow.currentIndex
                    dsAlarm.alarmEcgSetting.multiformWindow = multiformWindow//_multiformWindow.acceptedValue()
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arrthreshold/multiformWindow",multiformWindow,"Ecg")
                }
            }

        }
    }

    RowLayout {
        // ROW 2
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "Extreme Tachy"
            }
        }

        Item {
            width: 210
            height: parent.height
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
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "PVCs/min"
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _pvcPerMinCount
                font.pixelSize: 30
                currentIndex: pvcPerMinCount
                model: QConst.PVCS_MIN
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

                    pvcPerMinCount = _pvcPerMinCount.currentIndex
                    dsAlarm.alarmEcgSetting.pvcPerMinCount = pvcPerMinCount//_pvcPerMinCount.acceptedValue()
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arrthreshold/pvcPerMinCount",pvcPerMinCount,"Ecg")
                }
            }

        }
    }

    RowLayout {
        // ROW 3
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "Tachy (HR High)"
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _tachyRate
                font.pixelSize: 30
                model: getFilteredExtremeTachBrady(bradyRate + 1, extremeTachyRate - 1)
                currentIndex: model.indexOf(tachyRate)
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
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "Pauses/min"
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _pausePerMinCount
                font.pixelSize: 30
                currentIndex: pausePerMinCount
                model: QConst.PAUSE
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

                    pausePerMinCount = _pausePerMinCount.currentIndex
                    dsAlarm.alarmEcgSetting.pausePerMinCount = pausePerMinCount//_pausePerMinCount.acceptedValue()
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arrthreshold/pausePerMinCount",pausePerMinCount,"Ecg")
                }
            }
        }
    }

    RowLayout {
        // ROW 4
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "Brady (HR Low)"
            }
        }

        Item {
            width: 210
            height: parent.height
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
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "Pause Threshold"
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _pauseThreshold
                font.pixelSize: 30
                currentIndex: pauseThreshold
                model: QConst.PAUSE_THRESHOLD
                unit: "Sec"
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

                    pauseThreshold = _pauseThreshold.currentIndex
                    dsAlarm.alarmEcgSetting.pauseThreshold = pauseThreshold//_pauseThreshold.acceptedValue()
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arrthreshold/pauseThreshold",pauseThreshold,"Ecg")
                }
            }
        }
    }

    RowLayout {
        // ROW 5
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "Extreme Brady"
            }
        }

        Item {
            width: 210
            height: parent.height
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
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "AF/Irr Rhy End Time"
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _aFibIrrEndTime
                font.pixelSize: 30
                currentIndex: aFibIrrEndTime
                model: QConst.AF_IRR
                unit: "min"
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

                    aFibIrrEndTime = _aFibIrrEndTime.currentIndex
                    dsAlarm.alarmEcgSetting.aFibIrrEndTime = aFibIrrEndTime//_aFibIrrEndTime.acceptedValue()
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arrthreshold/aFibIrrEndTime",aFibIrrEndTime,"Ecg")
                }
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
}

