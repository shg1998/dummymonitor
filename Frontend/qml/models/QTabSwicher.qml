import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"

TabBar {
    visible: false
    id: tabbar
    font.bold: true
    font.family: "Ubuntu Condensed"
    implicitWidth: parent.width * 0.5
    anchors.top: parent.top
    anchors.topMargin: 5
    width: parent.width * 0.25
    height: parent.height * 0.12
  //  antialiasing: true
    spacing: 0
    padding: 5
    property var tabNames: ["ALL"]
    background: Rectangle {
        color: Colors.theme.foreground
        radius: 10
        anchors.fill: parent
      //  antialiasing: true
        Rectangle {
            anchors.fill: parent
            anchors.margins: 4
            color: Colors.theme.background
            opacity: 0.4
            radius: 10
         //   antialiasing: true
        }
    }

    Repeater {
        model: tabbar.tabNames
        TabButton {
            text: modelData
            height: tabbar.height * 0.85
            width: tabbar.width / 2 * 0.95
            font.bold: true
            font.pixelSize: 12 + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
        }
    }
}
