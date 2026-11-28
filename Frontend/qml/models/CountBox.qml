import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15

import "qrc:/qml/style"
import "qrc:/qml/extra"

Rectangle {
    id: spinbox
    implicitWidth: 220
    implicitHeight: 65
  //  antialiasing: true
    color: Qt.lighter(Colors.theme.action, 1.2)
    radius: 12
   // layer.enabled: true
    property int from: 1
    property int to: 100
    property int value: 50
    property int stepSize: 1
    property bool vertical: false
    rotation: vertical ? -90 : 0
    signal editingFinished
    property alias increase: up
    property alias decrease: down
    // true: "-" / "+" signs on the buttons instead of the arrows
    property bool plusMinus: false
    Timer {
        id: increaseTimer
        interval: 200 // 100 ms
        repeat: true
        running: false
        onTriggered: spinbox.increaseValue()
    }

    Timer {
        id: decreaseTimer
        interval: 200 // 100 ms
        repeat: true
        running: false
        onTriggered: spinbox.decreaseValue()
    }
    function increaseValue() {
        if (value < to) {
            value += stepSize
        }
    }

    function decreaseValue() {
        if (value > from) {
            value -= stepSize
        }
    }

//    layer.effect: QElevationEffect {
//        elevation: 2
//    }
    Row {
        width: parent.width
        height: parent.height
        spacing: 4
        leftPadding: 4
        Rectangle {
            enabled: spinbox.value === spinbox.from ? false : true
            opacity: enabled ? 1 : 0.5
            implicitWidth: parent.width * 0.3
            implicitHeight: parent.height * 0.89
            radius: 10
         //   antialiasing: true
            anchors.verticalCenter: parent.verticalCenter
            color: down.pressed ? Colors.theme.secondary : Colors.theme.mute
            border.color: Colors.theme.mute
            border.width: 4
            Behavior on color {
                ColorAnimation {
                    duration: 30
                }
            }
            MouseArea {
                enabled: parent.enabled
                z: 1
                id: down
                anchors.fill: parent
                onPressed: {
                    spinbox.decreaseValue()
                    decreaseTimer.start()
                }
                onReleased: {
                    decreaseTimer.stop()
                    spinbox.editingFinished()
                }
                onCanceled: decreaseTimer.stop()
            }
            IconLabel {
                anchors.centerIn: parent
                display: AbstractButton.IconOnly
                icon.name: "small-left"
                visible: !spinbox.plusMinus
                icon.width: parent.height * 0.9
                icon.height: parent.height * 0.9
                icon.color: down.pressed ? Colors.dark : Colors.white
                spacing: 5
                smooth: true
                anchors.verticalCenter: parent.verticalCenter
              //  antialiasing: true
            }
            // "-" drawn instead of the arrow (plusMinus mode, e.g. volume steppers)
            Item {
                visible: spinbox.plusMinus
                anchors.centerIn: parent
                width: parent.height * 0.42
                height: width
                Rectangle {
                    anchors.centerIn: parent
                    width: parent.width
                    height: Math.max(3, Math.round(parent.width * 0.16))
                    radius: height / 2
                    color: down.pressed ? Colors.dark : Colors.white
                }
            }
        }
        QText {
            id: text_view
            width: parent.width * 0.315
            height: parent.height * 0.9
            text: parent.parent.value
            font.bold: true
            font.pixelSize: up.pressed || down.pressed ? 40 : 39
            rotation: spinbox.vertical ? 90 : 0
            color: up.pressed || down.pressed ? Colors.white : Colors.light
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            anchors.verticalCenter: parent.verticalCenter
            Behavior on color {
                ColorAnimation {
                    duration: 10
                }
            }
            Behavior on font.pixelSize {
                NumberAnimation {
                    duration: 10
                }
            }
        }
        Rectangle {
            enabled: spinbox.value === spinbox.to ? false : true
            opacity: enabled ? 1 : 0.5
            implicitWidth: parent.width * 0.3
            implicitHeight: parent.height * 0.89
            color: up.pressed ? Colors.theme.secondary : Colors.theme.mute
            radius: 10
          //  antialiasing: true
            anchors.verticalCenter: parent.verticalCenter
            border.color: Colors.theme.mute
            border.width: 4
            Behavior on color {
                ColorAnimation {
                    duration: 30
                }
            }
            MouseArea {
                enabled: parent.enabled
                z: 1
                id: up
                anchors.fill: parent
                onPressed: {
                    spinbox.increaseValue()
                    increaseTimer.start()
                }
                onReleased: {
                    increaseTimer.stop()
                    spinbox.editingFinished()
                }
                onCanceled: increaseTimer.stop()
            }
            IconLabel {
                anchors.centerIn: parent
                display: AbstractButton.IconOnly
                icon.name: "small-right"
                visible: !spinbox.plusMinus
                icon.width: parent.height * 0.9
                icon.height: parent.height * 0.9
                icon.color: up.pressed ? Colors.dark : Colors.white
                spacing: 5
                smooth: true
                anchors.verticalCenter: parent.verticalCenter
              //  antialiasing: true
            }
            // "+" drawn instead of the arrow (plusMinus mode, e.g. volume steppers)
            Item {
                visible: spinbox.plusMinus
                anchors.centerIn: parent
                width: parent.height * 0.42
                height: width
                Rectangle {
                    anchors.centerIn: parent
                    width: parent.width
                    height: Math.max(3, Math.round(parent.width * 0.16))
                    radius: height / 2
                    color: up.pressed ? Colors.dark : Colors.white
                }
                Rectangle {
                    anchors.centerIn: parent
                    width: Math.max(3, Math.round(parent.width * 0.16))
                    height: parent.width
                    radius: width / 2
                    color: up.pressed ? Colors.dark : Colors.white
                }
            }
        }
    }
}
