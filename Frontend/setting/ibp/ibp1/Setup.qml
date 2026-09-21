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

    //    property alias label:_label.currentIndex
    //    property alias highScale:_highScale.currentIndex
    //    property alias lowScale:_lowScale.currentIndex
    //    property alias filter:_filter.currentIndex
    //    property alias unit:_unit.currentIndex
    //    property alias alwaysAutoScale:_alwaysAutoScale.checked
    //    property alias sweep:_sweep.currentIndex
    //    property alias artCathDisconnectALM:_artCathDisconnectALM.checked
    //    property alias grid:_grid.checked
    //    property alias ppvMeasurement:_ppvMeasurement.checked

    //    property int labelValue
    //    property int highScaleValue
    //    property int lowScaleValue
    //    property int filterValue
    //    property int unitValue
    //    property bool alwaysAutoScaleValue
    //    property int sweepValue
    //    property bool artCathDisconnectALMValue
    //    property bool gridValue
    //    property bool ppvMeasurementValue


    Component.onCompleted:  labelChangeCallback()
    //  onLabelChanged:  labelChangeCallback()


    function findPressureValue(currentValue) {
        const IBPScaleMmghList = QConst.getIBPScaleList(_label.currentValue,QConverter.ibpUnitTypeToString(Enumerations.IBP_UNIT_mmHg))

        const currentIBPScaleList = QConst.getIBPScaleList(_label.currentValue,_unit.currentValue)

        return IBPScaleMmghList[currentIBPScaleList.indexOf(Number(currentValue))]
    }
    function labelChangeCallback() {
        //  const mmhgIBPScaleList = QConst.getIBPScaleList(_label.currentText,QConverter.ibpUnitTypeToString(Enumerations.IBP_UNIT_mmHg))

        _unit.previousValue = _unit.currentValue

        const newIBPScaleList = QConst.getIBPScaleList(_label.currentText, _unit.currentText)
        const ScaleValues = QConst.getIBPScaleRange(_label.currentText,_unit.currentText)

        _highScale.model = newIBPScaleList.slice(newIBPScaleList.indexOf(ScaleValues.LOW) + 1)
        _lowScale.model = newIBPScaleList.slice(0, newIBPScaleList.indexOf(ScaleValues.HIGH)) // in split function last value not selected
        _lowScale.currentIndex = _lowScale.model.indexOf(ScaleValues.LOW)
        _highScale.currentIndex = _highScale.model.indexOf(ScaleValues.HIGH)

        QDeviceProperty.ibp1SettingHighScale = _highScale.currentValue
        QDeviceProperty.ibp1SettingLowScale = _lowScale.currentValue

        dsIbp.ibp1Setting.highScale = findPressureValue(_highScale.currentText)
        dsIbp.ibp1Setting.lowScale = findPressureValue(_lowScale.currentText)
        dsIbp.ibp1Setting.label = _label.currentIndex
        dsIbp.emit_ibp1Setting()

    }
    function unitChangeCallback() {

        const newIBPScaleList =      QConst.getIBPScaleList(_label.currentValue,_unit.currentValue)
        const previousIBPScaleList = QConst.getIBPScaleList(_label.currentValue,_unit.previousValue)

        const previousHighScaleValue = Number(_highScale.currentValue)
        const previousLowScaleValue = Number(_lowScale.currentValue)



        const indexDefaultHigh = previousIBPScaleList.indexOf(previousHighScaleValue)
        const indexDefaultLow = previousIBPScaleList.indexOf(previousLowScaleValue)

        _highScale.model = newIBPScaleList.slice(indexDefaultLow + 1)
        _lowScale.model = newIBPScaleList.slice(0, indexDefaultHigh)

        let indexHigh = _highScale.model.indexOf(newIBPScaleList[indexDefaultHigh])
        let indexLow = _lowScale.model.indexOf(newIBPScaleList[indexDefaultLow])

        _highScale.currentIndex  =  indexHigh !== -1 ? indexHigh : 0
        _lowScale.currentIndex  =  indexLow !== -1 ? indexLow : 0

        //        calibValueID.text = QConverter.unitPressureConvert(
        //                           unitID.previousEnumValue, unitID.currentEnumValue,
        //                           Number(calibValueID.text))


        QDeviceProperty.ibp1SettingHighScale = _highScale.currentValue
        QDeviceProperty.ibp1SettingLowScale = _lowScale.currentValue
        dsIbp.ibp1Setting.highScale = findPressureValue(_highScale.currentValue)
        dsIbp.ibp1Setting.lowScale = findPressureValue(_lowScale.currentValue)
        dsIbp.ibp1Setting.unit = _unit.currentIndex
        dsIbp.emit_ibp1Setting()

        _unit.previousValue = _unit.currentValue
    }


    function adjustScaleCallback(value) {
        const ibpMmhgList = QConst.getIBPScaleList(_label.currentValue,QConverter.ibpUnitTypeToString(Enumerations.IBP_UNIT_mmHg))
        const currentIBPScaleList = QConst.getIBPScaleList(_label.currentValue,_unit.currentValue)

        const AdjustLowIndex = ibpMmhgList.indexOf(value.adjustLowScale)
        const AdjustHighIndex = ibpMmhgList.indexOf(value.adjustHighScale)

        const crrentAdjustLowValue = currentIBPScaleList[AdjustLowIndex]
        const currentAdjustHighValue = currentIBPScaleList[AdjustHighIndex]

        const currentLowList = currentIBPScaleList.slice(0, AdjustLowIndex + 1)
        const currentHighList = currentIBPScaleList.slice(AdjustLowIndex + 1)

        const currentLowIndex = currentLowList.indexOf(crrentAdjustLowValue)
        const currentHighIndex = currentHighList.indexOf(currentAdjustHighValue)

        _lowScale.model = currentLowList
        _highScale.model = currentHighList

        _lowScale.currentIndex = currentLowIndex
        _highScale.currentIndex = currentHighIndex

        QDeviceProperty.ibp1SettingHighScale = _highScale.currentValue
        QDeviceProperty.ibp1SettingLowScale = _lowScale.currentValue

        dsIbp.ibp1Setting.lowScale = value.adjustLowScale
        dsIbp.ibp1Setting.highScale = value.adjustHighScale
        dsIbp.emit_ibp1Setting()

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
                    id: _label
                    font.pixelSize: 25
                    currentIndex: dsIbp.ibp1Setting.label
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
                    onActivated:
                    {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        labelChangeCallback()
                        dsIbp.ibp1Setting.label = _label.currentIndex
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/label",dsIbp.ibp1Setting.label,"IBP")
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
                    id: _highScale
                    width: 150
                    unit: _unit.currentText
                    model: QConst.getIBPScaleList(_label.currentValue,_unit.currentValue)
                    enabled: !dsIbp.ibp1Setting.alwaysAutoScale
                    font.pixelSize: 30
                    currentIndex: dsIbp.ibp1Setting.highScale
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

                        highScale = _highScale.currentValue

                        const newLowScaleList = QConst.getIBPScaleList(_label.currentValue, _unit.currentValue)
                        const lowScaleCurrentValue = Number(_lowScale.currentText)
                        _lowScale.model = newLowScaleList.slice(0, newLowScaleList.indexOf(Number(currentText)))
                        _lowScale.currentIndex = _lowScale.model.indexOf(lowScaleCurrentValue)

                        // dsIbp.ibp1Setting.highScale = findPressureValue(highScale)
                        //dsIbp.emit_ibp1Setting()
                        unitChangeCallback()

                        SettingsManager.setValue("ibp1/highScale",highScale,"IBP")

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
                    id: _filter
                    font.pixelSize: 30
                    currentIndex: dsIbp.ibp1Setting.filter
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
                    onActivated:
                    {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dsIbp.ibp1Setting.filter = _filter.currentIndex
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/filter",dsIbp.ibp1Setting.filter,"IBP")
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
                width: 210
                height: parent.height

                ComboBox {
                    id: _lowScale
                     width: 150
                    unit: _unit.currentText
                    enabled: !dsIbp.ibp1Setting.alwaysAutoScale
                    font.pixelSize: 30
                    model: QConst.getIBPScaleList(_label.currentValue,_unit.currentValue)
                    currentIndex: lowScale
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

                        lowScale = _lowScale.currentValue
                        const newHighScaleList = QConst.getIBPScaleList(_label.currentValue, _unit.currentValue)
                        const highScaleCurrentValue = Number(_highScale.currentText)
                        _highScale.model = newHighScaleList.slice(newHighScaleList.indexOf(Number(currentText)) + 1)
                        _highScale.currentIndex = _highScale.model.indexOf(highScaleCurrentValue)

                        // dsIbp.ibp1Setting.lowScale = findPressureValue(lowScale)
                        // dsIbp.emit_ibp1Setting()
                        unitChangeCallback()
                        SettingsManager.setValue("ibp1/lowScale",lowScale,"IBP")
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
                    id: _unit
                    enabled: false
                    font.pixelSize: 25
                    currentIndex: dsIbp.ibp1Setting.unit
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

                        dsIbp.ibp1Setting.unit = _unit.currentIndex
                        unitChangeCallback()
                        //                        dsIbp.ibp1Setting.unit = unit
                        //                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/unit",dsIbp.ibp1Setting.unit,"IBP")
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
                    id: _alwaysAutoScale
                    checked: dsIbp.ibp1Setting.alwaysAutoScale
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dsIbp.ibp1Setting.alwaysAutoScale = _alwaysAutoScale.checked
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/alwaysAutoScale",dsIbp.ibp1Setting.alwaysAutoScale,"IBP")
                        dsDevice.resetSignal()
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
                    currentIndex: dsIbp.ibp1Setting.sweep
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

                        dsIbp.ibp1Setting.sweep = _sweep.currentIndex
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/sweep",dsIbp.ibp1Setting.sweep,"IBP")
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
                    id: _artCathDisconnectALM
                    checked: dsIbp.ibp1Setting.artCathDisconnectALM
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dsIbp.ibp1Setting.artCathDisconnectALM = _artCathDisconnectALM.checked
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/artCathDisconnectALM",dsIbp.ibp1Setting.artCathDisconnectALM,"IBP")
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
                    id: _grid
                    checked: dsIbp.ibp1Setting.grid
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dsIbp.ibp1Setting.grid = _grid.checked
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/grid",dsIbp.ibp1Setting.grid,"IBP")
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
                    id: _ppvMeasurement
                    checked: dsIbp.ibp1Setting.ppvMeasurement
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                        dsIbp.ibp1Setting.ppvMeasurement = _ppvMeasurement.checked
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue("ibp1/ppvMeasurement",dsIbp.ibp1Setting.ppvMeasurement,"IBP")
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }
    }
}
