import QtQuick 2.15
import QtQuick.Templates 2.15 as T
import "qrc:/qml/style"

T.TabButton {
    id: root
    text: qsTr("TabButton")+ mytrans.emptyString
    font.bold: true
    font.pixelSize: 24
    font.family: "Ubuntu Condensed"
    anchors.verticalCenter: parent.verticalCenter
    checked: false
    checkable: true
    height: parent.height * 0.9
    //antialiasing: true

    // Custom properties
    property int radius: 12
    property color selectColor: Colors.theme.secondary
    property color defaultColor: Qt.darker(Colors.theme.foreground, 1.1)
    property color textSelectColor: Colors.dark
    property color textDefaultColor: Colors.white

    Rectangle {
        id: backgroundRect
        anchors.fill: parent
        radius: root.radius
        //antialiasing: true
        color: root.checked ? root.selectColor : root.defaultColor
        scale: root.checked ? 1.0 : 0.95

//        Behavior on color {
//            ColorAnimation {
//                duration: 200
//                easing.type: Easing.InOutQuad
//            }
//        }

//        Behavior on scale {
//            NumberAnimation {
//                duration: 200
//                easing.type: Easing.InOutQuad
//            }
//        }

        Text {
            id: tabText
            anchors.centerIn: parent
            text: root.text
            font: root.font
            color: root.checked ? root.textSelectColor : root.textDefaultColor
            //antialiasing: true
            scale: root.checked ? 1.0 : 0.95

//            Behavior on color {
//                ColorAnimation {
//                    duration: 200
//                    easing.type: Easing.InOutQuad
//                }
//            }

//            Behavior on scale {
//                NumberAnimation {
//                    duration: 200
//                    easing.type: Easing.InOutQuad
//                }
//            }
        }

//        MouseArea {
//            anchors.fill: parent
//            onClicked: {

//                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

//              //  root.checked = !root.checked
//            }
//        }
    }
}
