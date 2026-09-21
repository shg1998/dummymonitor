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
            color: "transparent"
            icon.display: AbstractButton.IconOnly
            width: actionBar.buttonWidth
            height: actionBar.buttonHeight - 5
            iconSize: width * 0.57
            elevationEffect: false
            icon.icon.name: "central"
            visible: dsNetwork.networkSetting.isCentral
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
            text: "10 %"
            padding: 15

            ColorAnimation {
                id: chargingAnimation
                target: batteryIcon
                property: "iconColor"
                from: "#90ee90"
                to: "#32cd32"
                duration: 2000
                loops: Animation.Infinite
                easing.type: Easing.InOutSine
                running: false
            }
        }
        Connections {
            target: dsDevice

            function onStatusBatteryChanged(value, ac) {
                batteryIcon.visible = true
                if (ac) {
                    chargingAnimation.start();
                } else {
                    chargingAnimation.stop();

                    if (value >= 80)
                        batteryIcon.iconColor = "#32cd32";
                    else if (value >= 50)
                        batteryIcon.iconColor = "yellowgreen";
                    else if (value >= 30)
                        batteryIcon.iconColor = "orange";
                    else
                        batteryIcon.iconColor = "red";
                }

                if (ac) {
                    batteryIcon.icon.icon.name = "battery-ch2";

                } else {
                    if (value >= 90)
                        batteryIcon.icon.icon.name = "battery"; // 100%
                    else if (value >= 70)
                        batteryIcon.icon.icon.name = "battery-n1"; // 80%
                    else if (value >= 55)
                        batteryIcon.icon.icon.name = "battery-n2"; // 60%
                    else if (value >= 45)
                        batteryIcon.icon.icon.name = "battery-n3"; // 50%
                    else if (value >= 35)
                        batteryIcon.icon.icon.name = "battery-n4"; // 40%
                    else if (value >= 25)
                        batteryIcon.icon.icon.name = "battery-n5"; // 30%
                    else if (value >= 15)
                        batteryIcon.icon.icon.name = "battery-n6"; // 20%
                    else
                        batteryIcon.icon.icon.name = "battery-low"; // 10% critical
                }


                batteryIcon.text = value + " %";
            }
        }

    }
}
