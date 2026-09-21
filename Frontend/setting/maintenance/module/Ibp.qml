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
                text: QConverter.ibpLabelTypeToString(dsIbp.ibp1Setting.label)+" - "+calibcoeff.toFixed(3)
            }
        }

        Item {
            width: 210
            height: parent.height

            QWaitButton {
                id: calibBtnID
                width: BaseSize.menu.footer.buttonWidth
                height: BaseSize.menu.footer.buttonHeight
                anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
                font.pixelSize: 20
                defaultText: qsTr("Calib")+ mytrans.emptyString
               // ButtonGroup.group: actionBtnsID
               // visible: !GeneralSetting.menu.isMainMenu
               // enabled: !actionBtnsID.checkedButton.checked
                opacity: enabled ? 1 : 0.5
                onCheckedChanged:{
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    dsIbp.ibp1Setting.calib = checked
                    dsIbp.emit_ibp1Setting()

                }

                ToolTip {
                    id: calibTipID
                    visible: text !== "" ? true : false
                    timeout: 5000
                    font.pixelSize: 15
                    textColor: Colors.dark
                    color: Colors.theme.secondary
                }
            }

        }


        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("IBP1 Calib value")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _calibValue
                font.pixelSize: 30
                currentIndex: calibValue
                model:QConst.IBP_CALIBVALUE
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

                    calibValue = _calibValue.currentIndex
                    dsIbp.ibp1Setting.calibValue = _calibValue.currentValue
                    dsIbp.emit_ibp1Setting()

                    SettingsManager.setValue("ibp/calibValue",calibValue,"IBP")

                }

                anchors.verticalCenter: parent.verticalCenter
            }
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
                text: QConverter.ibpLabelTypeToString(dsIbp.ibp2Setting.label)+" - "+ibp2calibcoeff.toFixed(3)
            }
        }

        Item {
            width: 210
            height: parent.height

            QWaitButton {
                id: ibp2calibBtnID
                width: BaseSize.menu.footer.buttonWidth
                height: BaseSize.menu.footer.buttonHeight
                anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
                font.pixelSize: 20
                defaultText: qsTr("Calib")+ mytrans.emptyString
               // ButtonGroup.group: actionBtnsID
               // visible: !GeneralSetting.menu.isMainMenu
               // enabled: !actionBtnsID.checkedButton.checked
                opacity: enabled ? 1 : 0.5
                onCheckedChanged:{
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    dsIbp.ibp2Setting.calib = checked
                    dsIbp.emit_ibp2Setting()

                }

                ToolTip {
                    id: ibp2calibTipID
                    visible: text !== "" ? true : false
                    timeout: 5000
                    font.pixelSize: 15
                    textColor: Colors.dark
                    color: Colors.theme.secondary
                }
            }

        }


        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("IBP2 Calib value")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _ibp2calibValue
                font.pixelSize: 30
                currentIndex: ibp2calibValue
                model:QConst.IBP_CALIBVALUE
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

                    ibp2calibValue = _ibp2calibValue.currentIndex
                    dsIbp.ibp2Setting.calibValue = _ibp2calibValue.currentValue
                    dsIbp.emit_ibp2Setting()

                    SettingsManager.setValue("ibp2/calibValue",ibp2calibValue,"IBP")

                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

    }

    function ibpDataCallback(ibp1Result) {

        switch (ibp1Result.msgCalib) {
                case Enumerations.IBP_CALIB_INIT:
                    break
                case Enumerations.IBP_CALIB_OVER_RANGE:
                    calibTipID.text = qsTr("IBP_CALIB_OVER_RANGE")
                    calibBtnID.checked = false
                    break
                case Enumerations.IBP_CALIB_UNSTABLE_PRESSURE:
                    calibTipID.text = qsTr("IBP_CALIB_UNSTABLE_PRESSURE")
                    calibBtnID.checked = false
                    break
                case Enumerations.IBP_CALIB_OK:
                    calibTipID.text = qsTr("IBP_CALIB_OK")
                    calibBtnID.checked = false
                    calibcoeff = ibp1Result.adjustCalibCoeff
                    dsIbp.ibp1Setting.calibCoeff = calibcoeff
                    dsIbp.emit_ibp1Setting()
                    break
                case Enumerations.IBP_CALIB_IN_PROGRESS:
                    calibTipID.text = ""
                    break
                }

    }

    function ibp2DataCallback(ibp1Result) {

        switch (ibp1Result.msgCalib) {
                case Enumerations.IBP_CALIB_INIT:
                    break
                case Enumerations.IBP_CALIB_OVER_RANGE:
                    ibp2calibTipID.text = qsTr("IBP_CALIB_OVER_RANGE")
                    ibp2calibBtnID.checked = false
                    break
                case Enumerations.IBP_CALIB_UNSTABLE_PRESSURE:
                    ibp2calibTipID.text = qsTr("IBP_CALIB_UNSTABLE_PRESSURE")
                    ibp2calibBtnID.checked = false
                    break
                case Enumerations.IBP_CALIB_OK:
                    ibp2calibTipID.text = qsTr("IBP_CALIB_OK")
                    ibp2calibBtnID.checked = false
                    ibp2calibcoeff = ibp2Result.adjustCalibCoeff
                    dsIbp.ibp2Setting.calibCoeff = ibp2calibcoeff
                    dsIbp.emit_ibp2Setting()
                    break
                case Enumerations.IBP_CALIB_IN_PROGRESS:
                    ibp2calibTipID.text = ""
                    break
                }

    }

    Component.onCompleted: {
        dsIbp.ibp1ResultChanged.connect(ibpDataCallback)
        dsIbp.ibp2ResultChanged.connect(ibp2DataCallback)
    }
}
