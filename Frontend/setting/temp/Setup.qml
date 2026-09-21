
import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15
import QtQml.Models 2.1
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"

Item {
//    property alias unit:_unit.currentIndex
//    property alias t1Label:_t1Label.currentIndex
//    property alias t2Label:_t2Label.currentIndex

//    property int unitValue
//    property int t1LabelValue
//    property int t2LabelValue

    ColumnLayout {
        anchors.fill: parent
        spacing: 25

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
                    text: qsTr("Unit")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _unit
                    enabled: false
                    currentIndex: dsTemp.tempSetting.unit
                    model: QConverter.tempUnitTypeToList()
                    onActiveFocusChanged: {
                        // saveCallback()
                    }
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

                        dsTemp.tempSetting.unit = _unit.currentIndex
                        dsTemp.emit_tempSetting()
                        SettingsManager.setValue("temp/unit",dsTemp.tempSetting.unit,"Temp")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("T1 Label")
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _t1Label
                    model: QConverter.tempT1TypeToList()
                    currentIndex: dsTemp.tempSetting.t1Label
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
                        // saveCallback()

                        dsTemp.tempSetting.t1Label = _t1Label.currentIndex
                        dsTemp.emit_tempSetting()
                        SettingsManager.setValue("temp/t1Label",dsTemp.tempSetting.t1Label,"Temp")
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
                    text: qsTr("T2 Label")
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _t2Label
                    model: QConverter.tempT2TypeToList()
                    currentIndex: dsTemp.tempSetting.t2Label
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
                        // saveCallback()

                        dsTemp.tempSetting.t2Label = _t2Label.currentIndex
                        dsTemp.emit_tempSetting()
                        SettingsManager.setValue("temp/t2Label",dsTemp.tempSetting.t2Label,"Temp")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: ""
                }
            }

            Item {
                width: 210
                height: parent.height

                Item {
                    anchors.fill: parent
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            // Item {
            //     width: 210
            //     height: parent.height

            //     QText {
            //         anchors.verticalCenter: parent.verticalCenter
            //         text: "Show DT"
            //     }
            // }

            // Item {
            //     width: 210
            //     height: parent.height

            //     Switch {
            //         id: showID
            //         checked: false
            //         anchors.verticalCenter: parent.verticalCenter
            //         onCheckedChanged: {
            //             dsTemp.tempSetting.showTD = showID.checked
            //             saveCallback()
            //         }
            //     }
            // }
        }

    }
}
