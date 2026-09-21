import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/style"
import "qrc:/qml/extra"

AbstractButton {
    id: root
    checkable: waiting == true?false:true
    text: checked ? delayText : defaultText
    onCheckedChanged: checked ? undefined : animID.start()

    font.pixelSize: 20
    font.bold: true
    font.family: "Ubuntu Condensed"
    opacity: !waiting ? 1 : 0.8

    implicitWidth: 100
    implicitHeight: 50
  //  antialiasing: true

    property string delayText: qsTr("Waiting")+ mytrans.emptyString
    property string defaultText: qsTr("primary")+ mytrans.emptyString
    property color defaultColor: Colors.theme.primary
    property color checkedColor: Colors.theme.secondary
    property color textColor: Colors.dark
    property color borderColor: checkedColor
    property int radius: 10
    property int duration: 10000
    property bool elevationEffect: true
    property bool waiting: false
    signal started
    signal finished
    signal forceStop
    function start() {
        animID.start()
    }

    onWaitingChanged: {
        waiting ? animation.start() : animation.stop()
        font.pixelSize = waiting ? font.pixelSize - 2 : font.pixelSize + 2
    }

    onForceStop: {
        animID.stop()
        delayAnimID.visible = false
        delayAnimID.width = 0
        delayAnimID.visible = true
        enabled = true
    }

    onStarted: enabled = false
    onFinished: {
        delayAnimID.width = 0
        enabled = true
    }
    QIconLabel {
        id: icon
        icon.icon.name: root.icon.name ? root.icon.name : "loading"
        icon.icon.width: parent.width * 0.24
        icon.icon.height: parent.width * 0.24
        color: "transparent"
        icon.icon.color: Colors.dark
        elevationEffect: false
        anchors.right: parent.right
        visible: root.waiting
        text: ""

        OpacityAnimator {
            from: 0
            to: 1
            duration: 1000
            running: root.waiting
        }

        RotationAnimation on rotation {
            id: animation

            target: icon
            loops: Animation.Infinite
            from: 0
            to: 360
            duration: 2000
            running: root.waiting
        }
    }

    contentItem: Text {
        text: parent.text
        color: parent.textColor
        font.pixelSize: parent.font.pixelSize
        font.bold: parent.font.bold
        font.family: "Ubuntu Condensed"
        font.weight: Font.Black
        horizontalAlignment: waiting ? Text.AlignLeft : Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WordWrap
        font.capitalization: Font.Capitalize
        elide: Text.ElideRight
      //  antialiasing: true
        renderType: Text.QtRendering
        z: 1
    }

    background: Rectangle {
        color: root.checked ? root.checkedColor : root.defaultColor
        radius: parent.radius
      //  antialiasing: true
        scale: down ? 0.95 : 1
        opacity: enabled ? 1 : 0.5
        Behavior on scale {
            ScaleAnimator {
                duration: 100
            }
        }
//        layer.enabled: elevationEffect
//        layer.effect: QElevationEffect {
//            elevation: 10
//        }
    }
    Rectangle {
        id: delayAnimID
        color: root.defaultColor
        height: parent.height
        radius: parent.radius
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.margins: 4
        z: 1

        NumberAnimation {
            id: animID
            target: delayAnimID
            property: "width"
            to: delayAnimID.parent.width - 8
            duration: root.duration
            onStarted: root.started()
            onFinished: root.finished()
        }
    }
}
