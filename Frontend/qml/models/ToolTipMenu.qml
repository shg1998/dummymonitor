import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/style"

QPopOver {
    id: root

    property color color: Colors.theme.background
    property color textColor: "white"

    modal: true
    closePolicy: Popup.NoAutoClose
    focus: true
    z: 999
    topMargin: parent.height * 0.55
    leftMargin: parent.width * 0.4
    padding: 20

    font {
        family: "Ubuntu Condensed"
        pixelSize: 20
        bold: true
    }

    Overlay.modal: Rectangle {
        color: "transparent"
    }

    Behavior on width {
        NumberAnimation {
            duration: 200
        }

    }

    contentItem: Text {
        font: root.font
        text: root.text
        color: root.textColor
        //antialiasing: true
    }

    enter: Transition {
        NumberAnimation {
            property: "opacity"
            from: 0
            to: 1
            duration: 500
            easing.type: Easing.InOutElastic
            easing.amplitude: 3
            easing.period: 2.5
        }

        NumberAnimation {
            property: "scale"
            from: 0
            to: 1
            duration: 500
            easing.type: Easing.InOutElastic
            easing.amplitude: 3
            easing.period: 2.5
        }

    }

    exit: Transition {
        NumberAnimation {
            property: "opacity"
            from: 1
            to: 0
            duration: 200
            easing.type: Easing.OutCubic
        }

    }

    background: Rectangle {
        color: root.color
        anchors.fill: parent
        z: 0
//        layer.enabled: true
//        antialiasing: true
        radius: 10

        Rectangle {
            anchors.fill: parent
            radius: 10
            color: root.color
            //antialiasing: true
            z: 2

            Rectangle {
                radius: 5
                color: root.color
                width: parent.width * 0.15
                height: parent.width * 0.16
                x: Math.round((root.parent.width - width) * 0.5)
                rotation: 45
                anchors.topMargin: -5
                z: 1
                //antialiasing: true
                visible: root.closed() ? false : true
            }

        }

//        layer.effect: QElevationEffect {
//            elevation: 50
//        }

    }

}
