import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"

Rectangle {
    id: root
    anchors.horizontalCenter: parent.horizontalCenter
    width: parent.width * 0.8
    height: parent.height * 0.08
    radius: 10
    scale: 1
    anchors.top: parent.top
    anchors.topMargin: 10
    //antialiasing: true
    color: Colors.theme.primary
    property string text: ""

    SequentialAnimation {
        id: animation
        running: true
        ParallelAnimation {
            NumberAnimation {
                target: root
                property: "anchors.topMargin"
                easing.type: Easing.InExpo
                to: root.anchors.margins
                duration: 500
            }
            NumberAnimation {
                target: root
                property: "opacity"
                easing.type: Easing.InExpo
                to: 1
                duration: 390
            }
        }
        PauseAnimation {
            duration: 800
        }
        ParallelAnimation {
            NumberAnimation {
                target: root
                property: "anchors.topMargin"
                to: (height + root.anchors.margins) * -1
                duration: 510
                easing.type: Easing.OutQuad
            }
            NumberAnimation {
                target: root
                property: "opacity"
                to: 0
                duration: 400
                easing.type: Easing.OutQuad
            }
        }
    }

    QText {
        id: text
        text: parent.text
        color: Colors.dark
        font.pixelSize: parent.width * 0.15
        font.capitalization: Font.Capitalize
        anchors.centerIn: parent
    }
    Component.onCompleted: root.textChanged.connect(animation.restart)
}
