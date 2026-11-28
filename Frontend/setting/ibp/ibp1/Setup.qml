import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "../../../qml/models" as HrPrComponents

Item {

    signal cancelAdjustScale()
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


    Component.onCompleted: Qt.callLater(unitChangeCallback)

    function unitChangeCallback() {
        const high = Number(dsIbp.ibp1Setting.highScale)
        const low = Number(dsIbp.ibp1Setting.lowScale)

        if (!isFinite(high) || !isFinite(low) || high <= low)
            return

        const labelName = QConverter.ibpLabelTypeToString(
                              dsIbp.ibp1Setting.label)

        const values = QConst.getIBPScaleList(labelName, "mmHg")
        const highs = values.filter(v => v > low)
        const lows = values.filter(v => v < high)

        if (highs.indexOf(high) < 0)
            highs.push(high)

        if (lows.indexOf(low) < 0)
            lows.push(low)

        highs.sort((a, b) => a - b)
        lows.sort((a, b) => a - b)

        _highScale.model = highs
        _lowScale.model = lows

        _highScale.currentIndex = highs.indexOf(high)
        _lowScale.currentIndex = lows.indexOf(low)
    }

    function initializeScale() {
        if (dsIbp.ibp1Setting.highScale <= dsIbp.ibp1Setting.lowScale)
            labelChangeCallback()
        else
            unitChangeCallback()
    }

    function setScale(high, low) {
        high = Number(high)
        low = Number(low)

        if (!isFinite(high) || !isFinite(low) || high <= low)
            return

        dsIbp.ibp1Setting.highScale = high
        dsIbp.ibp1Setting.lowScale = low

        SettingsManager.setValue("ibp1/highScale", high, "IBP")
        SettingsManager.setValue("ibp1/lowScale", low, "IBP")

        dsIbp.emit_ibp1Setting()
        unitChangeCallback()
    }

    function labelChangeCallback() {
        dsIbp.ibp1Setting.label = _label.currentIndex

        const labelName = QConverter.ibpLabelTypeToString(
                              dsIbp.ibp1Setting.label)

        const range = QConst.getIBPScaleRange(labelName, "mmHg")
        setScale(range.HIGH, range.LOW)
    }

    function adjustScaleCallback(value) {
        setScale(value.adjustHighScale, value.adjustLowScale)
    }

    Connections {
        target: dsIbp

        function onIbp1SettingChanged() {
            unitChangeCallback()
        }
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
                    text: qsTr("Scale")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _alwaysAutoScale

                    width: 150
                    font.pixelSize: 25

                    model: ["Auto", "Manual"]
                    currentIndex: dsIbp.ibp1Setting.alwaysAutoScale ? 0 : 1

                    property bool selectionHappened: false

                    popup.onVisibleChanged: {
                        if (popup.visible) {
                            dsDevice.playeSound(3)
                        } else {
                            if (!selectionHappened)
                                dsDevice.playeSound(3)

                            selectionHappened = false
                        }
                    }

                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3)

                        cancelAdjustScale()

                        dsIbp.ibp1Setting.alwaysAutoScale = (currentIndex === 0)
                        dsIbp.emit_ibp1Setting()

                        SettingsManager.setValue(
                                    "ibp1/alwaysAutoScale",
                                    dsIbp.ibp1Setting.alwaysAutoScale,
                                    "IBP")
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
                    text: qsTr("High Scale")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                IbpPressureComboBox {
                    id: _highScale
                    width: 150
                    enabled: !dsIbp.ibp1Setting.alwaysAutoScale
                    opacity: enabled ? 1 : 0.5
                    pressureUnit: dsIbp.ibp1Setting.unit
                    model: []
                    currentIndex: -1
                    font.pixelSize: 30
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
                        dsDevice.playeSound(3)

                        setScale(Number(currentValue), dsIbp.ibp1Setting.lowScale)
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
                    font.pixelSize: 25
                    currentIndex: dsIbp.ibp1Setting.unit
                    enabled: true
                    model: ["mmHg", "kPa", "cmH2O"]
                    // previousValue:currentValue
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
                        dsDevice.playeSound(3)

                        dsIbp.ibp1Setting.unit = currentIndex
                        dsIbp.emit_ibp1Setting()

                        unitChangeCallback()

                        SettingsManager.setValue(
                            "ibp1/unit", dsIbp.ibp1Setting.unit, "IBP")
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

                IbpPressureComboBox {
                    id: _lowScale
                    width: 150
                    enabled: !dsIbp.ibp1Setting.alwaysAutoScale
                    opacity: enabled ? 1 : 0.5
                    pressureUnit: dsIbp.ibp1Setting.unit
                    model: []
                    currentIndex: -1
                    font.pixelSize: 30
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
                        dsDevice.playeSound(3)

                        setScale(dsIbp.ibp1Setting.highScale, Number(currentValue))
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
                    text: qsTr("Grid") + mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height

                Switch {
                    id: _grid
                    checked: dsIbp.ibp1Setting.grid
                    anchors.verticalCenter: parent.verticalCenter

                    onClicked: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dsIbp.ibp1Setting.grid = _grid.checked
                        dsIbp.emit_ibp1Setting()
                        SettingsManager.setValue(
                                    "ibp1/grid",
                                    dsIbp.ibp1Setting.grid,
                                    "IBP")
                    }
                }
            }

            Item {
                width: 210
                height: parent.height
            }

            Item {
                width: 210
                height: parent.height
            }
        }

    }
}
