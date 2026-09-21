import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import QtQml.Models 2.1

import "qrc:/qml/models"
import "qrc:/qml/style"

ObjectModel {
    id: parent

    function getScale() {
        switch(co2Unit){
        case Enumerations.GAS_CO2_UNIT_V:
            return QConverter.gasScale_VToList()

        case Enumerations.GAS_CO2_UNIT_mmHg:
            return QConverter.gasScale_mmHgToList()

        case Enumerations.GAS_CO2_UNIT_KPa:
            return QConverter.gasScale_KPaToList()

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
                text: qsTr("CO2 Unit")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _co2Unit
                enabled: false
                font.pixelSize: 30
                currentIndex: co2Unit
                model:QConverter.gasCo2UnitToList()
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


                    co2Unit = _co2Unit.currentIndex
                    dsGas.gasSetting.co2Unit = co2Unit
                     _scale.model = getScale()
                    dsGas.emit_gasSetting()
                    SettingsManager.setValue("gas/co2Unit",co2Unit,"GAS")


                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Work Mode")+ mytrans.emptyString
            }
        }

        Item {
            width: 300
            height: parent.height

            ComboBox {
                id: _workMode
                width: 220
                font.pixelSize: 25
                // "Self Test" (مقدار پروتکل 0) از لیست حذف شده؛ چون مقدار workMode
                // مستقیماً و بدون ترجمه به رجیستر سنسور فرستاده می‌شود (gas.cpp:148)،
                // Sleep=1 و Measurement=2 باید همچنان همان مقادیر را بفرستند
                currentIndex: Math.max(0, workMode - 1)
                model: QConverter.gasSensorModeToList().slice(1)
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


                    workMode = _workMode.currentIndex + 1
                    dsGas.gasSetting.workMode = workMode



                    dsGas.emit_gasSetting()
                    SettingsManager.setValue("gas/workMode",workMode,"GAS")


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
                text: qsTr("Sweep")+ mytrans.emptyString
            }
        }

        Item {
            width: 230
            height: parent.height

            ComboBox {
                id: _sweep
                unit: qsTr("mm/s")
                font.pixelSize: 30
                currentIndex: sweep
                model:QConverter.gasSweepToList()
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


                    sweep = _sweep.currentIndex
                    dsGas.gasSetting.sweep = sweep
                    dsGas.emit_gasSetting()

                  //  dsSignal.sweepCallbackGas(sweep);

                    SettingsManager.setValue("gas/sweep",sweep,"GAS")

                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Fill Signal")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            Switch {
                id: _fillSignal
                checked: fillSignal
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                    fillSignal = _fillSignal.checked
                    dsGas.gasSetting.fillSignal = fillSignal
                    dsGas.emit_gasSetting()
                    SettingsManager.setValue("gas/fillSignal",fillSignal,"GAS")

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
                text: qsTr("Scale")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _scale
                font.pixelSize: 30
                currentIndex: scaleSignal
                model:getScale()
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


                    scaleSignal = _scale.currentIndex
                    dsGas.gasSetting.scale = scaleSignal
                    dsGas.emit_gasSetting()
                    dsDevice.resetSignal();
                    SettingsManager.setValue("gas/scale",scaleSignal,"GAS")


                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

//        Item {
//            width: 210
//            height: parent.height
//            QText {
//                anchors.verticalCenter: parent.verticalCenter
//                text: "WaveForm"
//            }
//        }

//        Item {
//            width: 210
//            height: parent.height

//            ComboBox {
//                id: _waveForm
//                font.pixelSize: 30
//                currentIndex: waveForm
//                model:QConverter.gasWaveformToList()
//                onActivated: {

//                    waveForm = _waveForm.currentIndex
//                    dsGas.gasSetting.waveform = waveForm
//                    dsGas.emit_gasSetting()
//                    SettingsManager.setValue("gas/waveForm",waveForm,"GAS")


//                }

//                anchors.verticalCenter: parent.verticalCenter
//            }
//        }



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
                text: "O2 Compensate"
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _compensate
                unit:"%"
                font.pixelSize: 30
                // "Off" اول لیست است (GASCompensate) اما در پروتکل مقدارش
                // Enumerations.GAS_O2_COMPENSATE_Off (=8) است، نه ایندکس 0؛
                // پس ایندکس نمایش و مقدار پروتکل جداگانه تبدیل می‌شوند.
                currentIndex: compensate === Enumerations.GAS_O2_COMPENSATE_Off ? 0 : compensate + 1
                model:QConst.GASCompensate
                onActivated: {

                    compensate = _compensate.currentIndex === 0
                            ? Enumerations.GAS_O2_COMPENSATE_Off
                            : _compensate.currentIndex - 1
                    dsGas.gasSetting.compensate = compensate
                    dsGas.emit_gasSetting()
                    SettingsManager.setValue("gas/compensate",compensate,"GAS")


                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

//        Item {
//            width: 210
//            height: parent.height
//            QText {
//                anchors.verticalCenter: parent.verticalCenter
//                text: "Gas Unit"
//            }
//        }

//        Item {
//            width: 210
//            height: parent.height

//            ComboBox {
//                id: _gasUnit
//                font.pixelSize: 30
//                currentIndex: gasUnit
//                model:QConverter.gasUnitToList()
//                onActivated: {

//                    gasUnit = _gasUnit.currentIndex
//                    dsGas.gasSetting.gasUnit = gasUnit
//                    dsGas.emit_gasSetting()
//                    SettingsManager.setValue("gas/gasUnit",gasUnit,"GAS")

//                }

//                anchors.verticalCenter: parent.verticalCenter
//            }
//        }



    }

    RowLayout {
        // ROW 3
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

//        Item {
//            width: 210
//            height: parent.height
//            QText {
//                anchors.verticalCenter: parent.verticalCenter
//                text: "Agent"
//            }
//        }

//        Item {
//            width: 210
//            height: parent.height

//            ComboBox {
//                id: _agent
//                width: 220
//                font.pixelSize: 25
//                currentIndex: agent
//                model:QConverter.gasAgentToList()
//                onActivated: {

//                    agent = _agent.currentIndex
//                    dsGas.gasSetting.agent = agent
//                    dsGas.emit_gasSetting()

//                    SettingsManager.setValue("gas/agent",agent,"GAS")
//                }

//                anchors.verticalCenter: parent.verticalCenter
//            }
//        }

    }

}
