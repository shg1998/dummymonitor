import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

TabBar {
    id: root
    font.bold: true
    font.family: "Ubuntu Condensed"
  //  antialiasing: true
    spacing: 0
    padding: 5

    property var tabNames: []
    property int radius: 15
    property int currentTabIndex: 0

    background: Rectangle {
        color: Qt.lighter(Colors.theme.foreground, 1.2)
        radius: root.radius
        anchors.fill: root
      //  antialiasing: true
    }

    onCurrentTabIndexChanged: {
        if(currentTabIndex >= 0)
            root.setCurrentIndex(currentTabIndex)
    }
}
