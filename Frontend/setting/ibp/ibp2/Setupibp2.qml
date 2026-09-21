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
    id: rootSetupibp2

    Component.onCompleted:  Qt.callLater(labelChangeCallback)


    function findPressureValue(currentValue) {
        const IBPScaleMmghList = QConst.getIBPScaleList(_labelibp2.currentValue,QConverter.ibpUnitTypeToString(Enumerations.IBP_UNIT_mmHg))

        const currentIBPScaleList = QConst.getIBPScaleList(_labelibp2.currentValue,_unitibp2.currentValue)

        return IBPScaleMmghList[currentIBPScaleList.indexOf(Number(currentValue))]
    }
    function labelChangeCallback() {
        //  const mmhgIBPScaleList = QConst.getIBPScaleList(_label.currentText,QConverter.ibpUnitTypeToString(Enumerations.IBP_UNIT_mmHg))

        _unitibp2.previousValue = _unitibp2.currentValue

        const newIBPScaleList = QConst.getIBPScaleList(_labelibp2.currentText, _unitibp2.currentText)
        const ScaleValues = QConst.getIBPScaleRange(_labelibp2.currentText,_unitibp2.currentText)

        _highScaleibp2.model = newIBPScaleList.slice(newIBPScaleList.indexOf(ScaleValues.LOW) + 1)
        _lowScaleibp2.model = newIBPScaleList.slice(0, newIBPScaleList.indexOf(ScaleValues.HIGH)) // in split function last value not selected
        _lowScaleibp2.currentIndex = _lowScaleibp2.model.indexOf(ScaleValues.LOW)
        _highScaleibp2.currentIndex = _highScaleibp2.model.indexOf(ScaleValues.HIGH)

        QDeviceProperty.ibp2SettingHighScale = _highScaleibp2.currentValue
        QDeviceProperty.ibp2SettingLowScale = _lowScaleibp2.currentValue

        dsIbp.ibp2Setting.highScale = findPressureValue(_highScaleibp2.currentText)
        dsIbp.ibp2Setting.lowScale = findPressureValue(_lowScaleibp2.currentText)
        dsIbp.ibp2Setting.label = _labelibp2.currentIndex
        dsIbp.emit_ibp2Setting()

    }
    function unitChangeCallback() {

        const newIBPScaleList =      QConst.getIBPScaleList(_labelibp2.currentValue,_unitibp2.currentValue)
        const previousIBPScaleList = QConst.getIBPScaleList(_labelibp2.currentValue,_unitibp2.previousValue)

        const previousHighScaleValue = Number(_highScaleibp2.currentValue)
        const previousLowScaleValue = Number(_lowScaleibp2.currentValue)



        const indexDefaultHigh = previousIBPScaleList.indexOf(previousHighScaleValue)
        const indexDefaultLow = previousIBPScaleList.indexOf(previousLowScaleValue)

        _highScaleibp2.model = newIBPScaleList.slice(indexDefaultLow + 1)
        _lowScaleibp2.model = newIBPScaleList.slice(0, indexDefaultHigh)

        let indexHigh = _highScaleibp2.model.indexOf(newIBPScaleList[indexDefaultHigh])
        let indexLow = _lowScaleibp2.model.indexOf(newIBPScaleList[indexDefaultLow])

        _highScaleibp2.currentIndex  =  indexHigh !== -1 ? indexHigh : 0
        _lowScaleibp2.currentIndex  =  indexLow !== -1 ? indexLow : 0


//        calibValueID.text = QConverter.unitPressureConvert(
//                           unitID.previousEnumValue, unitID.currentEnumValue,
//                           Number(calibValueID.text))


        QDeviceProperty.ibp2SettingHighScale = _highScaleibp2.currentValue
        QDeviceProperty.ibp2SettingLowScale = _lowScaleibp2.currentValue
        dsIbp.ibp2Setting.highScale = findPressureValue(_highScaleibp2.currentValue)
        dsIbp.ibp2Setting.lowScale = findPressureValue(_lowScaleibp2.currentValue)
        dsIbp.ibp2Setting.unit = _unitibp2.currentIndex
        dsIbp.emit_ibp2Setting()

         _unitibp2.previousValue = _unitibp2.currentValue
    }


    function adjustScaleCallback(value) {
        const ibpMmhgList = QConst.getIBPScaleList(_labelibp2.currentValue,QConverter.ibpUnitTypeToString(Enumerations.IBP_UNIT_mmHg))
        const currentIBPScaleList = QConst.getIBPScaleList(_labelibp2.currentValue,_unitibp2.currentValue)

        const AdjustLowIndex = ibpMmhgList.indexOf(value.adjustLowScale)
        const AdjustHighIndex = ibpMmhgList.indexOf(value.adjustHighScale)

        const crrentAdjustLowValue = currentIBPScaleList[AdjustLowIndex]
        const currentAdjustHighValue = currentIBPScaleList[AdjustHighIndex]

        const currentLowList = currentIBPScaleList.slice(0, AdjustLowIndex + 1)
        const currentHighList = currentIBPScaleList.slice(AdjustLowIndex + 1)

        const currentLowIndex = currentLowList.indexOf(crrentAdjustLowValue)
        const currentHighIndex = currentHighList.indexOf(currentAdjustHighValue)

        _lowScaleibp2.model = currentLowList
        _highScaleibp2.model = currentHighList

        _lowScaleibp2.currentIndex = currentLowIndex
        _highScaleibp2.currentIndex = currentHighIndex

        QDeviceProperty.ibp2SettingHighScale = _highScaleibp2.currentValue
        QDeviceProperty.ibp2SettingLowScale = _lowScaleibp2.currentValue

        dsIbp.ibp2Setting.lowScale = value.adjustLowScale
        dsIbp.ibp2Setting.highScale = value.adjustHighScale
        dsIbp.emit_ibp2Setting()

    }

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
                    text: qsTr("Label")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _labelibp2
                    font.pixelSize: 25
                    currentIndex: dsIbp.ibp2Setting.label
                    model: QConverter.ibpLabelTypeToList()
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
                    onActivated:  {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        labelChangeCallback()
                        dsIbp.ibp2Setting.label = _labelibp2.currentIndex
                        dsIbp.emit_ibp2Setting()
                        SettingsManager.setValue("ibp2/label",dsIbp.ibp2Setting.label,"IBP")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("High Scale")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _highScaleibp2
                     width: 150
                    unit: _unitibp2.currentText
                    model: QConst.getIBPScaleList(_labelibp2.currentValue,_unitibp2.currentValue)
                    enabled: !dsIbp.ibp2Setting.alwaysAutoScale
                    font.pixelSize: 30
                    currentIndex: highScaleibp2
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

                        highScaleibp2 = _highScaleibp2.currentValue

                        const newLowScaleList = QConst.getIBPScaleList(_labelibp2.currentValue, _unitibp2.currentValue)
                        const lowScaleCurrentValue = Number(_lowScaleibp2.currentText)
                        _lowScaleibp2.model = newLowScaleList.slice(0, newLowScaleList.indexOf(Number(currentText)))
                        _lowScaleibp2.currentIndex = _lowScaleibp2.model.indexOf(lowScaleCurrentValue)

                       // dsIbp.ibp1Setting.highScale = findPressureValue(highScale)
                        //dsIbp.emit_ibp1Setting()
                        unitChangeCallback()

                        SettingsManager.setValue("ibp2/highScale",highScaleibp2,"IBP")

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
                    text: qsTr("Filter")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _filteribp2
                    font.pixelSize: 30
                    currentIndex: dsIbp.ibp2Setting.filter
                    unit: "Hz"
                    model: QConverter.ibpFilterTypeToList()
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

                        dsIbp.ibp2Setting.filter = _filteribp2.currentIndex
                        dsIbp.emit_ibp2Setting()
                        SettingsManager.setValue("ibp2/filter",dsIbp.ibp2Setting.filter,"IBP")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Low Scale")+ mytrans.emptyString
                }
            }

            Item {
                id: ibp2test
                width: 210
                height: parent.height

                ComboBox {
                    id: _lowScaleibp2
                     width: 150
                    unit: _unitibp2.currentText
                    enabled: !dsIbp.ibp2Setting.alwaysAutoScale
                    font.pixelSize: 30
                    model: QConst.getIBPScaleList(_labelibp2.currentValue,_unitibp2.currentValue)
                    currentIndex: lowScaleibp2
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
                    onActivated:  {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        lowScaleibp2 = _lowScaleibp2.currentValue
                        const newHighScaleList = QConst.getIBPScaleList(_labelibp2.currentValue, _unitibp2.currentValue)
                        const highScaleCurrentValue = Number(_highScaleibp2.currentText)
                        _highScaleibp2.model = newHighScaleList.slice(newHighScaleList.indexOf(Number(currentText)) + 1)
                        _highScaleibp2.currentIndex = _highScaleibp2.model.indexOf(highScaleCurrentValue)

                       // dsIbp.ibp1Setting.lowScale = findPressureValue(lowScale)
                       // dsIbp.emit_ibp1Setting()
                        unitChangeCallback()
                        SettingsManager.setValue("ibp2/lowScale",lowScaleibp2,"IBP")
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
                    text: qsTr("Unit")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _unitibp2
                    enabled: false
                    property string previousValue: currentValue
                    font.pixelSize: 25
                    currentIndex: dsIbp.ibp2Setting.unit
                   // previousValue:currentValue
                    model: QConverter.ibpUnitTypeToList()
                    //                    property int currentEnumValue: QConverter.ibpUnitTypeToInt(
                    //                                                       currentValue)
                    //                    property int previousEnumValue: QConverter.ibpUnitTypeToInt(
                    //                                                        previousValue)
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

                        unitibp2 = _unitibp2.currentIndex
                        unitChangeCallback()

                        SettingsManager.setValue("ibp2/unit",dsIbp.ibp2Setting.unit,"IBP")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Always Auto Scale")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                Switch {
                    id: _alwaysAutoScaleibp2
                    checked: dsIbp.ibp2Setting.alwaysAutoScale
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dsDevice.resetSignal()
                        dsIbp.ibp2Setting.alwaysAutoScale = _alwaysAutoScaleibp2.checked
                        dsIbp.emit_ibp2Setting()
                        SettingsManager.setValue("ibp2/alwaysAutoScale",dsIbp.ibp2Setting.alwaysAutoScale,"IBP")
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
                    id: _sweepibp2
                    currentIndex: dsIbp.ibp2Setting.sweep
                    unit: "mm/s"
                    model: QConverter.ibpSweepTypeToList()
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


                        dsIbp.ibp2Setting.sweep = _sweepibp2.currentIndex
                        dsIbp.emit_ibp2Setting()
                        SettingsManager.setValue("ibp2/sweep",dsIbp.ibp2Setting.sweep,"IBP")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Art. Cath. Dis. Alm.")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                anchors.leftMargin: 0
                Switch {
                    id: _artCathDisconnectALMibp2
                    checked: dsIbp.ibp2Setting.artCathDisconnectALM
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dsIbp.ibp2Setting.artCathDisconnectALM = _artCathDisconnectALMibp2.checked
                        dsIbp.emit_ibp2Setting()
                        SettingsManager.setValue("ibp2/artCathDisconnectALM",dsIbp.ibp2Setting.artCathDisconnectALM,"IBP")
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
                    text: qsTr("Grid")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                Switch {
                    id: _gridibp2
                    checked: dsIbp.ibp2Setting.grid
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                        dsIbp.ibp2Setting.grid = _gridibp2.checked
                        dsIbp.emit_ibp2Setting()
                        SettingsManager.setValue("ibp2/grid",dsIbp.ibp2Setting.grid,"IBP")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("PPV Measurement")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                Switch {
                    id: _ppvMeasurementibp2
                    checked: dsIbp.ibp2Setting.ppvMeasurement
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                        dsIbp.ibp2Setting.ppvMeasurement = _ppvMeasurementibp2.checked
                        dsIbp.emit_ibp2Setting()
                        SettingsManager.setValue("ibp2/ppvMeasurement",dsIbp.ibp2Setting.ppvMeasurement,"IBP")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }
    }
}
