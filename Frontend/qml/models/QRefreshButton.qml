import QtQuick 2.15
import "qrc:/qml/style"

QIconButton {
    id: root
    anchors.right: parent.right
    anchors.rightMargin: 5
    width: parent.height / 1.4
    height: parent.height / 1.4
    icon.width: Math.round(height * 0.6)
    icon.height: Math.round(height * 0.6)
    padding: 5
    checkable: true
    icon.name: root.checked ? "" : "repeat"
    radius: 8
    defaultColor: Colors.theme.foreground
    anchors.verticalCenter: parent.verticalCenter
    QIconLabel {
        id: icon
        icon.icon.name: root.icon.name ? root.icon.name : "repeat"
        anchors.centerIn: parent
        icon.width: root.width * 1.2
        icon.height: root.height * 1.2
        color: "transparent"
        icon.icon.color: Colors.dark
        elevationEffect: false
        visible: root.checked
        text: ""
      //  antialiasing: true
        RotationAnimation on rotation {

            id: animation
            target: icon
            loops: Animation.Infinite
            from: 0
            to: 360
            duration: 3000
            running: root.checked
        }
    }
    Component.onCompleted: parent.rightPadding = width + 5
}
