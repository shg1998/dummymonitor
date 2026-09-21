import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"
import "qrc:/qml/extra"
import "qrc:/setting"

Popup {
    id: poweroffmenu
    y: parent.width * 0.2
    spacing: 5
    x: 40 * -2
    enabled: opened
    scale: 0
    contentItem: Column {
        enabled: poweroffmenu.enabled
        spacing: 10
        QIconButton {
            id: poweroff
            defaultColor: "transparent"
            icon.name: "poweroff"
            pressedColor: Qt.lighter("#C8233E", 1.2)
            Component.onCompleted: clicked.connect(
                                       dsDevice.hardware.powerOffBtnClicked)
        }
        QIconButton {
            id: restart
            defaultColor: "transparent"
            pressedColor: Qt.lighter("#EAA631", 1.2)
            icon.name: "rotate-right"
            Component.onCompleted: clicked.connect(
                                       dsDevice.hardware.rebootBtnClicked)
        }
        QIconButton {
            id: standby
            defaultColor: "transparent"
            icon.name: "sleep"
            pressedColor: Qt.lighter("#1F5BFF", 1.2)
            Component.onCompleted: clicked.connect(
                                       dsDevice.hardware.standbyBtnClicked)
        }
    }

    modal: false
    parent: Overlay.overlay

    enter: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "x"
                easing.type: Easing.InQuad
                to: 10
                duration: 300
            }

            NumberAnimation {
                property: "scale"
                easing.type: Easing.InQuad
                from: 0
                to: 1
                duration: 300
            }
        }

        //        PropertyAction {
        //            target: Setting.shutdown
        //            property: "opened"
        //            value: true
        //        }
    }
    exit: Transition {
        NumberAnimation {
            property: "x"
            easing.type: Easing.OutQuad
            to: 40 * -2
            duration: 300
        }
        NumberAnimation {
            property: "scale"
            easing.type: Easing.OutQuad
            from: 1
            to: 0
            duration: 300
        }
    }

    background: Rectangle {
        color: Colors.theme.foreground
        radius: 15
//        layer.enabled: true
//        antialiasing: true
//        layer.effect: QElevationEffect {
//            elevation: 30
//        }
    }
}
