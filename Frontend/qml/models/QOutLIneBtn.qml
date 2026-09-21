import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"

AbstractButton {
    property color defaultColor: "transparent"
    property color pressedColor: Colors.theme.primary
    property color textColor: down ? Colors.dark : Colors.white
    property color borderColor: pressedColor
    property int radius: 10
    text: qsTr("primary")+ mytrans.emptyString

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
      //  antialiasing: true
        renderType: Text.QtRendering
    }

    font.pixelSize: 20
    font.bold: true
    font.family: "Ubuntu Condensed"
    implicitWidth: 100
    implicitHeight: 40
   // antialiasing: true
    background: Rectangle {
        border.color: borderColor
        border.width: down ? 0 : 2
        color: down ? pressedColor : defaultColor
        radius: parent.radius
      //  antialiasing: true
        Behavior on color {
            ColorAnimation {
                easing.type: Easing.InSine
                duration: 200
            }
        }
    }
}
