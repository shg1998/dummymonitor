import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import "qrc:/qml/style"

IconImage {
    id: root
    source: "qrc:/icons/handler.svg"
    height: parent.height * 0.35
    width: parent.width * 0.11
  //  antialiasing: true
    scale: visible ? 1.4 : 0
    color: Colors.theme.secondary
    opacity: visible ? 1 : 0
    cache: true
    property bool pressed: false
    signal tapedChanged

    anchors {
        horizontalCenter: parent.horizontalCenter
    }

    //    Behavior on color {
    //        ColorAnimation {
    //            duration: 200
    //            easing: Easing.InCurve
    //        }
    //    }
    Behavior on opacity {
        OpacityAnimator {
            duration: 200
            easing: Easing.InCurve
        }
    }

    //    Behavior on scale {
    //        OpacityAnimator {
    //            duration: 200
    //            easing: Easing.InCurve
    //        }
    //    }
    TapHandler {
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchScreen
        onPressedChanged: {
            root.pressed = pressed
            root.tapedChanged()
        }
    }
}
