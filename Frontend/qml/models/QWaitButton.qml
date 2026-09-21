import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/style"

AbstractButton {
    id: root

    property color defaultColor: Color.theme.primary
    property color checkedColor: Color.theme.primary
    property color textColor: Color.dark
    property color borderColor: checkedColor
    property int radius: 10
    property string delayText: qsTr("Waiting")+ mytrans.emptyString
    property string defaultText: qsTr("primary")+ mytrans.emptyString
    property bool elevationEffect: false


    checkable: true
    text: checked ? delayText : defaultText
    onCheckedChanged: {
        checked ? animation.start() : animation.stop()
        font.pixelSize = checked ? font.pixelSize - 2 : font.pixelSize + 2
    }
    opacity: !checked ? 1 : 0.95
    font.pixelSize: 14
    font.bold: true
    font.family: "Ubuntu Condensed"
    implicitWidth: 100
    implicitHeight: 50
   // antialiasing: true

    Behavior on opacity {
        OpacityAnimator {
            duration: 100
        }
    }

    QIconLabel {
        id: icon
        icon.icon.name: root.icon.name ? root.icon.name : "loading"
        icon.icon.width: parent.width * 0.24
        icon.icon.height: parent.width * 0.24
        color: "transparent"
        icon.icon.color: Color.dark
        elevationEffect: false
        anchors.right: parent.right
        visible: root.checked
        text: ""

        OpacityAnimator {
            from: 0
            to: 1
            duration: 1000
            running: checked
        }

        RotationAnimation on rotation {
            id: animation

            target: icon
            loops: Animation.Infinite
            from: 0
            to: 360
            duration: 2000
            running: root.checked
        }
    }

    contentItem: Text {
        text: parent.text
        color: parent.textColor
        font.pixelSize: parent.font.pixelSize
        font.bold: parent.font.bold
        font.family: "Ubuntu Condensed"
        verticalAlignment: Text.AlignVCenter
        horizontalAlignment: checked ? Text.AlignLeft : Text.AlignHCenter
        font.capitalization: Font.Capitalize
        //antialiasing: true
        padding: 5
    }

    background: Rectangle {
        border.color: borderColor
        border.width: 2
        color: defaultColor
        radius: parent.radius
        //antialiasing: true
        scale: down ? 0.96 : 1
        opacity: root.checked ? 0.8 : 1
      //  layer.enabled: elevationEffect

        Behavior on scale {
            ScaleAnimator {
                duration: 100
            }
        }

//        layer.effect: QElevationEffect {
//            elevation: 5
//        }
    }
}
