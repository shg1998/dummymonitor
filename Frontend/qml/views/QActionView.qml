import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/qml/views"
import "qrc:/setting"

Rectangle {
    id: actionBar
    property alias menu: menuBtn
    anchors.right: parent.right
    anchors.top: parent.top
    height: parent.height * 0.85
    width: parent.width * 0.257
    anchors.rightMargin: 10
    anchors.leftMargin: 10
    anchors.topMargin: 10
    color: Colors.theme.foreground
    //antialiasing: true
    radius: 10
    property int buttonWidth: width * 0.15
    property int buttonHeight: height * 0.95
//    layer.enabled: true
//    layer.effect: QElevationEffect {
//        elevation: 32
//    }
    QPopOver {
        id: popover
        x: actionBar.x
        y: actionBar.y + actionBar.height + topPadding
        background.width: actionBar.width
        onClosed: menuBtn.checked = false
        contentItem: QWidgetView {}
    }

    QActionBtn {
        id: menuBtn
        anchors.right: parent.right
        anchors.rightMargin: 5
        bgRadius: 10
        anchors.verticalCenter: parent.verticalCenter
        checkable: true
        icon.name: checked ? "compress" : "expand"
        width: parent.width * 0.10
        height: parent.width * 0.10
        onCheckedChanged: checked ? popover.open() : popover.close()
    }

//    QActionBtn {
//        id: dockbtn
//        checkable: true
//        checked: false
//        icon.name: !checked ? "menu-show" : "menu-hidde"
//        onCheckedChanged: {
//            !checked ? QDeviceProperty.dockState
//                       = Enumerations.DOCK_STATE_SHOW : QDeviceProperty.dockState
//                       = Enumerations.DOCK_STATE_HIDDE
//        }
//        width: parent.width * 0.10
//        height: parent.width * 0.10
//        anchors.verticalCenter: parent.verticalCenter
//        bgRadius: 10
//        anchors.right: menuBtn.left
//        anchors.rightMargin: 5
//    }

    Row {
        id: column
        spacing: 5
        //antialiasing: true
        anchors.verticalCenter: parent.verticalCenter
        anchors.left: parent.left
        anchors.leftMargin: 5
        QIconLabel {
            color: "transparent"
            icon.display: AbstractButton.IconOnly
            width: actionBar.buttonWidth
            height: actionBar.buttonHeight
            iconSize: width * 0.65
            elevationEffect: false
            icon.icon.name: "ethernet"
            visible: dsNetwork.networkSetting.enabel
        }
        QIconLabel {
            color: "transparent"
            icon.display: AbstractButton.IconOnly
            width: actionBar.buttonWidth
            height: actionBar.buttonHeight
            iconSize: width * 0.55
            elevationEffect: false
            icon.icon.name: "wifi-off"
            visible: false
        }
        QIconLabel {
            id: batteryIcon
            visible: false
            property color iconColor: "#32cd32"

            color: "transparent"
            icon.display: AbstractButton.IconOnly
            width: actionBar.buttonWidth
            height: actionBar.buttonHeight
            iconSize: width * 0.60
            elevationEffect: false
            anchors.verticalCenter: parent.verticalCenter
            icon.icon.name: "battery"
            icon.icon.color: iconColor
            rotation: 90
            text: ""
            padding: 15
        }
        // Central connection status: two monitors, crossed out in red when the Central station is not connected.
        // networkSetting.isCentral is a request field (other pages send it as false), so the real TCP link state
        // reported by the Network service in NetworkResult.status is used instead
        QIconLabel {
            id: centralStatusIcon
            property bool connected: false
            Connections {
                target: dsNetwork
                function onNetworkResultChanged(value) {
                    if (value)
                        centralStatusIcon.connected = value.status === 1
                }
            }
            color: "transparent"
            icon.display: AbstractButton.IconOnly
            width: actionBar.buttonWidth
            height: actionBar.buttonHeight - 5
            iconSize: width * 0.57
            elevationEffect: false
            icon.icon.name: "central-link"
            icon.opacity: connected ? 1 : 0.6
            anchors.verticalCenter: parent.verticalCenter

            Rectangle {
                visible: !centralStatusIcon.connected
                width: 4
                height: centralStatusIcon.iconSize * 1.2
                radius: 2
                rotation: 45
                antialiasing: true
                color: "red"
                border.color: actionBar.color
                border.width: 1
                anchors.centerIn: centralStatusIcon.icon
            }
        }

        Connections {
            target: dsDevice

            property int batteryPercent: -1
            property bool batteryAc: false
            property bool batteryLow: false

            function refreshBatteryIcon() {
                const value = batteryPercent
                // Wait for a reading and hide the icon when Peripheral reports no battery (-2).
                batteryIcon.visible = value >= 0
                if (value < 0)
                    return

                batteryIcon.text = value + " %"
                if (batteryAc) {
                    // Keep the charging icon static to avoid continuous redraws on AC power.
                    batteryIcon.iconColor = "#32cd32"
                    batteryIcon.icon.icon.name = "battery-ch2"
                    return
                }

                // The Peripheral curve puts the low battery threshold at 15 % (10.36 V).
                const low = batteryLow || value < 15
                if (low)
                    batteryIcon.iconColor = "red"
                else if (value >= 75)
                    batteryIcon.iconColor = "#32cd32"
                else if (value >= 45)
                    batteryIcon.iconColor = "yellowgreen"
                else
                    batteryIcon.iconColor = "orange"

                if (low)
                    batteryIcon.icon.icon.name = "battery-low"
                else if (value >= 90)
                    batteryIcon.icon.icon.name = "battery" // 100%
                else if (value >= 70)
                    batteryIcon.icon.icon.name = "battery-n1" // 80%
                else if (value >= 55)
                    batteryIcon.icon.icon.name = "battery-n2" // 60%
                else if (value >= 45)
                    batteryIcon.icon.icon.name = "battery-n3" // 50%
                else if (value >= 35)
                    batteryIcon.icon.icon.name = "battery-n4" // 40%
                else if (value >= 25)
                    batteryIcon.icon.icon.name = "battery-n5" // 30%
                else
                    batteryIcon.icon.icon.name = "battery-n6" // 20%
            }

            function onStatusBatteryChanged(value, ac) {
                batteryPercent = value
                batteryAc = ac
                refreshBatteryIcon()
            }

            function onStatusLowBatteryChanged(low) {
                batteryLow = low
                refreshBatteryIcon()
            }
        }

    }
}
