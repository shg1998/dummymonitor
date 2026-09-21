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
            width: 100
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("BFA")
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _bfa
                font.pixelSize: 30
                currentIndex: bfaModule
                model:[qsTr("off")+ mytrans.emptyString,qsTr("on")+ mytrans.emptyString]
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

                    bfaModule = _bfa.currentIndex
                    dsBfa.isBfa = bfaModule !== 0

                    dsBfa.bfaSetting.isModuleActive = dsBfa.isBfa
                    dsBfa.emit_bfaSetting()


                    SettingsManager.setValue("bfa/bfaModule",bfaModule,"BFA")
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }


    }


}
