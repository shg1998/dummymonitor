import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/style"
import "qrc:/qml/extra"

AbstractButton {
    id: root
    checkable: false
    text: qsTr("primary")+ mytrans.emptyString
    onClicked: {

        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

        animID.start()
    }
    font {
        pixelSize: 20
        bold: true
        family: "Ubuntu Condensed"
    }
    implicitWidth: 100
    implicitHeight: 50
   // antialiasing: true

    property color textColor: Colors.dark
    property int radius: 10
    property int duration: 5000
    property bool elevationEffect: true
    signal started
    signal finished
    signal forceStop
    function start() {
        animID.start()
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
    contentItem: Text {
        text: parent.text
        color: parent.textColor
        font.pixelSize: parent.font.pixelSize
        font.bold: parent.font.bold
        font.family: "Ubuntu Condensed"
        font.weight: Font.Black
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WordWrap
        font.capitalization: Font.Capitalize
        elide: Text.ElideRight
       // antialiasing: true
        renderType: Text.QtRendering
        z: 1
        scale: down ? 0.98 : 1
    }

    background: Rectangle {
        color: Colors.theme.primary
        radius: parent.radius
      //  antialiasing: true
        scale: down ? 0.95 : 1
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
       // color: root.defaultColor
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
