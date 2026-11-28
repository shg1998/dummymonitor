import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15

import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"

// Standby screen, same look as QDischarged: shown by quick key (dock) Standby, Monitor button returns to monitor
Rectangle {
    id: root
    visible: false
    width: 1024
    height: 768
    color: "#0C0C10"
    z: 1

    Connections {
        target: GeneralSetting
        function onStandbyChanged() {
            if (GeneralSetting.standby) {
                if (root.visible !== true)
                    root.showWithAnimation()
            } else {
                if (root.visible !== false)
                    root.hideWithAnimation()
            }
        }
    }

    // Transform for slide animation
    transform: Translate {
        id: slideTransform
        y: 0
    }

    // Animation for sliding up (hide)
    NumberAnimation {
        id: slideUpAnimation
        target: slideTransform
        property: "y"
        from: 0
        to: root.height
        duration: 500
        easing.type: Easing.InOutQuad

        onFinished: {
            root.visible = false
        }
    }

    // Animation for sliding down (show)
    NumberAnimation {
        id: slideDownAnimation
        target: slideTransform
        property: "y"
        from: root.height
        to: 0
        duration: 500
        easing.type: Easing.InOutQuad

        onStarted: {
            root.visible = true
        }
    }

    function hideWithAnimation() {
        slideDownAnimation.stop()
        slideUpAnimation.start()
    }

    function showWithAnimation() {
        slideUpAnimation.stop()
        if (!root.visible) {
            slideTransform.y = root.height
        }
        slideDownAnimation.start()
    }

    // Block touch events to underlying layers while standby is shown
    MouseArea {
        id: touchBlocker
        anchors.fill: parent
        hoverEnabled: true
        onPressed: mouse.accepted = true
        onReleased: mouse.accepted = true
        onClicked: {

            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            mouse.accepted = true
        }
        onDoubleClicked: mouse.accepted = true
        onWheel: wheel.accepted = true
    }

    Item {
        anchors.fill: parent

        // Central logo and status area
        Item {
            id: centralArea
            anchors.centerIn: parent
            width: 700
            height: 500

            Item {
                id: logoContainer
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                width: logoText.width
                height: logoText.height

                Text {
                    id: logoText
                    anchors.centerIn: parent
                    text: qsTr("SAADAT")+ mytrans.emptyString
                    font.family: "Segoe UI, Arial, sans-serif"
                    font.pixelSize: 128
                    font.weight: Font.Bold
                    color: "#ecf0f1"

                    SequentialAnimation {
                        running: root.visible
                        loops: Animation.Infinite

                        PropertyAnimation {
                            target: logoText
                            property: "scale"
                            from: 1.0
                            to: 1.02
                            duration: 1500
                            easing.type: Easing.InOutSine
                        }

                        PropertyAnimation {
                            target: logoText
                            property: "scale"
                            from: 1.02
                            to: 1.0
                            duration: 1500
                            easing.type: Easing.InOutSine
                        }
                    }
                }

                DropShadow {
                    id: glowEffect
                    enabled: root.visible
                    anchors.fill: logoText
                    source: logoText
                    horizontalOffset: 0
                    verticalOffset: 0
                    radius: 1
                    samples: 21
                    color: "#3498db"
                    transparentBorder: true

                    SequentialAnimation {
                        running: root.visible
                        loops: Animation.Infinite

                        PropertyAnimation {
                            target: glowEffect
                            property: "radius"
                            from: 5
                            to: 15
                            duration: 2000
                            easing.type: Easing.InOutSine
                        }

                        PropertyAnimation {
                            target: glowEffect
                            property: "radius"
                            from: 15
                            to: 5
                            duration: 2000
                            easing.type: Easing.InOutSine
                        }
                    }
                }
            }

            Text {
                id: statusText
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: logoContainer.bottom
                anchors.topMargin: 30
                text: qsTr("Standby")+ mytrans.emptyString
                font.family: "Arial"
                font.pixelSize: 28
                color: "#bdc3c7"
            }
        }

        // Bottom button area (Monitor only)
        Row {
            id: buttonRow
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 300
            spacing: 40

            Rectangle {
                id: monitorBtn
                width: 250
                height: 50
                color: "transparent"
                border.color: "#ecf0f1"
                border.width: 2
                radius: 5

                MouseArea {
                    anchors.fill: parent
                    hoverEnabled: true
                    // higher z-order than the blocker
                    z: 2

                    onEntered: {
                        parent.color = "#34495e"
                        parent.border.color = "#3498db"
                        monitorBtnText.color = "#3498db"
                    }
                    onExited: {
                        parent.color = "transparent"
                        parent.border.color = "#ecf0f1"
                        monitorBtnText.color = "#ecf0f1"
                    }
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        GeneralSetting.standby = false
                    }
                }

                Text {
                    id: monitorBtnText
                    anchors.centerIn: parent
                    text: qsTr("Resume Monitor")+ mytrans.emptyString
                    font.family: "Arial"
                    font.pixelSize: 16
                    color: "#ecf0f1"

                    Behavior on color {
                        ColorAnimation { duration: 200 }
                    }
                }

                Behavior on color {
                    ColorAnimation { duration: 200 }
                }

                Behavior on border.color {
                    ColorAnimation { duration: 200 }
                }
            }
        }
    }
}
