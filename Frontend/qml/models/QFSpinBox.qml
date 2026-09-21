import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/style"
import "qrc:/qml/extra"

SpinBox {
    editable: false
    implicitWidth: 220
    implicitHeight: 55
   // antialiasing: true
    from: 0
    value: 0
    to: 100
    stepSize: 5
    property int decimal: 2
    property DoubleValidator doubleValidator: DoubleValidator {
        bottom: Math.min(parent.from, parent.to)
        top: Math.max(parent.from, parent.to)
    }
    property IntValidator intValidator: IntValidator {
        bottom: Math.min(parent.from, parent.to)
        top: Math.max(parent.from, parent.to)
    }

    validator: doubleValidator
    textFromValue: function (value, locale) {
        return Number(value / 100).toLocaleString(locale, 'f', decimal)
    }

    valueFromText: function (text, locale) {
        return Number.fromLocaleString(locale, text) * 100
    }

    contentItem: TextInput {
        z: 2
        text: parent.textFromValue(parent.value, parent.locale)
        font {
            pixelSize: up.pressed || down.pressed ? 36 : 35
            bold: true
            family: "Ubuntu Condensed"
        }
        selectionColor: Colors.dark
        selectedTextColor: Colors.theme.secondary
        horizontalAlignment: Qt.AlignHCenter
        verticalAlignment: Qt.AlignVCenter
        readOnly: !parent.editable
        validator: parent.validator
        inputMethodHints: Qt.ImhFormattedNumbersOnly
      //  antialiasing: true
        color: parent.up.pressed
               || parent.down.pressed ? Colors.white : Colors.light
        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }
        Behavior on font.pixelSize {
            NumberAnimation {
                duration: 100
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
                duration: 100
            }
        }

        Text {
            text: "+"
            font.pixelSize: 35
            anchors.fill: parent
            fontSizeMode: Text.Fit
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
          //  antialiasing: true
            color: parent.parent.up.pressed ? Colors.dark : Colors.white
            font.bold: true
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

        Text {
            text: "-"
            font.pixelSize: 45
            anchors.fill: parent
            fontSizeMode: Text.Fit
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
          //  antialiasing: true
            font.bold: true
            color: parent.parent.down.pressed ? Colors.dark : Colors.white
        }
    }

    background: Rectangle {
        anchors.fill: parent
        color: Qt.lighter(Colors.theme.action, 1.2)
        radius: 10
     //   antialiasing: true
//        layer.enabled: true
//        layer.effect: QElevationEffect {
//            elevation: 2
//        }
    }
}
