import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/qml/style/template" as Style

ObjectModel {
    id: root

    property bool ibp1NoSensor: true
    property bool ibp2NoSensor: true

    property string ibp1CalibratedAt: SettingsManager.getValue(
        "ibp/calibratedAt", "", Enumerations.QSETTING_TYPE_STRING, "IBP")

    property string ibp2CalibratedAt: SettingsManager.getValue(
        "ibp2/calibratedAt", "", Enumerations.QSETTING_TYPE_STRING, "IBP")

    Item {
        width: ListView.view ? ListView.view.width - 20 : 840
        height: 125

        ColumnLayout {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 10
            spacing: 18

            QText {
                Layout.fillWidth: true
                font.pixelSize: 24

                text: qsTr("IBP 1 Calibration") + mytrans.emptyString
                      + "   ·   "
                      + QConverter.ibpLabelTypeToString(
                          dsIbp.ibp1Setting.label)
                      + "   ·   "
                      + QConverter.ibpPressureUnitText(
                          dsIbp.ibp1Setting.unit)
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 25

                IbpPressureComboBox {
                    id: _calibValue

                    Layout.preferredWidth: 150
                    Layout.preferredHeight: 50

                    font.pixelSize: 30
                    unit: ""
                    pressureUnit: dsIbp.ibp1Setting.unit

                    model: QConst.IBP_CALIBVALUE
                    currentIndex: calibValue
                    enabled: !calibBtnID.checked

                    property bool selectionHappened: false

                    popup.onVisibleChanged: {
                        if (popup.visible || !selectionHappened)
                            dsDevice.playeSound(3)

                        if (!popup.visible)
                            selectionHappened = false
                    }

                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3)

                        calibValue = currentIndex

                        dsIbp.ibp1Setting.calibValue =
                                Number(currentValue)

                        dsIbp.emit_ibp1Setting()

                        SettingsManager.setValue(
                            "ibp/calibValue", calibValue, "IBP")
                    }
                }

                QWaitButton {
                    id: calibBtnID

                    Layout.minimumWidth: 210
                    Layout.preferredWidth: 210
                    Layout.preferredHeight: 60

                    enabled: !root.ibp1NoSensor
                             && !dsDevice.deviceSetting.demo
                    opacity: enabled ? 1 : 0.5

                    font.pixelSize: 20
                    defaultText: qsTr("Calib") + mytrans.emptyString
                    delayText: qsTr("Calibrating") + mytrans.emptyString

                    onCheckedChanged: {
                        if (checked) {
                            calibTipID.close()
                            calibTipID.text = ""
                        }

                        dsDevice.playeSound(3)
                        dsIbp.ibp1Setting.calib = checked
                        dsIbp.emit_ibp1Setting()
                    }

                    Style.ToolTip {
                        id: calibTipID

                        delay: 0
                        timeout: 5000
                        font.pixelSize: 20

                        textColor: Colors.dark
                        color: Colors.theme.secondary
                    }
                }

                QText {
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignVCenter

                    horizontalAlignment: Text.AlignRight
                    font.pixelSize: 20
                    font.letterSpacing: 0
                    elide: Text.ElideRight

                    text: qsTr("Calibrated at:")
                          + mytrans.emptyString + " "
                          + (root.ibp1CalibratedAt !== ""
                             ? root.ibp1CalibratedAt : "--")
                }
            }
        }
    }

    Item {
        width: ListView.view ? ListView.view.width - 20 : 840
        height: 5

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 10

            height: 5
            radius: 5
            color: Qt.darker(Colors.theme.mute, 1.2)
        }
    }

    Item {
        width: ListView.view ? ListView.view.width - 20 : 840
        height: 125

        ColumnLayout {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 10
            spacing: 18

            QText {
                Layout.fillWidth: true
                font.pixelSize: 24

                text: qsTr("IBP 2 Calibration") + mytrans.emptyString
                      + "   ·   "
                      + QConverter.ibpLabelTypeToString(
                          dsIbp.ibp2Setting.label)
                      + "   ·   "
                      + QConverter.ibpPressureUnitText(
                          dsIbp.ibp2Setting.unit)
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 25

                IbpPressureComboBox {
                    id: _ibp2calibValue

                    Layout.preferredWidth: 150
                    Layout.preferredHeight: 50

                    font.pixelSize: 30
                    unit: ""
                    pressureUnit: dsIbp.ibp2Setting.unit

                    model: QConst.IBP_CALIBVALUE
                    currentIndex: ibp2calibValue
                    enabled: !ibp2calibBtnID.checked

                    property bool selectionHappened: false

                    popup.onVisibleChanged: {
                        if (popup.visible || !selectionHappened)
                            dsDevice.playeSound(3)

                        if (!popup.visible)
                            selectionHappened = false
                    }

                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3)

                        ibp2calibValue = currentIndex

                        dsIbp.ibp2Setting.calibValue =
                                Number(currentValue)

                        dsIbp.emit_ibp2Setting()

                        SettingsManager.setValue(
                            "ibp2/calibValue", ibp2calibValue, "IBP")
                    }
                }

                QWaitButton {
                    id: ibp2calibBtnID

                    Layout.minimumWidth: 210
                    Layout.preferredWidth: 210
                    Layout.preferredHeight: 60

                    enabled: !root.ibp2NoSensor
                             && !dsDevice.deviceSetting.demo
                    opacity: enabled ? 1 : 0.5

                    font.pixelSize: 20
                    defaultText: qsTr("Calib") + mytrans.emptyString
                    delayText: qsTr("Calibrating") + mytrans.emptyString

                    onCheckedChanged: {
                        if (checked) {
                            ibp2calibTipID.close()
                            ibp2calibTipID.text = ""
                        }

                        dsDevice.playeSound(3)
                        dsIbp.ibp2Setting.calib = checked
                        dsIbp.emit_ibp2Setting()
                    }

                    Style.ToolTip {
                        id: ibp2calibTipID

                        delay: 0
                        timeout: 5000
                        font.pixelSize: 20

                        textColor: Colors.dark
                        color: Colors.theme.secondary
                    }
                }

                QText {
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignVCenter

                    horizontalAlignment: Text.AlignRight
                    font.pixelSize: 20
                    font.letterSpacing: 0
                    elide: Text.ElideRight

                    text: qsTr("Calibrated at:")
                          + mytrans.emptyString + " "
                          + (root.ibp2CalibratedAt !== ""
                             ? root.ibp2CalibratedAt : "--")
                }
            }
        }
    }

    function handleCalibrationResult(channel, result) {
        var button = channel === 1 ? calibBtnID : ibp2calibBtnID
        var tip = channel === 1 ? calibTipID : ibp2calibTipID

        if (!button.checked)
            return

        if (result.msgFlag === Enumerations.IBP_FLAG_NO_SENSOR) {
            button.checked = false

            tip.color = "red"
            tip.textColor = Colors.white

            tip.show(
                qsTr("Can not calibrate: No sensor")
                + mytrans.emptyString, 5000)

            return
        }

        var message = ""
        var success = false

        switch (result.msgCalib) {
        case Enumerations.IBP_CALIB_IN_PROGRESS:
            tip.visible = false
            return

        case Enumerations.IBP_CALIB_OVER_RANGE:
            message = qsTr("Can not calibrate: Overrange")
            break

        case Enumerations.IBP_CALIB_UNSTABLE_PRESSURE:
            message = qsTr("Can not calibrate: Unstable pressure")
            break

        case Enumerations.IBP_CALIB_OK:
            var completedAt = Qt.formatDateTime(
                        new Date(), "yyyy-MM-dd HH:mm:ss")

            if (channel === 1) {
                calibcoeff = result.adjustCalibCoeff
                dsIbp.ibp1Setting.calibCoeff = calibcoeff

                root.ibp1CalibratedAt = completedAt

                SettingsManager.setValue(
                    "ibp/calibratedAt", completedAt, "IBP")
            } else {
                ibp2calibcoeff = result.adjustCalibCoeff
                dsIbp.ibp2Setting.calibCoeff = ibp2calibcoeff

                root.ibp2CalibratedAt = completedAt

                SettingsManager.setValue(
                    "ibp2/calibratedAt", completedAt, "IBP")
            }

            success = true
            message = qsTr("Calibration Completed")
            break

        default:
            return
        }

        button.checked = false

        tip.color = success ? "springgreen" : "red"
        tip.textColor = success ? Colors.dark : Colors.white
        tip.show(message + mytrans.emptyString, 5000)
    }


    function ibpDataCallback(result) {
        root.ibp1NoSensor =
                result.msgFlag === Enumerations.IBP_FLAG_NO_SENSOR

        root.handleCalibrationResult(1, result)
    }

    function ibp2DataCallback(result) {
        root.ibp2NoSensor =
                result.msgFlag === Enumerations.IBP_FLAG_NO_SENSOR

        root.handleCalibrationResult(2, result)
    }

    Component.onCompleted: {
        dsIbp.ibp1ResultChanged.connect(ibpDataCallback)
        dsIbp.ibp2ResultChanged.connect(ibp2DataCallback)

        dsIbp.updateParam()
    }
}
