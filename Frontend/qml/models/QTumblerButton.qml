import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

Button {
    id: root
    property alias model: tumblerID.model
    property int currentIndex: 0
    property string label: "%1"
    property alias tumbler: tumblerID
    property alias popup: popupID
    property int tumblerFontSize: 35
    property var previousValue
    signal closed
    signal valueAccepted(var value)
    defaultColor: Colors.theme.action //Colors.theme.background
    textColor: Colors.white
    text: label.arg(root.model[currentIndex])
    onClicked: {

        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

        popupID.open()
    }
    font.pixelSize: 30
    implicitHeight: 50
    implicitWidth: 90
    padding: 5
    function setCurrentIndex(newIndex) {
        tumbler.currentIndex = newIndex
    }

    QPopOver {
        id: popupID
        width: root.width * 2
        parent: root
        anchors.centerIn: root
        onOpened: root.previousValue = root.text
        padding: 0
        onClosed: {
            root.closed()
            if (root.previousValue !== root.text)
                valueAccepted(root.text)
        }
        enter: Transition {
            NumberAnimation {
                property: "height"
                to: popupID.contentHeight
                duration: 100
                easing: Easing.InCurve
            }
            NumberAnimation {
                property: "scale"
                to: 1.0
                duration: 100
                easing: Easing.InCurve
            }
        }

        exit: Transition {
            NumberAnimation {
                property: "height"
                to: 0.0
                duration: 100
                easing: Easing.OutCurve
            }
        }

        contentItem: Tumbler {
            id: tumblerID
            enabled: true
            wrap: true
            width: popupID.width
         //   antialiasing: true
            currentIndex: 0
            onCurrentIndexChanged: root.currentIndex = currentIndex
            model: [5, 10, 15, 20, 30, 40, 50]

            background: Rectangle {
                radius: 15
                color: Colors.theme.action //Colors.theme.background
                width: tumblerID.width
                height: tumblerID.enabled ? popupID.height : 0
              //  antialiasing: true
            }

            delegate: QText {
                text: modelData
                color: tumblerID.model.indexOf(
                           modelData) === tumblerID.currentIndex
                       && !tumblerID.moving ? Colors.dark : Colors.light
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                padding: 15
                z: 0
                font.pixelSize: tumblerFontSize
                scale: tumblerID.model.indexOf(
                           modelData) === tumblerID.currentIndex ? 1.1 : 0.7
                opacity: 1.0 - Math.abs(
                             Tumbler.displacement) / (tumblerID.visibleItemCount / 2)

                Behavior on scale {
                    ScaleAnimator {
                        duration: 20
                    }
                }
                Behavior on color {
                    ColorAnimation {
                        duration: 20
                    }
                }
                TapHandler {
                    target: parent
                    margin: 0
                    enabled: popupID.opened
                             && tumblerID.currentItem.text === parent.text
                    onSingleTapped: {
                        popupID.close()
                    }
                }
            }

            Rectangle {
                id: selectarea
                radius: 10
                y: tumblerID.height * 0.38
                width: tumblerID.width
                height: tumblerID.height * 0.25
                anchors.left: tumblerID.left
                anchors.right: tumblerID.right
                anchors.margins: 5
              //  antialiasing: true
                color: tumblerID.moving ? Color.theme.mute : Qt.lighter(
                                              Colors.theme.secondary, 1.1)
                scale: tumblerID.moving ? 0.8 : 1
                Behavior on scale {
                    ScaleAnimator {
                        target: tumblerID
                        duration: 20
                    }
                }
                Behavior on color {
                    ColorAnimation {
                        target: tumblerID
                        duration: 20
                    }
                }
            }
        }
    }
}
