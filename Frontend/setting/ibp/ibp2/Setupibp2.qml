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
    id: rootSetupibp2
    signal cancelAdjustScale()

    Component.onCompleted: Qt.callLater(unitChangeCallback)

    function unitChangeCallback() {
        const high = Number(dsIbp.ibp2Setting.highScale)
        const low = Number(dsIbp.ibp2Setting.lowScale)

        if (!isFinite(high) || !isFinite(low) || high <= low)
            return

        const labelName = QConverter.ibpLabelTypeToString(
                            dsIbp.ibp2Setting.label)

        const values = QConst.getIBPScaleList(labelName, "mmHg")
        const highs = values.filter(v => v > low)
        const lows = values.filter(v => v < high)

        if (highs.indexOf(high) < 0)
            highs.push(high)

        if (lows.indexOf(low) < 0)
            lows.push(low)

        highs.sort((a, b) => a - b)
        lows.sort((a, b) => a - b)

        _highScaleibp2.model = highs
        _lowScaleibp2.model = lows

        _highScaleibp2.currentIndex = highs.indexOf(high)
        _lowScaleibp2.currentIndex = lows.indexOf(low)
    }

    function initializeScale() {
        if (dsIbp.ibp2Setting.highScale <= dsIbp.ibp2Setting.lowScale)
            labelChangeCallback()
        else
            unitChangeCallback()
    }

    function setScale(high, low) {
        high = Number(high)
        low = Number(low)

        if (!isFinite(high) || !isFinite(low) || high <= low)
            return

        dsIbp.ibp2Setting.highScale = high
        dsIbp.ibp2Setting.lowScale = low

        SettingsManager.setValue("ibp2/highScale", high, "IBP")
        SettingsManager.setValue("ibp2/lowScale", low, "IBP")

        dsIbp.emit_ibp2Setting()
        unitChangeCallback()
    }

    function labelChangeCallback() {
        dsIbp.ibp2Setting.label = _labelibp2.currentIndex

        const labelName = QConverter.ibpLabelTypeToString(
                            dsIbp.ibp2Setting.label)

        const range = QConst.getIBPScaleRange(labelName, "mmHg")
        setScale(range.HIGH, range.LOW)
    }

    function adjustScaleCallback(value) {
        setScale(value.adjustHighScale, value.adjustLowScale)
    }

    Connections {
        target: dsIbp

        function onIbp2SettingChanged() {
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
                    text: qsTr("Scale")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _alwaysAutoScaleibp2

                    width: 150
                    font.pixelSize: 25

                    model: ["Auto", "Manual"]
                    currentIndex: dsIbp.ibp2Setting.alwaysAutoScale ? 0 : 1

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

                        dsIbp.ibp2Setting.alwaysAutoScale = (currentIndex === 0)
                        dsIbp.emit_ibp2Setting()

                        SettingsManager.setValue(
                                    "ibp2/alwaysAutoScale",
                                    dsIbp.ibp2Setting.alwaysAutoScale,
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
                    text: qsTr("High Scale")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                IbpPressureComboBox {
                    id: _highScaleibp2
                    width: 150
                    enabled: !dsIbp.ibp2Setting.alwaysAutoScale
                    opacity: enabled ? 1 : 0.5
                    pressureUnit: dsIbp.ibp2Setting.unit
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

                        setScale(Number(currentValue), dsIbp.ibp2Setting.lowScale)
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
                    enabled: true
                    model: ["mmHg", "kPa", "cmH2O"]
                    font.pixelSize: 25
                    currentIndex: dsIbp.ibp2Setting.unit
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

                        dsIbp.ibp2Setting.unit = currentIndex
                        dsIbp.emit_ibp2Setting()

                        unitChangeCallback()

                        SettingsManager.setValue(
                                    "ibp2/unit", dsIbp.ibp2Setting.unit, "IBP")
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

                IbpPressureComboBox  {
                    id: _lowScaleibp2
                    width: 150
                    enabled: !dsIbp.ibp2Setting.alwaysAutoScale
                    opacity: enabled ? 1 : 0.5
                    pressureUnit: dsIbp.ibp2Setting.unit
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

                        setScale(dsIbp.ibp2Setting.highScale, Number(currentValue))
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
            }

            Item {
                width: 210
                height: parent.height
            }

        }
    }
}
