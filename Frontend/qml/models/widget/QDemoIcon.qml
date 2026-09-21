import QtQuick 2.15

import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"

Rectangle {
    id: root
    width: parent.width * 0.16
    height: BaseSize.clockView.height - 10
    color: Color.danger
    radius: 10
    anchors.verticalCenter: parent.verticalCenter
   // layer.enabled: true
    visible: dsDevice.deviceSetting.demo
//    layer.effect: QElevationEffect {
//        elevation: 15
//    }
    x: dsDevice.deviceSetting.demo ? parent.x + 1 : (width + 12) * -1
    opacity: dsDevice.deviceSetting.demo ? 1 : 0
    Behavior on opacity {
        NumberAnimation {
            duration: 300
        }
    }
    Behavior on x {
        NumberAnimation {
            easing.type: Easing.InQuint
            duration: 400
        }
    }
    QText {
        id: text
        text: "DEMO"
        anchors.fill: parent
        padding: 5
        leftPadding: 10
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        minimumPixelSize: 28
        font.bold: true
        font.family: QConst.T_FONT_ANTON
        font.pixelSize: minimumPixelSize + Math.round(
                            Math.sqrt(parent.width * 0.1 + parent.height * 0.1))
        color: Colors.theme.foreground
    }

    onVisibleChanged: anim.running = visible

    SequentialAnimation {
        loops: Animation.Infinite
        id: anim
        NumberAnimation {
            target: text
            property: "scale"
            from: 1
            to: 0.99
            duration: 400
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            target: text
            property: "scale"
            from: 0.99
            to: 1
            duration: 400
            easing.type: Easing.InCubic
        }
        NumberAnimation {
            target: text
            property: "scale"
            from: 1
            to: 1.04
            duration: 400
            easing.type: Easing.OutQuad
        }
        NumberAnimation {
            target: text
            property: "scale"
            from: 1.04
            to: 1
            duration: 400
            easing.type: Easing.InQuad
        }
    }
}
