import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"

// Maintenance > Export (only visible after the service login of the Maintenance menu).
// Writes the raw ECG of the stored ECG alarms to a CSV file on the USB flash (done by the Database service).
ObjectModel {
    id: root

    property bool busy: false
    property string statusText: ""
    property color statusColor: Colors.white

    function startExport() {
        if (busy)
            return
        dsDevice.playeSound(3)
        statusText = qsTr("Exporting ... please wait and do not remove the USB flash") + mytrans.emptyString
        statusColor = Colors.white
        busy = true

        dsDB.dbCom.target = Enumerations.DBCOMTARGET_RawEcgExport_OPEN
        dsDB.dbCom.timestamp = new Date().getTime()     // two requests in a row must not look equal
        dsDB.emit_dbCom()
        answerTimeout.restart()
    }

    function showResult(state, rows, fileName) {
        busy = false
        answerTimeout.stop()

        if (state === "ok") {
            statusText = qsTr("%1 alarm record(s) exported to the USB flash:").arg(rows) + "\n" + fileName + "\n"
                    + qsTr("You can remove the USB flash now.")
            statusColor = "#2ecc71"
        } else if (state === "no_usb") {
            statusText = qsTr("USB flash not found. Insert it and try again.")
            statusColor = "#e74c3c"
        } else if (state === "no_data") {
            statusText = qsTr("There is no ECG alarm record to export.")
            statusColor = "#f1c40f"
        } else if (state === "busy") {
            statusText = qsTr("An export is already running.")
            statusColor = "#f1c40f"
        } else {
            statusText = qsTr("Export failed.")
            statusColor = "#e74c3c"
        }
    }

    RowLayout {
        // ROW 1 : description
        width: parent.width
        height: 80
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 640
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width
                wrapMode: Text.WordWrap
                text: qsTr("Raw ECG of the ECG alarms (2 min before, 10 sec after) to a CSV file on the USB flash")
                      + mytrans.emptyString
            }

            // answer of the Database service
            Connections {
                target: dsDB
                function onRawEcgExportChanged(value) {
                    if (!root.busy)
                        return
                    var m = value.model
                    root.showResult(value.requestType, m && m.length > 0 ? m[0] : 0, m && m.length > 1 ? m[1] : "")
                }
            }

            // the Database service never answered (e.g. it is restarting)
            Timer {
                id: answerTimeout
                interval: 5 * 60 * 1000
                repeat: false
                onTriggered: root.showResult("error", 0, "")
            }
        }
    }

    RowLayout {
        // ROW 2 : button
        width: parent.width
        height: 50
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height

            QOutLIneBtn {
                anchors.verticalCenter: parent.verticalCenter
                width: 200
                height: 44
                enabled: !root.busy
                opacity: enabled ? 1.0 : 0.5
                text: qsTr("Export to USB") + mytrans.emptyString
                onClicked: root.startExport()
            }
        }

        Item {
            width: 60
            height: parent.height

            BusyIndicator {
                anchors.centerIn: parent
                width: 40
                height: 40
                running: root.busy
                visible: root.busy
            }
        }
    }

    RowLayout {
        // ROW 3 : result
        width: parent.width
        height: 110
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 640
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width
                wrapMode: Text.WordWrap
                text: root.statusText
                color: root.statusColor
            }
        }
    }
}
