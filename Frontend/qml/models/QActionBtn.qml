import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import QtGraphicalEffects 1.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

AbstractButton {
    property color defaultColor: Colors.theme.background
    property color selectedColor: Colors.theme.primary
    property int bgRadius: 10
    display: AbstractButton.IconOnly
    scale: down ? 0.96 : 1.0

    Behavior on scale {
        SequentialAnimation {
            NumberAnimation {
                property: "scale"
                from: 1
                to: 0.96
                duration: 30
                easing.type: Easing.InOutQuad
            }
            NumberAnimation {
                property: "scale"
                from: 0.96
                to: 1
                duration: 50
                easing.type: Easing.InOutQuad
            }
            NumberAnimation {
                property: "scale"
                from: 1
                to: 1.08
                duration: 30
                easing.type: Easing.InOutQuad
            }
            NumberAnimation {
                property: "scale"
                from: 1.08
                to: 1
                duration: 50
                easing.type: Easing.InOutQuad
            }
        }
    }
    contentItem: IconLabel {
        id: iconLabel
        display: parent.display
        icon.name: parent.icon.name
        color: parent.down ? Colors.theme.foreground : parent.icon.color
        icon.color: parent.down
                    || parent.checked ? Colors.dark : Colors.white
        icon.width: Math.round(parent.width * 0.7)
        icon.height: Math.round(parent.width * 0.7)
      //  antialiasing: true
        anchors.centerIn: parent
    }

    width: 55
    height: 50
  //  antialiasing: true
    background: Rectangle {
     //   antialiasing: true
        radius: bgRadius
        color: parent.down || parent.checked ? selectedColor : defaultColor
        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }
//        layer.enabled: false
//        layer.effect: QElevationEffect {
//            elevation: 0
//        }
    }
}
