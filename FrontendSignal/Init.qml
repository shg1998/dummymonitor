import QtQuick 2.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15

Rectangle {
    id: root
    visible: true
    width: 1024
    height: 768
    color: "#0C0C10"
    z: 1



    // Animation properties
    property bool shouldHide: false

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
            // Don't reset position here - let showWithAnimation handle it
        }
    }

    // Animation for sliding down (show) - reverse animation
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


    // Main content area
    Item {
        anchors.fill: parent

        // Central logo and status area
        Item {
            id: centralArea
            anchors.centerIn: parent
            width: 700
            height: 500

            // logo with glow effect
            Item {
                id: logoContainer
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                width: logoText.width
                height: logoText.height

                Text {
                    id: logoText
                    anchors.centerIn: parent
                    text: "SAADAT"
                    font.family: "Segoe UI, Arial, sans-serif"
                    font.pixelSize: 128
                    font.weight: Font.Bold
                    color: "#ecf0f1"

                    // Subtle scale pulse
                    SequentialAnimation {
                        running: true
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

                // Separate glow effect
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

                    // Pulsing glow animation
                    SequentialAnimation {
                        running: true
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

                    // Color breathing animation
                    SequentialAnimation {
                        running: true
                        loops: Animation.Infinite

                        PropertyAnimation {
                            target: glowEffect
                            property: "color"
                            from: "#3498db"
                            to: "#e74c3c"
                            duration: 3000
                            easing.type: Easing.InOutQuad
                        }

                        PropertyAnimation {
                            target: glowEffect
                            property: "color"
                            from: "#e74c3c"
                            to: "#2ecc71"
                            duration: 3000
                            easing.type: Easing.InOutQuad
                        }

                        PropertyAnimation {
                            target: glowEffect
                            property: "color"
                            from: "#2ecc71"
                            to: "#3498db"
                            duration: 3000
                            easing.type: Easing.InOutQuad
                        }
                    }
                }
            }

            // Status text
            Text {
                id: statusText
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: logoContainer.bottom
                anchors.topMargin: 30
                text: "Preparing your experience…"
                font.family: "Arial"
                font.pixelSize: 28
                color: "#bdc3c7"
            }
        }

    }
}

