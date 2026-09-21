// InfoStep.qml
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtGraphicalEffects 1.15
import SystemInfo 1.0

Item {
    id: root
    anchors.fill: parent

    property int ramTotalMB: 0
    readonly property int min_ram: 1300

    SystemInfo {
        id: sysInfo

        onInfoChanged: {
            loading = false
            infoLoaded = true

            var raw = sysInfo.ramTotal.toString()
            var num = parseInt(raw)
            ramTotalMB = isNaN(num) ? 0 : num

            cpuGauge.requestPaint()
            ramGauge.requestPaint()
            storageGauge.requestPaint()
        }
    }

    property bool loading: true
    property bool infoLoaded: false

    Component.onCompleted: refreshData()

    function refreshData() {
        loading = true
        infoLoaded = false
        sysInfo.refresh()
    }

    function percentColor(value) {
        if (value >= 80)
            return "#ff5f57"
        if (value >= 60)
            return "#ffb347"

        return currentPalette.headerGradientStart
    }

    Rectangle {
        anchors.fill: parent
        color: "transparent"
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 14
        spacing: 16

        // HEADER
        Rectangle {
            Layout.fillWidth: true
            height: 105
            radius: 22
            color: currentPalette.cardBackground

            border.width: 1
            border.color: currentPalette.inputBorder

            layer.enabled: true
            layer.effect: DropShadow {
                horizontalOffset: 0
                verticalOffset: 6
                radius: 20
                samples: 32
                color: currentPalette.shadowLight
                transparentBorder: true
            }

            Rectangle {
                anchors.fill: parent
                radius: parent.radius
                opacity: darkMode ? 0.12 : 0.06

                gradient: Gradient {
                    GradientStop {
                        position: 0
                        color: currentPalette.headerGradientStart
                    }

                    GradientStop {
                        position: 1
                        color: currentPalette.headerGradientEnd
                    }
                }
            }

            RowLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 16

                Rectangle {
                    width: 58
                    height: 58
                    radius: 18

                    gradient: Gradient {
                        GradientStop {
                            position: 0
                            color: currentPalette.headerGradientStart
                        }

                        GradientStop {
                            position: 1
                            color: currentPalette.headerGradientEnd
                        }
                    }

                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0
                        verticalOffset: 3
                        radius: 10
                        samples: 20
                        color: currentPalette.shadowDark
                    }

                    Text {
                        anchors.centerIn: parent
                        text: "🖥"
                        font.pixelSize: 28
                        color: "white"
                    }
                }

                ColumnLayout {
                    spacing: 4

                    Text {
                        text: sysInfo.osName
                        font.pixelSize: 24
                        font.bold: true
                        color: currentPalette.textPrimary
                    }

                    Text {
                        text: "Kernel " + sysInfo.kernelVersion
                        font.pixelSize: 13
                        color: currentPalette.textSecondary
                    }

                    Text {
                        text: appVersion
                        font.pixelSize: 13
                        color: currentPalette.textSecondary
                        opacity: 0.8
                    }
                }

                Item {
                    Layout.fillWidth: true
                }

                Rectangle {
                    id: refreshButton

                    width: 120
                    height: 42
                    radius: 14

                    gradient: Gradient {
                        GradientStop {
                            position: 0
                            color: currentPalette.headerGradientStart
                        }

                        GradientStop {
                            position: 1
                            color: currentPalette.headerGradientEnd
                        }
                    }

                    opacity: refreshArea.pressed ? 0.8 :
                                                   refreshArea.containsMouse ? 0.92 : 1.0

                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0
                        verticalOffset: 4
                        radius: 10
                        samples: 20
                        color: currentPalette.shadowDark
                    }

                    RowLayout {
                        anchors.centerIn: parent
                        spacing: 8

                        Text {
                            text: "↻"
                            color: "white"
                            font.pixelSize: 18
                            font.bold: true

                            RotationAnimation on rotation {
                                running: loading
                                loops: Animation.Infinite
                                from: 0
                                to: 360
                                duration: 900
                            }
                        }

                        Text {
                            text: loading ? "Loading" : "Refresh"
                            color: "white"
                            font.bold: true
                            font.pixelSize: 13
                        }
                    }

                    MouseArea {
                        id: refreshArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor

                        onClicked: refreshData()
                    }
                }
            }
        }

        // CONTENT
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            // LOADING
            ColumnLayout {
                anchors.centerIn: parent
                spacing: 18
                visible: loading

                BusyIndicator {
                    running: true
                    Layout.alignment: Qt.AlignHCenter
                }

                Text {
                    Layout.alignment: Qt.AlignHCenter
                    text: "Loading system information..."
                    font.pixelSize: 14
                    color: currentPalette.textSecondary
                }
            }

            // MAIN GRID
            GridLayout {
                visible: !loading

                anchors.fill: parent

                columns: width > 900 ? 3 : 1

                rowSpacing: 18
                columnSpacing: 18

                // ================= CPU =================

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    radius: 24
                    color: currentPalette.cardBackground

                    border.width: 1
                    border.color: currentPalette.inputBorder

                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0
                        verticalOffset: 6
                        radius: 18
                        samples: 30
                        color: currentPalette.shadowLight
                    }

                    Rectangle {
                        anchors.fill: parent
                        radius: parent.radius
                        opacity: darkMode ? 0.08 : 0.04

                        gradient: Gradient {
                            GradientStop {
                                position: 0
                                color: "#00c6ff"
                            }

                            GradientStop {
                                position: 1
                                color: "#0072ff"
                            }
                        }
                    }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 14

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 12

                            Rectangle {
                                width: 46
                                height: 46
                                radius: 14

                                gradient: Gradient {
                                    GradientStop {
                                        position: 0
                                        color: "#00c6ff"
                                    }

                                    GradientStop {
                                        position: 1
                                        color: "#0072ff"
                                    }
                                }

                                Text {
                                    anchors.centerIn: parent
                                    text: "CPU"
                                    color: "white"
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            ColumnLayout {
                                spacing: 2

                                Text {
                                    text: "Processor"
                                    font.pixelSize: 18
                                    font.bold: true
                                    color: currentPalette.textPrimary
                                }

                                Text {
                                    text: sysInfo.cpuModel + ", " + sysInfo.cpuCores + " Cores"
                                    font.pixelSize: 12
                                    color: currentPalette.textSecondary
                                    elide: Text.ElideRight
                                    Layout.maximumWidth: 220
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }

                        Canvas {
                            id: cpuGauge

                            Layout.alignment: Qt.AlignHCenter

                            width: 170
                            height: 170

                            property real percent: Math.min(parseFloat(sysInfo.cpuTemp), 100)

                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.reset()

                                var centerX = width / 2
                                var centerY = height / 2
                                var radius = 60

                                ctx.lineWidth = 12

                                ctx.beginPath()
                                ctx.arc(centerX, centerY,
                                        radius,
                                        0,
                                        Math.PI * 2)

                                ctx.strokeStyle = darkMode ? "#2f3542" : "#e8edf3"
                                ctx.stroke()

                                ctx.beginPath()

                                ctx.arc(centerX,
                                        centerY,
                                        radius,
                                        -Math.PI / 2,
                                        ((Math.PI * 2) * (percent / 100)) - Math.PI / 2)

                                ctx.strokeStyle = percentColor(percent)
                                ctx.lineCap = "round"
                                ctx.stroke()
                            }

                            Column {
                                anchors.centerIn: parent
                                spacing: 2

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: sysInfo.cpuTemp
                                    font.pixelSize: 28
                                    font.bold: true
                                    color: currentPalette.textPrimary
                                }

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "Temperature"
                                    font.pixelSize: 11
                                    color: currentPalette.textSecondary
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }
                    }
                }

                // ================= RAM =================

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    radius: 24
                    color: currentPalette.cardBackground

                    border.width: 1
                    border.color: ramTotalMB < min_ram ? "#ff5f57" : currentPalette.inputBorder

                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0
                        verticalOffset: 6
                        radius: 18
                        samples: 30
                        color: currentPalette.shadowLight
                    }

                    Rectangle {
                        anchors.fill: parent
                        radius: parent.radius
                        opacity: darkMode ? 0.08 : 0.04

                        gradient: Gradient {
                            GradientStop {
                                position: 0
                                color: "#00f5a0"
                            }

                            GradientStop {
                                position: 1
                                color: "#00d9f5"
                            }
                        }
                    }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 14

                        RowLayout {
                            spacing: 12

                            Rectangle {
                                width: 46
                                height: 46
                                radius: 14

                                gradient: Gradient {
                                    GradientStop {
                                        position: 0
                                        color: "#00f5a0"
                                    }

                                    GradientStop {
                                        position: 1
                                        color: "#00d9f5"
                                    }
                                }

                                Text {
                                    anchors.centerIn: parent
                                    text: "RAM"
                                    color: "white"
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            ColumnLayout {
                                spacing: 2

                                Text {
                                    text: "Memory"
                                    font.pixelSize: 18
                                    font.bold: true
                                    color: currentPalette.textPrimary
                                }

                                Text {
                                    text: sysInfo.ramUsed + " / " + sysInfo.ramTotal
                                    font.pixelSize: 12
                                    color: currentPalette.textSecondary
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }

                        Canvas {
                            id: ramGauge

                            Layout.alignment: Qt.AlignHCenter

                            width: 170
                            height: 170

                            property real percent: sysInfo.ramPercent

                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.reset()

                                var centerX = width / 2
                                var centerY = height / 2
                                var radius = 60

                                ctx.lineWidth = 12

                                ctx.beginPath()
                                ctx.arc(centerX, centerY,
                                        radius,
                                        0,
                                        Math.PI * 2)

                                ctx.strokeStyle = darkMode ? "#2f3542" : "#e8edf3"
                                ctx.stroke()

                                ctx.beginPath()

                                ctx.arc(centerX,
                                        centerY,
                                        radius,
                                        -Math.PI / 2,
                                        ((Math.PI * 2) * (percent / 100)) - Math.PI / 2)

                                ctx.strokeStyle = percentColor(percent)
                                ctx.lineCap = "round"
                                ctx.stroke()
                            }

                            Column {
                                anchors.centerIn: parent
                                spacing: 2

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: sysInfo.ramPercent + "%"
                                    font.pixelSize: 28
                                    font.bold: true
                                    color: currentPalette.textPrimary
                                }

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "Usage"
                                    font.pixelSize: 11
                                    color: currentPalette.textSecondary
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }

                    }
                }

                // ================= STORAGE =================

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    radius: 24
                    color: currentPalette.cardBackground

                    border.width: 1
                    border.color: currentPalette.inputBorder

                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0
                        verticalOffset: 6
                        radius: 18
                        samples: 30
                        color: currentPalette.shadowLight
                    }

                    Rectangle {
                        anchors.fill: parent
                        radius: parent.radius
                        opacity: darkMode ? 0.08 : 0.04

                        gradient: Gradient {
                            GradientStop {
                                position: 0
                                color: "#a18cd1"
                            }

                            GradientStop {
                                position: 1
                                color: "#6c63ff"
                            }
                        }
                    }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 14

                        RowLayout {
                            spacing: 12

                            Rectangle {
                                width: 46
                                height: 46
                                radius: 14

                                gradient: Gradient {
                                    GradientStop {
                                        position: 0
                                        color: "#a18cd1"
                                    }

                                    GradientStop {
                                        position: 1
                                        color: "#6c63ff"
                                    }
                                }

                                Text {
                                    anchors.centerIn: parent
                                    text: "SSD"
                                    color: "white"
                                    font.bold: true
                                    font.pixelSize: 11
                                }
                            }

                            ColumnLayout {
                                spacing: 2

                                Text {
                                    text: "Storage"
                                    font.pixelSize: 18
                                    font.bold: true
                                    color: currentPalette.textPrimary
                                }

                                Text {
                                    text: sysInfo.storageUsed + " / " + sysInfo.storageTotal
                                    font.pixelSize: 12
                                    color: currentPalette.textSecondary
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }

                        Canvas {
                            id: storageGauge

                            Layout.alignment: Qt.AlignHCenter

                            width: 170
                            height: 170

                            property real percent: sysInfo.storagePercent

                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.reset()

                                var centerX = width / 2
                                var centerY = height / 2
                                var radius = 60

                                ctx.lineWidth = 12

                                ctx.beginPath()
                                ctx.arc(centerX, centerY,
                                        radius,
                                        0,
                                        Math.PI * 2)

                                ctx.strokeStyle = darkMode ? "#2f3542" : "#e8edf3"
                                ctx.stroke()

                                ctx.beginPath()

                                ctx.arc(centerX,
                                        centerY,
                                        radius,
                                        -Math.PI / 2,
                                        ((Math.PI * 2) * (percent / 100)) - Math.PI / 2)

                                ctx.strokeStyle = "#8b7bff"
                                ctx.lineCap = "round"
                                ctx.stroke()
                            }

                            Column {
                                anchors.centerIn: parent
                                spacing: 2

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: sysInfo.storagePercent + "%"
                                    font.pixelSize: 28
                                    font.bold: true
                                    color: currentPalette.textPrimary
                                }

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "Used"
                                    font.pixelSize: 11
                                    color: currentPalette.textSecondary
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }
                    }
                }
            }
        }
    }
}
