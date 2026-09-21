import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

Item {
    id: root
    property string label: qsTr("Option")+ mytrans.emptyString
    property variant items: [qsTr("first")+ mytrans.emptyString, qsTr("second")+ mytrans.emptyString, qsTr("thrid")+ mytrans.emptyString]
    property int currentSelection: 0
    property int buttonWidth: height * 0.85
    property int buttonHeight: height * 0.85
    property int fontSize: height * 0.4
    signal selectionChanged(variant selection)
    signal clicked
    implicitWidth: 100 + items[currentSelection].length * 2
    implicitHeight: 55
  //  antialiasing: true

    property int radius: 10

    Rectangle {
        anchors.fill: parent
        color: Colors.theme.background
        radius: parent.radius
      //  antialiasing: true
        QText {
            id: _text
            text: qsTr(root.items[root.currentSelection])
            width: parent.width * 0.7
            verticalAlignment: Text.AlignVCenter
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.leftMargin: 5
            elide: Text.ElideLeft
            font.pixelSize: root.fontSize
            font.capitalization: Font.Capitalize
        }
        QIconButton {
            width: root.buttonWidth
            height: root.buttonHeight
            icon.name: "caret-right"
            icon.color: Colors.theme.dark
            radius: 10
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.margins: 5

            background: Rectangle {
            //    antialiasing: true
                radius: parent.radius - 5
                color: parent.down
                       || parent.checked ? Colors.theme.secondary : parent.defaultColor
                Behavior on color {
                    ColorAnimation {
                        duration: 100
                    }
                }
            }
//            layer.enabled: true
//            layer.effect: QElevationEffect {
//                elevation: 5
//            }
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                root.currentSelection = (root.currentSelection + 1) % items.length
                selectionChanged(root.items[root.currentSelection])
            }
        }
    }
}
