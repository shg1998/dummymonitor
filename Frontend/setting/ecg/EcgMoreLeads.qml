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
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ECG")+ mytrans.emptyString + " 2"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_2
                font.pixelSize: 30
                currentIndex: lead2
                model: QConverter.ecgLeadTypeToList(wire)
               // onModelChanged: currentIndex = Enumerations.ECG_LEAD_I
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

                    lead2 = _lead_2.currentIndex
                    leadCallBack(2, lead2,model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead2",lead2,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ECG")+ mytrans.emptyString + " 8"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_8
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                font.pixelSize: 30
                currentIndex: lead8
                model: QConverter.ecgLeadTypeToList()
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

                    lead8 = _lead_8.currentIndex
                    leadCallBack(8, lead8, model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead8",lead8,"Ecg")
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
                text: qsTr("ECG")+ mytrans.emptyString + " 3"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_3
                font.pixelSize: 30
                currentIndex: lead3
                model: QConverter.ecgLeadTypeToList(wire)
               // onModelChanged: currentIndex = Enumerations.ECG_LEAD_III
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

                    lead3 = _lead_3.currentIndex
                    leadCallBack(3, lead3,model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead3",lead3,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ECG")+ mytrans.emptyString + " 9"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_9
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                font.pixelSize: 30
                currentIndex: lead9
                model: QConverter.ecgLeadTypeToList()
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

                    lead9 = _lead_9.currentIndex
                    leadCallBack(9, lead9,model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead9",lead9,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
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
                text: qsTr("ECG")+ mytrans.emptyString + " 4"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_4
                font.pixelSize: 30
                currentIndex: lead4
                model: QConverter.ecgLeadTypeToList(wire)
               // onModelChanged: currentIndex = Enumerations.ECG_LEAD_aVR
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

                    lead4 = _lead_4.currentIndex
                    leadCallBack(4, lead4,
                                 model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead4",lead4,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ECG")+ mytrans.emptyString + " 10"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_10
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                font.pixelSize: 30
                currentIndex: lead10
                model: QConverter.ecgLeadTypeToList()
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

                    lead10 = _lead_10.currentIndex
                    leadCallBack(10, lead10,
                                 model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead10",lead10,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    RowLayout {
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ECG")+ mytrans.emptyString + " 5"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_5
                font.pixelSize: 30
                currentIndex: lead5
                model: QConverter.ecgLeadTypeToList(wire)
               // onModelChanged: currentIndex = Enumerations.ECG_LEAD_aVL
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

                    lead5 = _lead_5.currentIndex
                    leadCallBack(5, lead5,
                                 model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead5",lead5,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ECG")+ mytrans.emptyString + " 11"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_11
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                font.pixelSize: 30
                currentIndex: lead11
                model: QConverter.ecgLeadTypeToList()
                onUserAccepted: {
                    lead11 = _lead_11.currentIndex
                    leadCallBack(11, lead11,
                                 model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead11",lead11,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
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
                text: qsTr("ECG")+ mytrans.emptyString + " 6"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_6
                font.pixelSize: 30
                currentIndex: lead6
                model: QConverter.ecgLeadTypeToList(wire)
                //onModelChanged: currentIndex = Enumerations.ECG_LEAD_aVF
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

                    lead6 = _lead_6.currentIndex
                    leadCallBack(6, lead6,
                                 model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead6",lead6,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ECG")+ mytrans.emptyString + " 12"
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_12
                font.pixelSize: 30
                currentIndex: lead12
                visible: wire === Enumerations.ECG_WIRE_5 ? false : true
                model: QConverter.ecgLeadTypeToList()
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

                    lead12 = _lead_12.currentIndex
                    leadCallBack(12, lead12, model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead12",lead12,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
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
                text: qsTr("ECG")+ mytrans.emptyString + " 7"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _lead_7
                font.pixelSize: 30
                currentIndex: lead7
                model: QConverter.ecgLeadTypeToList(wire)
               // onModelChanged: currentIndex = Enumerations.ECG_LEAD_V1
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

                    lead7 = _lead_7.currentIndex
                    leadCallBack(7, lead7,
                                 model.indexOf(previousValue))
                    SettingsManager.setValue("ecg/lead7",lead7,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            //empty
        }

        Item {
            width: 210
            height: parent.height
            //empty
        }
    }
}

