import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/qml/layout"
import "qrc:/setting"

Rectangle {
    id: root
    anchors.top: parent.top
    radius: 10
    color: Colors.theme.buttonDanger
    height: BaseSize.toastView.height
    width: BaseSize.toastView.width / 2
    //antialiasing: true
    anchors.topMargin: 10
    Timer {
        id: timer
        interval: 50
        repeat: false
        onTriggered: root.state = "CLOSE"
    }
    function showToast() {
        state = "OPEN"
        timer.start()
    }

    Behavior on scale {
        NumberAnimation {
            easing.type: Easing.InQuart
            duration: 100
        }
    }
    states: [
        State {
            name: "OPEN"
            PropertyChanges {
                target: root
                anchors.topMargin: 10
                opacity: 1
            }
        },
        State {
            name: "CLOSE"
            PropertyChanges {
                target: root
                anchors.topMargin: (height + 10) * -1
                opacity: 0
            }
        }
    ]

    transitions: [
        Transition {
            from: "OPEN"
            to: "CLOSE"

            ParallelAnimation {
                NumberAnimation {
                    property: "anchors.topMargin"
                    easing.type: Easing.OutQuint
                    duration: 400
                    onFinished: root.enabled = false
                }
                NumberAnimation {
                    property: "opacity"
                    easing.type: Easing.OutQuint
                    duration: 400
                }
            }
        },
        Transition {
            from: "CLOSE"
            to: "OPEN"
            ParallelAnimation {
                NumberAnimation {
                    property: "anchors.topMargin"
                    easing.type: Easing.OutQuint
                    duration: 400
                    onFinished: root.enabled = true
                }
                NumberAnimation {
                    property: "opacity"
                    easing.type: Easing.OutQuint
                    duration: 400
                }
            }
        }
    ]

    QIconLabel {
        anchors.centerIn: parent
        anchors.fill: parent
        text: Setting.actionBar.alarmPauseTime
        color: parent.color
        icon.icon.name: "/alarm/alarm-off"
        icon.icon.color: Colors.theme.background
        icon.color: Colors.theme.background
    }

//    layer.enabled: true
//    layer.effect: QElevationEffect {
//        elevation: 10
//    }
}
