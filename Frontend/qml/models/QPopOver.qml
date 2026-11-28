import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Templates 2.15 as T
import "qrc:/qml/extra"
import "qrc:/qml/style"

Popup {
    id: popup
    property color backgroundColor: Colors.theme.foreground
    modal: false
    padding: 10
    parent: Overlay.overlay
    property alias radius: body.radius

    enter: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "opacity"
                from: 0
                to: 1
                easing.type: Easing.InBack
                duration: 100
            }

            NumberAnimation {
                property: "scale"
                from: 0
                to: 1
                easing.type: Easing.OutBounce
                duration: 100
            }
        }
    }

    exit: Transition {
        NumberAnimation {
            property: "opacity"
            from: 1
            to: 0
            duration: 100
        }
    }

    contentItem: Item {}

    background: Rectangle {
        id: body
        color: backgroundColor
        radius: 15
      //  layer.enabled: true
     //   antialiasing: true

//        layer.effect: QElevationEffect {
//            elevation: 10
//        }
    }
}
