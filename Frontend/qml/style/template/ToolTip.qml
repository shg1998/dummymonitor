import QtQuick 2.15
import QtQuick.Templates 2.15 as T
import "qrc:/qml/extra"
import "qrc:/qml/style"

T.ToolTip {
    id: root
    implicitWidth: Math.ceil(
                       contentItem.implicitWidth) + leftPadding + rightPadding
    implicitHeight: Math.ceil(
                        contentItem.implicitHeight) + topPadding + bottomPadding
    Behavior on width {
        NumberAnimation {
            duration: 100
        }
    }
    x: parent ? Math.round((parent.width - implicitWidth) / 2) : 0
    y: -implicitHeight - 15
    z: 999

    property int radius: 10
    property color color: Colors.theme.foreground
    property color textColor: Colors.white
    margins: 10
    padding: 10
    delay: 150

    contentItem: Text {
        font: root.font
        text: root.text
        color: root.textColor
        anchors.centerIn: parent.Center
    }

    enter: Transition {
        NumberAnimation {
            property: "opacity"
            from: 0.0
            to: 1.0
            duration: 150
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            property: "scale"
            from: 0.0
            to: 1.0
            duration: 150
            easing.type: Easing.OutCubic
        }
    }

    exit: Transition {
        NumberAnimation {
            property: "opacity"
            from: 1.0
            to: 0.0
            duration: 100
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            property: "scale"
            from: 1.0
            to: 0.0
            duration: 150
            easing.type: Easing.OutCubic
        }
    }

    background: Rectangle {
        color: "transparent"
        anchors.fill: parent
        z: 0
        //antialiasing: true
        Rectangle {
            anchors.fill: parent
            radius: root.radius
            color: root.color
            //antialiasing: true
            z: 2
            border.color: Qt.darker(color, 1.3)
            border.width: 2
            Rectangle {
                radius: root.radius / 2
                color: root.color
                width: parent.width * 0.16
                height: parent.width * 0.16
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                rotation: 45
                anchors.bottomMargin: -5
                z: 1
                //antialiasing: true
            }
        }
    }
    font {
        family: "Ubuntu Condensed"
        pixelSize: 20
        bold: true
    }
}
