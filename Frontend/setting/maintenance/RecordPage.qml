import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"

// Maintenance > Export > Recording (only visible after the service login of the Maintenance menu).
// Start / Stop: the Database service records the raw ECG (lead II) into a text file (samples separated by ','),
// from now up to 30 minutes. The files can be copied to the USB flash and deleted from this device.
ObjectModel {
    id: root

    readonly property int maxSeconds: 30 * 60

    property bool recording: false
    property bool busy: false           // copy to USB is running
    property int  elapsed: 0
    property real samples: 0
    property int  fileCount: 0
    property real totalBytes: 0
    property bool deleteAfterCopy: false
    property string statusText: ""
    property color statusColor: Colors.white

    function send(cmd, silent) {
        if (!silent)
            dsDevice.playeSound(3)
        dsDB.dbCom.target = Enumerations.DBCOMTARGET_RawEcgRecord_OPEN
        dsDB.dbCom.requestType = cmd
        dsDB.dbCom.timestamp = new Date().getTime()     // two requests in a row must not look equal
        dsDB.emit_dbCom()
        dsDB.dbCom.requestType = ""                     // the other pages share this object
    }

    function startRecording() {
        statusText = ""
        send("start")
    }

    function stopRecording() {
        send("stop")
    }

    function copyToUsb() {
        busy = true
        statusText = qsTr("Copying to the USB flash ... please wait and do not remove it") + mytrans.emptyString
        statusColor = Colors.white
        send(deleteAfterCopy ? "move" : "copy")
        answerTimeout.restart()
    }

    function pad2(n) { return (n < 10 ? "0" : "") + n }
    function timeText(s) { return pad2(Math.floor(s / 60)) + ":" + pad2(s % 60) }
    function sizeText(b) {
        return b >= 1048576 ? (b / 1048576).toFixed(1) + " MB" : Math.round(b / 1024) + " KB"
    }

    function setStatus(text, color) {
        statusText = text
        statusColor = color
    }

    function apply(value) {
        var m = value.model || []
        recording  = (m[0] === true)
        elapsed    = m.length > 1 ? m[1] : 0
        samples    = m.length > 2 ? m[2] : 0
        fileCount  = m.length > 3 ? m[3] : 0
        totalBytes = m.length > 4 ? m[4] : 0
        var extra  = m.length > 5 ? m[5] : ""

        var st = value.requestType
        if (st !== "status" && st !== "started") {
            busy = false
            answerTimeout.stop()
        }

        var green = "#2ecc71", yellow = "#f1c40f", red = "#e74c3c"
        if (st === "status") {
            if (recording)
                setStatus(qsTr("Recording ...") + mytrans.emptyString, Colors.white)
        } else if (st === "started") {
            setStatus(qsTr("Recording started. It stops by itself after 30 minutes, or press Stop.") + mytrans.emptyString, green)
        } else if (st === "stopped") {
            setStatus(qsTr("Recording stopped and saved:") + " " + extra + mytrans.emptyString, green)
        } else if (st === "limit") {
            setStatus(qsTr("The 30 minutes limit is reached. Saved:") + " " + extra + mytrans.emptyString, green)
        } else if (st === "no_signal") {
            setStatus(qsTr("No raw ECG signal was received. Nothing was saved.") + mytrans.emptyString, yellow)
        } else if (st === "no_space") {
            setStatus(qsTr("Not enough free space on this device.") + mytrans.emptyString, red)
        } else if (st === "error") {
            setStatus(qsTr("Recording failed.") + mytrans.emptyString, red)
        } else if (st === "busy") {
            setStatus(qsTr("Another job is running, try again in a moment.") + mytrans.emptyString, yellow)
        } else if (st === "recording") {
            setStatus(qsTr("Stop the recording first.") + mytrans.emptyString, yellow)
        } else if (st === "no_files") {
            setStatus(qsTr("There is no saved recording.") + mytrans.emptyString, yellow)
        } else if (st === "no_usb") {
            setStatus(qsTr("USB flash not found. Insert it and try again.") + mytrans.emptyString, red)
        } else if (st === "copy_ok") {
            setStatus(qsTr("%1 file(s) copied to the USB flash (folder ecg_raw_records).").arg(extra) + "\n"
                      + qsTr("You can remove the USB flash now.") + mytrans.emptyString, green)
        } else if (st === "move_ok") {
            setStatus(qsTr("%1 file(s) copied to the USB flash (folder ecg_raw_records) and deleted from this device.").arg(extra) + "\n"
                      + qsTr("You can remove the USB flash now.") + mytrans.emptyString, green)
        } else if (st === "copy_fail") {
            setStatus(qsTr("Copy failed for some files (%1 copied). Files that were not copied are kept on this device.").arg(extra)
                      + mytrans.emptyString, red)
        } else if (st === "deleted") {
            setStatus(qsTr("%1 file(s) deleted.").arg(extra) + mytrans.emptyString, green)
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
                text: qsTr("Record the raw ECG (lead II) from now on, up to 30 minutes, into a text file (samples separated by comma)")
                      + mytrans.emptyString
            }

            // status / answers of the Database service
            Connections {
                target: dsDB
                function onRawEcgRecordChanged(value) {
                    root.apply(value)
                }
            }

            // ask for the current state whenever this page is shown (a recording goes on while the menu is closed)
            onVisibleChanged: {
                if (visible)
                    root.send("status", true)
            }

            // the Database service never answered the copy (e.g. it is restarting)
            Timer {
                id: answerTimeout
                interval: 5 * 60 * 1000
                repeat: false
                onTriggered: {
                    root.busy = false
                    root.setStatus(qsTr("No answer from the Database service."), "#e74c3c")
                }
            }
        }
    }

    RowLayout {
        // ROW 2 : Start / Stop and the progress
        width: parent.width
        height: 50
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 160
            height: parent.height

            QOutLIneBtn {
                anchors.verticalCenter: parent.verticalCenter
                width: 150
                height: 44
                enabled: !root.recording && !root.busy
                opacity: enabled ? 1.0 : 0.5
                text: qsTr("Start") + mytrans.emptyString
                onClicked: root.startRecording()
            }
        }

        Item {
            width: 160
            height: parent.height

            QOutLIneBtn {
                anchors.verticalCenter: parent.verticalCenter
                width: 150
                height: 44
                enabled: root.recording
                opacity: enabled ? 1.0 : 0.5
                pressedColor: "#e74c3c"
                text: qsTr("Stop") + mytrans.emptyString
                onClicked: root.stopRecording()
            }
        }

        Item {
            width: 320
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width
                elide: Text.ElideRight
                font.pixelSize: 20
                text: root.recording
                      ? ("● " + root.timeText(root.elapsed) + " / " + root.timeText(root.maxSeconds)
                         + "   (" + Math.round(root.samples) + ")")
                      : ""
                color: "#e74c3c"
            }
        }
    }

    RowLayout {
        // ROW 3 : what is stored on this device
        width: parent.width
        height: 50
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 640
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width
                elide: Text.ElideRight
                text: qsTr("Saved recordings on this device:") + " " + root.fileCount
                      + (root.fileCount > 0 ? "  (" + root.sizeText(root.totalBytes) + ")" : "")
                      + mytrans.emptyString
            }
        }
    }

    RowLayout {
        // ROW 4 : copy to the USB flash
        width: parent.width
        height: 50
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 230
            height: parent.height

            QOutLIneBtn {
                anchors.verticalCenter: parent.verticalCenter
                width: 220
                height: 44
                enabled: !root.recording && !root.busy && root.fileCount > 0
                opacity: enabled ? 1.0 : 0.5
                text: qsTr("Copy to USB") + mytrans.emptyString
                onClicked: root.copyToUsb()
            }
        }

        Item {
            width: 410
            height: parent.height

            RowLayout {
                anchors.verticalCenter: parent.verticalCenter
                spacing: 10

                Switch {
                    checked: root.deleteAfterCopy
                    enabled: !root.busy
                    onClicked: {
                        dsDevice.playeSound(3)
                        root.deleteAfterCopy = checked
                    }
                }
                QText {
                    text: qsTr("Delete from this device after the copy") + mytrans.emptyString
                    font.pixelSize: 18
                }
            }
        }
    }

    RowLayout {
        // ROW 5 : delete
        width: parent.width
        height: 50
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 230
            height: parent.height

            // the same dialog as Discharge / Standby of the dock
            property Component confirmDialog: QConfirmDialog {
                title: qsTr("Confirm Delete") + mytrans.emptyString
                text: qsTr("Delete all the saved recordings from this device? This can not be undone.") + mytrans.emptyString
                acceptText: qsTr("Delete") + mytrans.emptyString
                onAccepted: root.send("delete")
            }

            QOutLIneBtn {
                anchors.verticalCenter: parent.verticalCenter
                width: 220
                height: 44
                enabled: !root.recording && !root.busy && root.fileCount > 0
                opacity: enabled ? 1.0 : 0.5
                pressedColor: "#e74c3c"
                text: qsTr("Delete recordings") + mytrans.emptyString
                onClicked: {
                    dsDevice.playeSound(3)
                    var dialog = parent.confirmDialog.createObject(Overlay.overlay)
                    dialog.open()
                    dialog.closed.connect(function() { dialog.destroy() })
                }
            }
        }
    }

    RowLayout {
        // ROW 6 : result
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
