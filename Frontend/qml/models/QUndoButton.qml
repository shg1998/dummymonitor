import QtQuick 2.15
import "qrc:/qml/style"

QIconButton {
    id: undoID
    anchors.right: parent.right
    anchors.rightMargin: 5
    width: parent.height / 1.4
    height: parent.height / 1.4
    icon.width: Math.round(height * 0.6)
    icon.height: Math.round(height * 0.6)
    padding: 5
    icon.name: "undo"
    radius: 8
    defaultColor: Colors.theme.foreground
    anchors.verticalCenter: parent.verticalCenter
    function undo() {
        clicked()
    }
    property var value
    onClicked: {
         
        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

        try {
            if (value.length)
                parent.text = value
        } catch (Error) {
            //do some thing
        }
    }

    Connections {
        target: undoID.parent
        function onFocusChanged() {
            if (target.focus) {
                undoID.value = target.text
            }
        }
    }

    Component.onCompleted: parent.rightPadding = width + 5
}
