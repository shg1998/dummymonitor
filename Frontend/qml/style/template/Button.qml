import QtQuick 2.15
import QtQuick.Templates 2.15 as T
import "qrc:/qml/style"
import "qrc:/qml/extra"

T.Button {
    property color defaultColor: Colors.theme.primary
    property color pressedColor: Colors.theme.secondary
    property color checkedColor: Colors.theme.secondary
    property color textColor: Colors.dark
    property int bgRadius: 10

    text: qsTr("primary")+ mytrans.emptyString
    font.pixelSize: 20
    contentItem: Text {
        text: parent.text
        color: parent.textColor
        width: parent.width * 0.8
        font.pixelSize: down ? parent.font.pixelSize - 2 : parent.font.pixelSize
        font.bold: parent.font.bold
        font.family: "Ubuntu Condensed"
        font.weight: Font.Black
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WordWrap
        font.capitalization: Font.Capitalize
        elide: Text.ElideLeft
        //antialiasing: true
        Behavior on font.pixelSize {
            NumberAnimation {
                duration: 100
            }
        }
    }

    font.bold: true
    font.family: "Ubuntu Condensed"
    implicitWidth: 100
    implicitHeight: 50
    //antialiasing: true
    background: Rectangle {
        border.color: checkable ? "transparent" : defaultColor
        border.width: down ? 3 : 0
        color: down || checked ? pressedColor : defaultColor
        radius: bgRadius
        //antialiasing: true
        scale: down ? 0.96 : 1
        Behavior on scale {
            ScaleAnimator {
                duration: 100
            }
        }
        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }
    }
    Component.onCompleted: {
        if (checkable)
            pressedColor = checkedColor
    }
}
