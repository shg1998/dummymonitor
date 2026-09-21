import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15

import "qrc:/qml/style"
import "qrc:/qml/extra"

SpinBox {
    value: 50
    editable: false
    implicitWidth: 220
    implicitHeight: 65
   // antialiasing: true
    rotation: vertical ? 90 : 0
    property bool vertical: false
    signal valueAccepted(int value)
    up.onPressedChanged: {
        if (up.pressed === false)
            valueAccepted(value)
    }
    down.onPressedChanged: {
        if (down.pressed === false)
            valueAccepted(value)
    }
    contentItem: TextInput {
        z: 2
        text: parent.textFromValue(parent.value, parent.locale)
        font {
            pixelSize: up.pressed || down.pressed ? 40 : 39
            bold: true
            family: "Ubuntu Condensed"
        }
        rotation: vertical ? -90 : 0
        selectionColor: Colors.dark
        selectedTextColor: Colors.theme.secondary
        horizontalAlignment: Qt.AlignHCenter
        verticalAlignment: Qt.AlignVCenter
        readOnly: !parent.editable
        validator: parent.validator
        inputMethodHints: Qt.ImhFormattedNumbersOnly
      // antialiasing: true
        color: parent.up.pressed
               || parent.down.pressed ? Colors.white : Colors.light
        Behavior on color {
            ColorAnimation {
                duration: 50
            }
        }
        Behavior on font.pixelSize {
            NumberAnimation {
                duration: 50
            }
        }
    }

    up.indicator: Rectangle {
        x: parent.mirrored ? 0 : parent.width - width
        implicitWidth: parent.implicitWidth * 0.3
        implicitHeight: parent.implicitHeight - 10
        anchors.verticalCenter: parent.verticalCenter
        color: parent.up.pressed ? Colors.theme.secondary : Colors.theme.mute
        border.color: Colors.theme.mute
        border.width: 4
        radius: 10
      //  antialiasing: true
       // layer.enabled: true
        anchors.right: parent.right
        anchors.rightMargin: 5
        anchors.margins: 5

        Behavior on color {
            ColorAnimation {
                duration: 50
            }
        }
        IconLabel {
            anchors.centerIn: parent
            display: AbstractButton.IconOnly
            icon.name: "small-right"
            icon.width: parent.height * 0.9
            icon.height: parent.height * 0.9
            icon.color: parent.parent.up.pressed ? Colors.dark : Colors.white
            spacing: 5
            smooth: true
            anchors.verticalCenter: parent.verticalCenter
          //  antialiasing: true
        }
    }

    down.indicator: Rectangle {
        x: parent.mirrored ? parent.width - width : 0
        implicitWidth: parent.implicitWidth * 0.3
        implicitHeight: parent.implicitHeight - 10
        color: parent.down.pressed ? Colors.theme.secondary : Colors.theme.mute
        border.color: Colors.theme.mute
        border.width: 4
        radius: 10
      //  antialiasing: true
       // layer.enabled: true
        anchors.verticalCenter: parent.verticalCenter
        anchors.left: parent.left
        anchors.leftMargin: 5

        anchors.margins: 5
        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }

        IconLabel {
            anchors.centerIn: parent
            display: AbstractButton.IconOnly
            icon.name: "small-left"
            icon.width: parent.height * 0.9
            icon.height: parent.height * 0.9
            icon.color: parent.parent.down.pressed ? Colors.dark : Colors.white
            spacing: 5
            smooth: true
            anchors.verticalCenter: parent.verticalCenter
          //  antialiasing: true
        }
    }

    background: Rectangle {
        anchors.fill: parent
        color: Qt.lighter(Colors.theme.action, 1.2)
        radius: 12
      //  antialiasing: true
//        layer.enabled: true
//        layer.effect: QElevationEffect {
//            elevation: 2
//        }
    }
}
