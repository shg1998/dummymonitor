import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Templates 2.15 as T
import QtQuick.Shapes 1.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

T.TextField {
    id: root
    placeholderText: qsTr("hello world")+ mytrans.emptyString
    placeholderTextColor: Colors.light
    activeFocusOnPress: true
    color: "#9bf6ff"
    height: 50
    width: 200
    text: ""
    clip: true
    horizontalAlignment: Qt.AlignLeft
    verticalAlignment: Qt.AlignVCenter
    leftPadding: 10
    rightPadding: 10
    selectedTextColor: Colors.dark
    selectionColor: Colors.white
    property bool validatorWarning: true
    property string previousAcceptedValue

    onAccepted: {
        focus = false
        if (acceptableInput) {
            previousAcceptedValue = displayText
        }
    }
    onPlaceholderTextChanged: {
        if (placeholderText.length !== 0) {
            background.border.color = "transparent"
            background.border.width = 0
        }
    }

    font {
        pixelSize: 20
        bold: true
        family: "Ubuntu Condensed"
    }

    Text {
        id: placeholderID
        text: qsTr(parent.placeholderText)
        anchors.verticalCenter: parent.verticalCenter
        leftPadding: parent.leftPadding
        color: parent.placeholderTextColor
        font: parent.font
        visible: parent.displayText.length === 0
    }
    onTextChanged: {
        if (validatorWarning) {
            if (acceptableInput) {
                background.border.width = 0
                background.border.color = "transparent"
            } else {
                background.border.width = 2
                background.border.color = "red"
            }
        } else {
            background.border.width = 0
            background.border.color = "transparent"
        }
    }

    cursorDelegate: Rectangle {
        id: cursor
        property Item input: parent

        width: 3
        height: input.cursorRectangle.height - 5
        color: Colors.theme.secondary
        //antialiasing: true
        radius: 5
        visible: input.activeFocus
                 && input.selectionStart === input.selectionEnd
        state: "on"

        Connections {
            target: input
            function onCursorPositionChanged() {
                state = "on"
                timer.restart()
            }
        }

        Timer {
            id: timer
            running: cursor.visible && Qt.styleHints.cursorFlashTime >= 2
            repeat: true
            interval: Qt.styleHints.cursorFlashTime / 2
            onTriggered: cursor.state = cursor.state == "on" ? "off" : "on"
            onRunningChanged: {
                if (!running)
                    cursor.state = "on"
            }
        }

        states: [
            State {
                name: "on"
                PropertyChanges {
                    target: cursor
                    opacity: 1
                }
            },
            State {
                name: "off"
                PropertyChanges {
                    target: cursor
                    opacity: 0
                }
            }
        ]

        transitions: [
            Transition {
                from: "on"
                to: "off"
                NumberAnimation {
                    property: "opacity"
                    duration: 150
                }
            }
        ]
    }

    background: Rectangle {
        color: Colors.theme.action
        implicitHeight: 50
        implicitWidth: 200
        radius: 8
        //antialiasing: true

        TapHandler {
            margin: 0
            enabled: false
            onDoubleTapped: root.selectAll()
            onSingleTapped: root.cursorPosition = root.text.length
            gesturePolicy: TapHandler.ReleaseWithinBounds
        }
        Rectangle {
            anchors.fill: parent
            anchors.margins: 3
            radius: 8
            color: Colors.theme.mute
            opacity: root.focus ? 0.5 : 0
            border.color: "transparent"
            border.width: 0
            //antialiasing: true
            Behavior on border.color {
                ColorAnimation {
                    duration: 80
                }
            }
            Behavior on opacity {
                OpacityAnimator {
                    duration: 80
                }
            }
        }
    }
    Component.onCompleted: previousAcceptedValue = text
}
