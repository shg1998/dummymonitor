import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"

// Yes / Cancel confirmation, same look as "Confirm Clear All Tasks" of Record Setup
// usage: create with createObject(Overlay.overlay), handle onAccepted
Dialog {
    id: root
    property string text: ""
    property string acceptText: qsTr("Yes") + mytrans.emptyString    // name of action, e.g. "Standby"

    modal: true
    standardButtons: Dialog.NoButton
    anchors.centerIn: Overlay.overlay
    width: 450; height: 220

    header: RShape {
        color: Colors.theme.primary
        height: 50; width: parent.width
        tlRadius: 10; trRadius: 10; brRadius: 0; blRadius: 0

        QText {
            text: root.title
            font.pixelSize: 20
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left; anchors.leftMargin: 15
            color: "white"
        }
    }

    background: Rectangle {
        width: parent.width; height: parent.height
        radius: 10; color: Colors.theme.foreground
    }

    contentItem: Column {
        spacing: 20; padding: 20; width: parent.width
        QText {
            text: root.text
            font.pixelSize: 16
            wrapMode: Text.WordWrap
            width: parent.width - 30
            anchors.horizontalCenter: parent.horizontalCenter
        }
    }

    footer: RShape {
        color: Colors.theme.foreground
        implicitHeight: 60; width: parent.width
        tlRadius: 0; trRadius: 0; brRadius: 10; blRadius: 10

        Row {
            spacing: 15; anchors.centerIn: parent
            Button {
                text: qsTr("Cancel") + mytrans.emptyString
                onClicked: { dsDevice.playeSound(3); root.reject() }
            }
            Button {
                text: root.acceptText
                onClicked: { dsDevice.playeSound(3); root.accept() }
            }
        }
    }
}
