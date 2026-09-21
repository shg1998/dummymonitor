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
    property alias lead: _lead.currentIndex
   // property alias gain: _gain.currentIndex
    property alias sweep: _sweep.currentIndex

    property int leadValue
    property int gainValue
    property int sweepValue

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
                    text: qsTr("lead")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _lead
                    font.pixelSize: 25
                    currentIndex: dsResp.respSetting.lead
                    model: QConverter.respLeadTypeToList()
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
                        dsDevice.playeSound(3);

                        dsResp.respSetting.lead = _lead.currentIndex
                        dsResp.emit_respSetting()
                        SettingsManager.setValue("resp/lead",dsResp.respSetting.lead,"Resp")
                    }

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Gain")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _gain
                    font.pixelSize: 25
                    currentIndex: dsResp.respSetting.gain
                    model: QConverter.respGainTypeToList()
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

                        dsResp.respSetting.gain = _gain.currentIndex
                        dsResp.emit_respSetting()
                        dsDevice.resetSignal()
                        SettingsManager.setValue("resp/gain",dsResp.respSetting.gain,"Resp")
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
                    text: qsTr("Sweep")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _sweep
                    font.pixelSize: 25
                    currentIndex: dsResp.respSetting.sweep
                    unit: "mm/s"
                    model: QConverter.respSweepTypeToList()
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

                        dsResp.respSetting.sweep = _sweep.currentIndex
                        dsResp.emit_respSetting()
                        SettingsManager.setValue("resp/sweep",dsResp.respSetting.sweep,"Resp")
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
                }
            }
        }
    }
}
