import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

AbstractButton {
    property color defaultColor: Colors.theme.primary
    property color pressedColor: Colors.theme.secondary
    display: AbstractButton.IconOnly
    icon.name: "home"
    icon.width: Math.round(height * 0.7)
    icon.height: Math.round(height * 0.7)
  //  antialiasing: true
    scale: down ? 0.94 : 1.0
    icon.color: Colors.theme.foreground ? Colors.white : parent.down
                                          || parent.checked ? Colors.dark : Colors.white
    property int radius: 13
    property bool elevationEffect: false
    Behavior on scale {
        ScaleAnimator {
            duration: 100
            easing.type: Easing.InOutQuad
        }
    }
    contentItem: IconLabel {
        spacing: parent.display === AbstractButton.IconOnly ? 0 : 5
        leftPadding: parent.display === AbstractButton.IconOnly ? 0 : 5
        display: parent.display
        icon.name: parent.icon.name
        icon.color: parent.icon.color
        icon.width: parent.icon.width
        icon.height: parent.icon.height
        text: parent.text
        color: parent.icon.color
        font.bold: true
        font.pixelSize: 14
        font.family: "Ubuntu Condensed"
        font.capitalization: Font.AllUppercase
      //  antialiasing: true
        anchors.centerIn: parent
    }

    width: 55
    height: 55
    background: Rectangle {
      //  antialiasing: true
        radius: parent.radius
        color: parent.down || parent.checked ? pressedColor : defaultColor
        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }
        border.color: parent.down
                      || parent.checked ? pressedColor : defaultColor
        border.width: 2
    }
}
