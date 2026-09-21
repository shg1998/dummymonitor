import QtQuick 2.0
import "qrc:/qml/style"

Rectangle {
    id: root
    width: parent.width * 0.2
    height: parent.width * 0.2
    radius: width / 2
    anchors.top: parent.top
    anchors.right: parent.right
    anchors.margins: 8
    border.width: 0
    color: Qt.darker(Colors.theme.background, 1.7)
    enabled: true
  //  antialiasing: true
    visible: parent.checked
    onVisibleChanged: anim.running = visible

    SequentialAnimation {
        loops: Animation.Infinite
        id: anim
        NumberAnimation {
            target: root
            property: "scale"
            from: 1
            to: 0.94
            duration: 300
            easing.type: Easing.InQuad
        }
        NumberAnimation {
            target: root
            property: "scale"
            from: 0.94
            to: 1
            duration: 300
            easing.type: Easing.OutQuad
        }
        NumberAnimation {
            target: root
            property: "scale"
            from: 1
            to: 1.1
            duration: 300
            easing.type: Easing.OutQuad
        }
        NumberAnimation {
            target: root
            property: "scale"
            from: 1.1
            to: 1
            duration: 300
            easing.type: Easing.InQuad
        }
    }
}
