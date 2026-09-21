import QtQuick 2.15
import "qrc:/qml/style"
import "qrc:/qml/models"

Item {
    anchors.fill: parent
    clip: true
  //  antialiasing: true
    Rectangle {
        anchors.fill: parent
        anchors.margins: 5
        color: Colors.theme.background
        radius: 15
    //    antialiasing: true
        Rectangle {
            radius: 5
            width: parent.width * 0.25
            height: parent.height * 0.3
            anchors.top: parent.top
            anchors.topMargin: -height * 0.7
            anchors.horizontalCenter: parent.horizontalCenter
            color: Colors.theme.foreground
         //   antialiasing: true
            QText {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: Math.round(parent.height * 0.1)
                wrapMode: Text.WordWrap
                font.pixelSize: 20
            }
        }
    }
}
