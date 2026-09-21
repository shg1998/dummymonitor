import QtQuick 2.15
import QtQuick.Layouts 1.15

import "qrc:/qml/style"
import "qrc:/setting"

Rectangle {
    id: root
    radius: 10
    color: Colors.theme.background
  //  antialiasing: true
    border.width: 2
    clip: true
    border.color: Colors.theme.background
    property color defaultBorderColor: "transparent"
    property bool longPressed: false
    property bool isAnimated: false
    property QtObject setting: GeneralSetting.menu
    property color itemColor: "transparent"

    function setBorderColor(flag, color) {
        if (flag) {
            border.color = color
            scale = 0.98
        } else {
            border.color = defaultBorderColor
            scale = 1
        }
    }

    Behavior on scale {
        NumberAnimation {
            duration: 150
            easing.type: Easing.InOutQuad
        }
    }
    Behavior on color {
        ColorAnimation {
            duration: 200
        }
    }

    states: [
        State {
            name: "VISIBLE"
            PropertyChanges {
                target: root
                scale: 1
                opacity: 1
            }
        },
        State {
            name: "HIDDE"
            PropertyChanges {
                target: root
                scale: 0
                opacity: 0
            }
        }
    ]

    transitions: [
        Transition {
            from: "VISIBLE"
            to: "HIDDE"
            NumberAnimation {
                property: "scale"
                easing.type: Easing.InSine
                duration: 200
            }
            NumberAnimation {
                property: "opacity"
                easing.type: Easing.InSine
                duration: 200
                onFinished: root.visible = false
            }
        },
        Transition {
            from: "HIDDE"
            to: "VISIBLE"
            NumberAnimation {
                property: "scale"
                easing.type: Easing.InSine
                duration: 200
            }
            NumberAnimation {
                property: "opacity"
                easing.type: Easing.InSine
                duration: 200
            }
        }
    ]
}
