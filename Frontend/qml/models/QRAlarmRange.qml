import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"

RowLayout {
    id: root

    property real from: -50
    property real to: 300
    property real stepSize: 5
    property alias highValue: sliderID1.value
    property int unit: 0
    property string highLabel: ""
    property string highSubText: ""
    width: parent.width
    height: parent.height
    spacing: 0

    signal accepted

    Row {
        spacing: 20
        height: parent.height
        Rectangle {
            id: hightID
            width: 60
            height: parent.height
            opacity: enabled ? 1 : 0.3
            color: Colors.theme.action
            radius: 7
            border.width: 2
            border.color: sliderID1.pressed ? Colors.theme.primary : "transparent"
          //  antialiasing: true
//            layer.enabled: true
//            layer.effect: QElevationEffect {
//                elevation: 2
//            }
            TapHandler {

                onEnabledChanged: hightID.enabled = enabled
                onTapped: toolTipID1.visible = true
            }

            QText {
                font.pixelSize: 30
                anchors.centerIn: parent
                text: sliderID1.value
            }

            ToolTip {
                id: toolTipID1
                implicitWidth: parent.width * 4.3 + leftPadding + rightPadding
                implicitHeight: parent.height * 1.5 + topPadding + bottomPadding
                x: parent ? Math.round((parent.width - implicitWidth) / 2) : 0
                y: parent.height + 15
                z: 999
                radius: 15
                color: Colors.theme.action
                textColor: "white"
                margins: 10
                padding: 10
                delay: 80
                Component.onCompleted: closed.connect(root.accepted)

                Behavior on width {
                    NumberAnimation {
                        duration: 50
                        easing.type: Easing.InOutExpo
                    }
                }

                enter: Transition {
                    NumberAnimation {
                        property: "opacity"
                        from: 0
                        to: 1
                        duration: 50
                        easing.type: Easing.InOutCubic
                    }

                    NumberAnimation {
                        property: "scale"
                        from: 0
                        to: 1
                        duration: 50
                        easing.type: Easing.InOutCubic
                    }
                }

                exit: Transition {
                    NumberAnimation {
                        property: "opacity"
                        from: 1
                        to: 0
                        duration: 50
                        easing.type: Easing.InOutCubic
                    }

                    NumberAnimation {
                        property: "scale"
                        from: 1
                        to: 0
                        duration: 50
                        easing.type: Easing.InOutCubic
                    }
                }

                background: Rectangle {
                    color: "transparent"
                    anchors.fill: parent
                 //   antialiasing: true
                    radius: toolTipID1.radius
                  //  layer.enabled: true

                    Rectangle {
                        anchors.fill: parent
                        color: toolTipID1.color
                     //   antialiasing: true
                        radius: hightID.radius
                        z: 999

                        Rectangle {
                            radius: toolTipID1.radius / 2
                            color: toolTipID1.color
                            width: parent.width * 0.16
                            height: parent.width * 0.16
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.top: parent.top
                            rotation: 45
                            anchors.topMargin: -10
                         //   antialiasing: true
                        }
                    }

//                    layer.effect: QElevationEffect {
//                        elevation: 40
//                    }
                }

                contentItem: RowLayout {
                    QIconButton {
                        id: leftBtnID
                        Layout.minimumWidth: 50
                        Layout.preferredWidth: 30
                        Layout.maximumWidth: 40
                        Layout.minimumHeight: 45
                        radius: 5
                        icon.name: "caret-left"
                        icon.width: Math.round(height * 0.95)
                        icon.height: Math.round(height * 0.95)
                        icon.color: Colors.dark
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            sliderID1.decrease()
                        }
                    }

                    Slider {
                        id: sliderID1
                        from: root.from
                        to: root.to
                        stepSize: root.stepSize
                        live: true
                        Layout.minimumWidth: 50
                        Layout.preferredWidth: 170
                        Layout.maximumWidth: 170
                        Layout.minimumHeight: 55

                        onPressedChanged: {
                            if (!pressed)
                                highValue = value
                        }
                    }

                    QIconButton {
                        id: rightBtnID
                        Layout.minimumWidth: 50
                        Layout.preferredWidth: 30
                        Layout.maximumWidth: 40
                        Layout.minimumHeight: 45
                        radius: 5
                        icon.width: Math.round(height * 0.95)
                        icon.height: Math.round(height * 0.95)
                        icon.name: "caret-right"
                        icon.color: Colors.dark
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            sliderID1.increase()
                        }
                    }
                }
            }

            Behavior on border.color {
                ColorAnimation {
                    duration: 100
                    easing.type: Easing.InCirc
                }
            }
        }
    }
}
