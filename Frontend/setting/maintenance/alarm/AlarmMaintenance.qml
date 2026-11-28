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

    function pauseStatusAlarm(){

        dsAlarm.alarmSetting.pauseState = pauseStatus
        dsAlarm.alarmSetting.pauseInterval = pauseInterval

        if(pauseStatus == 0 && pauseInterval == 0){
            QDeviceProperty.alarmPauseIconSetting = "/alarm/audio-off"
            QDeviceProperty.alarmPauseNameSetting = "Audio"
        }else if(pauseStatus == 0 && pauseInterval != 0){
            QDeviceProperty.alarmPauseIconSetting = "/alarm/audio-pause"
            QDeviceProperty.alarmPauseNameSetting = "Audio"
        }else if(pauseStatus == 1 && pauseInterval == 0){
            QDeviceProperty.alarmPauseIconSetting = "/alarm/alarm-off"
            QDeviceProperty.alarmPauseNameSetting = "Alarm"
        }else if(pauseStatus == 1 && pauseInterval != 0){
            QDeviceProperty.alarmPauseIconSetting = "/alarm/alarm-pause"
            QDeviceProperty.alarmPauseNameSetting = "Alarm"
        }

    }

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
                text: qsTr("Reminder Status")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _reminderStatus
                width: 150
                font.pixelSize: 30
                currentIndex: nibpTimeout
                model:[qsTr("Off")+ mytrans.emptyString,qsTr("Re-alarm")+ mytrans.emptyString,qsTr("Notif")+ mytrans.emptyString]
                onActivated: {
                    dsAlarm.alarmSetting.reminderStatus = _reminderStatus.currentIndex
                    //  dsAlarm.emit_alarmSetting()
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Reminder Interval")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _reminderInterval
                font.pixelSize: 30
                currentIndex: nibpTimeout
                model:[1,2,3,5,10]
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

                    dsAlarm.alarmSetting.reminderInterval = _reminderInterval.currentIndex

                    //  dsAlarm.emit_alarmSetting()
                }

                anchors.verticalCenter: parent.verticalCenter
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
                text: qsTr("Pause Status")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _pauseStatus
                width: 150
                font.pixelSize: 30
                currentIndex: pauseStatus
                model:[qsTr("Audio")+ mytrans.emptyString,qsTr("Alarm")+ mytrans.emptyString]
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

                    pauseStatus = _pauseStatus.currentIndex
                    dsAlarm.alarmSetting.pauseState = pauseStatus
                    //  dsAlarm.emit_alarmSetting()
                    pauseName = _pauseStatus.currentText

                    SettingsManager.setValue("alarm/pauseStatus",pauseStatus,"ALARM")


                    pauseStatusAlarm()
                    Qt.callLater(() => { dsAlarm.iconUpdate()})


                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Pause Interval")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _pauseInterval
                font.pixelSize: 30
                currentIndex: pauseInterval
                model:[qsTr("Permanent")+ mytrans.emptyString,"1","2","3",]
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

                    pauseInterval = _pauseInterval.currentIndex

                     //dsAlarm.alarmSetting.pauseInterval = pauseInterval
                     //dsAlarm.emit_alarmSetting()

                    SettingsManager.setValue("alarm/pauseInterval",pauseInterval,"ALARM")

                    pauseStatusAlarm()

                    Qt.callLater(() => { dsAlarm.iconUpdate()})
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

    }

}

