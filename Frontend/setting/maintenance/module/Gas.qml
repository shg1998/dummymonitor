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
                text: qsTr("GAS")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _gas
                font.pixelSize: 30
                currentIndex: gasProduct === Enumerations.GAS_OFF ? 0 : 1
                model: [
                    QConverter.gasProductToString(Enumerations.GAS_OFF),
                    QConverter.gasProductToString(Enumerations.GAS_CO2)
                ]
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

                    gasProduct = _gas.currentIndex

                    dsGas.isGas = gasProduct !== 0

                    //dsSignal.isGas(gasProduct !== 0)

                    SettingsManager.setValue("gas/isModuleActive",gasProduct,"GAS")




                    dsResp.respSetting.isModuleActive = !dsGas.isGas
                    dsResp.emit_respSetting()

                    dsGas.gasSetting.isModuleActive = dsGas.isGas

                    dsGas.emit_gasSetting()

                    SettingsManager.setValue("resp/isModuleActive",!dsGas.isGas,"Resp")
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }


    }

}
