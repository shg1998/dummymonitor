import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/datamodel"
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/pages/layout"
import "qrc:/qml/style"

Dialog {
    id: powerOptionsPopup
    title: "Power Options"
    modal: true
    anchors.centerIn: Overlay.overlay
    width: 350
    height: 380

    header: RShape {
        color: Color.theme.primary
        height: 50
        width: parent.width
        tlRadius: 10
        trRadius: 10
        brRadius: 0
        blRadius: 0
        QText {
            text: qsTr("Power Options")+ mytrans.emptyString
            font.pixelSize: 22
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.leftMargin: 10
        }
    }

    background: Rectangle {
        width: parent.width
        height: parent.height
        radius: 10
        color: Color.theme.foreground
    }

    contentItem: Column {
        spacing: 15
        padding: 10
        width: parent.width
        anchors.horizontalCenter: parent.horizontalCenter

        QText {
            text: qsTr("Select an option")+ mytrans.emptyString
            font.pixelSize: 18
            anchors.horizontalCenter: parent.horizontalCenter
        }

        Button {
            text: qsTr("Reboot")+ mytrans.emptyString
            width: 200
            height: 50
            anchors.horizontalCenter: parent.horizontalCenter
            font.pixelSize: 18

            onClicked: {
                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                dsDevice.reboot()
                powerOptionsPopup.accept()
            }
        }

        Button {
            text: qsTr("Shutdown")+ mytrans.emptyString
            width: 200
            height: 50
            anchors.horizontalCenter: parent.horizontalCenter
            font.pixelSize: 18

            onClicked: {
                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                dsDevice.shutdown()
                powerOptionsPopup.accept()
            }
        }
    }

    footer: RShape {
        color: Color.theme.foreground
        implicitHeight: 50
        width: parent.width
        tlRadius: 0
        trRadius: 0
        brRadius: 10
        blRadius: 10

        Row {
            spacing: 10
            anchors.centerIn: parent

            Button {
                text: qsTr("Cancel")+ mytrans.emptyString
                onClicked: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    powerOptionsPopup.reject()
                }
            }
        }
    }
}
