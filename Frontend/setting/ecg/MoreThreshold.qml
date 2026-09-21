import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/style"
import "qrc:/qml/models"

Item {

    Rectangle {
        id: root
        width: parent.width * 0.985
        height: parent.height * 0.985
        radius: 20
        color: Colors.theme.mute
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 3
        anchors.rightMargin: 3
        function dynamicFontSize(dpi, width, height, mode = "max") {
            var font_size = 10
            if (mode === "max") {
                font_size = Math.round(Math.max(width, height) * dpi)
            } else {
                font_size = Math.round(Math.min(width, height) * dpi)
            }
            return font_size > 24 ? 24 : font_size < 10 ? 10 : font_size
        }
        function calculateWidth(value) {
            var space = x_axis.width
            var step = Math.round(row_values.width / 12)
            var per = (value - 3)
            if (value <= 10) {
                return (step * per - (step * (per * 0.1)))
            }
            return (step * per) - Math.round(step * 0.45)
        }

        function calculateheight(value) {
            var space = y_axis.height
            var step = col_values.height / 187
            return (step * value)
        }

        Column {
            width: x_axis.width
            height: y_axis.height
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.leftMargin: 30
            anchors.bottomMargin: 20

            Row {
                id: top_row
                height: _vTachRate.value != 200 ? (parent.height - buttom_row.height) : 0
                width: parent.width
                Rectangle {
                    id: nonsus_vTach
                    height: parent.height
                    width: _vTachPvcs.value < 15 ? root.calculateWidth(
                                                       _vTachPvcs.value) : parent.width
                    color: "darkorange"
                    border.color: Colors.theme.mute
                    border.width: 2
                    QText {
                        text: _vTachPvcs.value === 4
                              && _vTachRate.value >= 180 ? qsTr("Nonsus...") : qsTr("Nonsus V-Tach")
                        anchors.centerIn: parent
                        color: Colors.theme.mute
                        visible: parent.width > 0 ? true : false
                        font.pixelSize: root.dynamicFontSize(
                                            rotation === 90 ? 0.11 : 0.15,
                                            parent.width, parent.height,
                                            rotation != 90 ? "min" : "max")
                        rotation: _vTachPvcs.value <= 5
                                  && _vTachRate.value <= 180 ? 90 : 0
                    }
                }
                Rectangle {
                    height: nonsus_vTach.height
                    width: parent.width - nonsus_vTach.width
                    color: "red"
                    border.color: Colors.theme.mute
                    border.width: 2
                    QText {
                        text: qsTr("V-Tach")
                        anchors.centerIn: parent
                        color: Colors.theme.mute
                        visible: parent.width > 0 ? true : false

                        font.pixelSize: root.dynamicFontSize(
                                            0.3, parent.width, parent.height,
                                            rotation === 90 ? "max" : "min")
                        rotation: _vTachPvcs.value >= 14
                                  && _vTachRate.value < 185 ? 90 : 0
                    }
                }
            }

            Row {
                id: buttom_row
                height: _vTachRate.value
                        > 100 ? _vTachRate.value
                                === 200 ? root.calculateheight(
                                              _vTachRate.value) + 10 : root.calculateheight(
                                              _vTachRate.value) : parent.height / 2
                width: parent.width
                Rectangle {
                    id: run_pvcs
                    height: parent.height
                    width: _vBradyPvcs.value < 15 ? root.calculateWidth(
                                                        _vBradyPvcs.value) : parent.width
                    color: "yellowgreen"
                    border.color: Colors.theme.mute
                    border.width: 2

                    QText {
                        text: qsTr("Run PVCs")+ mytrans.emptyString
                        anchors.centerIn: parent
                        color: Colors.theme.mute
                        visible: parent.width > 0 ? true : false
                        font.pixelSize: _vBradyPvcs.value > 5 ? root.dynamicFontSize(
                                                                    0.25,
                                                                    parent.width,
                                                                    parent.height,
                                                                    "min") : 20
                        rotation: _vBradyPvcs.value <= 5 ? 90 : 0
                    }
                }
                Column {
                    height: parent.height
                    width: parent.width - run_pvcs.width
                    Rectangle {
                        width: parent.width
                        height: parent.height - vent_brady.height
                        color: "purple"
                        border.color: Colors.theme.mute
                        border.width: 2
                        QText {
                            text: qsTr("Vent Rhythm")+ mytrans.emptyString
                            anchors.centerIn: parent
                            color: Colors.theme.mute
                            visible: parent.width > 0 ? true : false
                            font.pixelSize: root.dynamicFontSize(0.08,
                                                                 parent.width,
                                                                 parent.height)
                            rotation: _vBradyPvcs.value >= 14
                                      || (_vBradyPvcs.value >= 12
                                          && _vTachRate.value >= 150) ? 90 : 0
                        }
                    }
                    Rectangle {
                        id: vent_brady
                        width: parent.width
                        height: root.calculateheight(_vBradyRate.value)
                        color: "darkorange"
                        border.color: Colors.theme.mute
                        border.width: 2
                        QText {
                            text: qsTr("Vent Brady")+ mytrans.emptyString
                            anchors.centerIn: parent
                            color: Colors.theme.mute
                            visible: parent.width > 0 ? true : false
                            font.pixelSize: root.dynamicFontSize(0.1,
                                                                 parent.width,
                                                                 parent.height)

                            rotation: _vBradyPvcs.value >= 14
                                      && (_vBradyRate.value >= 30) ? 90 : 0
                        }
                    }
                }
            }
        }

        Rectangle {
            id: x_axis
            width: row_values.implicitWidth
            height: 3
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            anchors.leftMargin: 30
            anchors.left: parent.left
            radius: 20
            color: Qt.lighter(Colors.theme.action, 2.5)
            QText {
                id: pvcs_label
                anchors.verticalCenter: parent.verticalCenter
                anchors.right: parent.right
                anchors.rightMargin: -50
                text: qsTr("PVCs")+ mytrans.emptyString + "\n(" + qsTr("beats")+ mytrans.emptyString + ")"
                font.pixelSize: 16
            }
            Row {
                id: row_values
                anchors.top: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.topMargin: 2
                spacing: 22
                Repeater {
                    model: ["3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15"]
                    QText {
                        text: modelData
                        color: _vBradyPvcs.value === parseInt(
                                   modelData) ? Colors.theme.primary : "white"
                        font.pixelSize: _vBradyPvcs.value === parseInt(
                                            modelData) ? 16 : 15
                        font.bold: true
                    }
                }
            }
        }
        Rectangle {
            id: y_axis
            width: 3
            radius: 20
            height: parent.height * 0.92
            anchors.left: parent.left
            anchors.leftMargin: 30
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            color: Qt.lighter(Colors.theme.action, 2.5)

            QText {
                id: vent_label
                anchors.left: parent.right
                anchors.top: parent.top
                anchors.topMargin: -20
                text: "Vent Rate (bpm)"
                font.bold: true
                font.pixelSize: 16
            }
            Column {
                id: col_values
                anchors.top: parent.top
                anchors.right: parent.left
                anchors.rightMargin: 3
                anchors.topMargin: 0
                spacing: 22
                Repeater {
                    model: ["200", "180", "160", "140", "120", "100", "80", "60", "40", "20"]
                    QText {
                        text: modelData
                        color: "white"
                        font.pixelSize: 15
                        elide: Text.ElideRight
                        font.bold: true
                    }
                }
            }
        }

        CountBox {
            id: _vTachRate
            implicitWidth: 165
            from: 100
            to: 200
            value: vTachRate
            stepSize: 5
            vertical: true
            anchors.right: parent.right
            anchors.rightMargin: -45
            anchors.top: parent.top
            anchors.topMargin: 65
            onEditingFinished:{
                vTachRate = _vTachRate.value
                dsAlarm.alarmEcgSetting.vTachRate = vTachRate
                dsAlarm.emit_alarmEcgSetting()
                SettingsManager.setValue("ecg/arrhythmia/arrhythmia/vTachRate",vTachRate,"Ecg")
            }
        }
        QText {
            anchors.right: _vTachRate.right
            anchors.rightMargin: 90
            anchors.verticalCenter: _vTachRate.verticalCenter
            text: qsTr("V-Tach Rate")+ mytrans.emptyString
            rotation: 90
            font.pixelSize: 18
        }
        CountBox {
            id: _vBradyRate
            implicitWidth: 165
            from: 15
            to: 60
            value: vBradyRate
            vertical: true
            anchors.right: parent.right
            anchors.rightMargin: -45
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 65
            increase.onPressed: value <= 40 ? stepSize = 1 : stepSize = 5
            decrease.onPressed: value > 40 ? stepSize = 5 : stepSize = 1
            onEditingFinished:{
                vBradyRate = _vBradyRate.value
                dsAlarm.alarmEcgSetting.vBradyRate = vBradyRate
                dsAlarm.emit_alarmEcgSetting()
                SettingsManager.setValue("ecg/arrhythmia/arrhythmia/vBradyRate",vBradyRate,"Ecg")
            }
        }
        QText {
            anchors.right: _vBradyRate.right
            anchors.rightMargin: 90
            anchors.verticalCenter: _vBradyRate.verticalCenter
            text: qsTr("V-Brady Rate")+ mytrans.emptyString
            rotation: 90
            font.pixelSize: 18
        }
        CountBox {
            id: _vTachPvcs
            implicitHeight: 55
            implicitWidth: 180
            anchors.right: parent.right
            anchors.rightMargin: 145
            anchors.top: parent.top
            anchors.topMargin: 25
            from: 3
            to: 15
            value: vTachPvcs
            onEditingFinished:{
                vTachPvcs=_vTachPvcs.value
                dsAlarm.alarmEcgSetting.vTachPvcs = vTachPvcs
                dsAlarm.emit_alarmEcgSetting()
                SettingsManager.setValue("ecg/arrhythmia/arrhythmia/vTachPvcs",vTachPvcs,"Ecg")
            }
        }
        QText {
            anchors.horizontalCenter: _vTachPvcs.horizontalCenter
            anchors.top: _vTachPvcs.bottom
            anchors.topMargin: 5
            text: qsTr("V-Tach PVCs")+ mytrans.emptyString
            font.pixelSize: 18
        }
        CountBox {
            id: _vBradyPvcs
            implicitHeight: 55
            implicitWidth: 180
            anchors.right: parent.right
            anchors.rightMargin: 145
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 25
            from: 3
            to: 15
            value: vBradyPvcs
            onEditingFinished:{
                vBradyPvcs = _vBradyPvcs.value
                dsAlarm.alarmEcgSetting.vBradyPvcs = vBradyPvcs
                dsAlarm.emit_alarmEcgSetting()
                SettingsManager.setValue("ecg/arrhythmia/arrhythmia/vBradyPvcs",vBradyPvcs,"Ecg")
            }
        }
        QText {
            anchors.horizontalCenter: _vBradyPvcs.horizontalCenter
            anchors.top: _vBradyPvcs.top
            anchors.topMargin: -30
            text: qsTr("V-Brady PVCs")+ mytrans.emptyString
            font.pixelSize: 18
        }
    }

}
