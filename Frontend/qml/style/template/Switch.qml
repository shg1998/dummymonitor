import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Templates 2.15 as T
import QtGraphicalEffects 1.15

import "qrc:/qml/style"
import "qrc:/qml/extra"

T.Switch {
    id: root
    property color checkedColor: Colors.theme.primary
    property color switchColor: Colors.theme.primary
    property color borderColor: Colors.theme.primary
    property color textColor: checked ? Colors.dark : Colors.white
    implicitWidth: 100
    implicitHeight: 50
    //antialiasing: true

    indicator:
        Rectangle {
        implicitWidth: root.width - 5
        implicitHeight: root.height - 5
        x: root.leftPadding
        y: root.height / 2 - height / 2
        radius: 10
        color: root.checked ? root.switchColor : Colors.theme.action
        border.color: root.checked ? root.switchColor : Colors.theme.action
        border.width: 2
        //antialiasing: true
        ColorAnimation on color {
            duration: 100
        }

        Text {
            visible: root.checked
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.leftMargin: 8
            font.bold: true
            font.pixelSize: 24
            text: qsTr("ON")+ mytrans.emptyString
            //antialiasing: true
            color: root.textColor
            font.family: "Ubuntu Condensed"
        }
        Text {
            visible: !root.checked
            anchors.verticalCenter: parent.verticalCenter
            anchors.right: parent.right
            anchors.rightMargin: 7
            font.bold: true
            font.pixelSize: 24
            text: qsTr("OFF")+ mytrans.emptyString
            font.family: "Ubuntu Condensed"
            //antialiasing: true
            color: root.textColor
        }

        Rectangle {
            x: root.checked ? (parent.width - width) : 0
            width: parent.implicitHeight
            height: parent.implicitHeight
            radius: 10
            color: Colors.theme.mute
            border.color: root.checked ? root.switchColor : Colors.theme.action
            border.width: 3
            //antialiasing: true
            ColorAnimation on color {
                duration: 150
            }
            Behavior on x {
                NumberAnimation {
                    easing.type: Easing.InQuart
                    duration: 150
                }
            }
//            layer.enabled: true
//            layer.effect: QElevationEffect {
//                elevation: 2
//            }

            // The lock is shown only while the switch is disabled. An Image and a ColorOverlay (shader effect) per
            // switch cost startup time (138 switches) and almost all of them are enabled, so it is created when needed.
            Loader {
                anchors.fill: parent
                active: !root.enabled

                sourceComponent: Item {
                    Image {
                        id: lockImage

                        anchors.centerIn: parent
                        width: parent.width * 0.55
                        height: width

                        source: "qrc:/icons/iconpack/scalable/lock.svg"
                        fillMode: Image.PreserveAspectFit
                        sourceSize: Qt.size(width, height)
                    }

                    ColorOverlay {
                        anchors.fill: lockImage
                        source: lockImage

                        color: root.checked
                               ? root.switchColor
                               : Colors.theme.action
                    }
                }
            }

        }
    }

}
