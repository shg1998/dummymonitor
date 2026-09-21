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
                text: qsTr("NIBP Timeout")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _nibpTimeout
                font.pixelSize: 30
                unit: qsTr("min")
                currentIndex: nibpTimeout
                model:QConverter.nibpTimeoutToList()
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

                    nibpTimeout = _nibpTimeout.currentIndex

                    dsNibp.timeout = nibpTimeout
                    dsNibp.nibpSetting.timeout = nibpTimeout
                    dsNibp.emit_nibpSetting()

                    SettingsManager.setValue("maintenance/other/nibpTimeout",nibpTimeout,"Maintenance")

                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Demo")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            Switch {
                id: _demo
                checked: false
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {
                    Qt.callLater(function() {
                        dsDevice.playeSound(3);
                        dsDevice.deviceSetting.demo = _demo.checked

                        if(_demo.checked){
                            dsEcg.ecgSetting.wire = Enumerations.ECG_WIRE_10
                            dsEcg.emit_ecgSetting()
                        }
//                        else{
//                            dsEcg.ecgSetting.wire =
//                            dsEcg.emit_ecgSetting()
//                        }



                        dsDevice.resetSignal();
                    })
                }
            }
        }

    }

}

