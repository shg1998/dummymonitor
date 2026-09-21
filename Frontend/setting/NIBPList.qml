import QDateTime 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15
import "qrc:/qml/style"

Item {
    id: root
    anchors.fill: parent
    width: 800
    height: 450

    property var nibpRecords: []
    property bool isLoading: false

    // همان مسیری که رکوردر برای "NIBP List Record" استفاده می‌کند:
    // Database/parameterlist.cpp::loadLast20Trend() از قبل آخرین 20 ریدینگ
    // واقعی NIBP (nibpTime IS NOT NULL) را مرتب و محدود کرده می‌فرستد.
    Connections {
        target: dsDB
        function onParameterListDataChanged(value) {
            isLoading = false
            Qt.callLater(function() { root.handleModelUpdate(value.model) })
        }
    }

    function handleModelUpdate(rows) {
        nibpRecords = rows || []
    }

    function requestDataUpdate() {
        isLoading = true
        dsDB.getParameterList()
    }

    ListView {
        id: listView
        anchors.fill: parent
        spacing: 5
        clip: true
        cacheBuffer: 400
        reuseItems: true

        model: root.nibpRecords.length

        header: Item {
            width: listView.width
            height: 40

            Row {
                anchors.fill: parent
                Text {
                    width: parent.width * 0.20
                    text: qsTr("Date") + mytrans.emptyString
                    color: "#ecf0f1"
                    font.pixelSize: 14
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    anchors.verticalCenter: parent.verticalCenter
                }
                Text {
                    width: parent.width * 0.17
                    text: qsTr("Time") + mytrans.emptyString
                    color: "#ecf0f1"
                    font.pixelSize: 14
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    anchors.verticalCenter: parent.verticalCenter
                }
                Text {
                    width: parent.width * 0.38
                    text: qsTr("SYS/DIA (MAP)") + mytrans.emptyString
                    color: "#ecf0f1"
                    font.pixelSize: 14
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    anchors.verticalCenter: parent.verticalCenter
                }
                Text {
                    width: parent.width * 0.25
                    text: qsTr("PR") + mytrans.emptyString
                    color: "#ecf0f1"
                    font.pixelSize: 14
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }

        delegate: Item {
            width: listView.width
            height: 45

            property var rowData: (index >= 0 && index < root.nibpRecords.length) ? root.nibpRecords[index] : null
            property var rowTimestamp: rowData && rowData.nibpTime ? new Date(rowData.nibpTime) : null
            property bool rowHasError: rowData && (rowData.nibpMsgError || 0) !== Enumerations.NIBP_ERROR_MESSAGE_N0_ERROR

            Rectangle {
                anchors.fill: parent
                color: index % 2 === 0 ? "#2c3e50" : "#25313f"
                radius: 6
                border.width: rowHasError ? 1 : 0
                border.color: "#e74c3c"

                Row {
                    anchors.fill: parent
                    anchors.margins: 2

                    Text {
                        width: parent.width * 0.20
                        text: rowTimestamp ? Qt.formatDate(rowTimestamp, "yyyy-MM-dd") : "--"
                        color: "#ecf0f1"
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    Text {
                        width: parent.width * 0.17
                        text: rowTimestamp ? Qt.formatTime(rowTimestamp, "hh:mm:ss") : "--"
                        color: "#ecf0f1"
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    Text {
                        width: parent.width * 0.38
                        text: {
                            if (!rowData)
                                return "--"
                            if (rowHasError)
                                return QConverter.nibpErrorMessageToString(rowData.nibpMsgError)
                            return rowData.nibp ? rowData.nibp : "--"
                        }
                        color: rowHasError ? "#e74c3c" : "#ecf0f1"
                        font.pixelSize: 14
                        font.bold: rowHasError
                        horizontalAlignment: Text.AlignHCenter
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    Text {
                        width: parent.width * 0.25
                        text: rowData && rowData.pr ? rowData.pr : "--"
                        color: "#ecf0f1"
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }
            }
        }
    }

    Text {
        anchors.centerIn: parent
        visible: root.nibpRecords.length === 0 && !root.isLoading
        text: qsTr("No NIBP records available") + mytrans.emptyString
        color: "#95a5a6"
        font.pixelSize: 16
    }
}
