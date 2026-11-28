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
    id: passwordDialog
    title: qsTr("Login")+ mytrans.emptyString
    modal: true
    standardButtons: Dialog.Ok | Dialog.Cancel
    anchors.centerIn: Overlay.overlay
    width: 350
    height: 320

    property alias pass: passwordField.text

    header: RShape {
        color: Colors.theme.primary
        height: 50
        width: parent.width
        tlRadius: 10
        trRadius: 10
        brRadius: 0
        blRadius: 0

        QText {
            text: qsTr("Login")+ mytrans.emptyString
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

        color: Colors.theme.foreground
    }

    contentItem: Column {
        spacing: 15
        padding: 10
        width: parent.width
        anchors.horizontalCenter: parent.horizontalCenter

        QText {
            text: qsTr("Authentication")+ mytrans.emptyString
            font.pixelSize: 18
            anchors.horizontalCenter: parent.horizontalCenter
        }

        TextField {
            id: passwordField
            width: 200
            echoMode: TextInput.Password
            placeholderText: qsTr("Password")+ mytrans.emptyString
            activeFocusOnTab: true
            inputMethodHints: Qt.ImhFormattedNumbersOnly
            anchors.horizontalCenter: parent.horizontalCenter
            Keys.onReturnPressed: {
                passwordDialog.accept()
            }
        }

        CheckBox {
            text: qsTr("show")+ mytrans.emptyString
            anchors.left: passwordField.left
            activeFocusOnTab: true
            font.pixelSize: 15
            onCheckedChanged: passwordField.echoMode = checked ? TextInput.Normal : TextInput.Password
        }
    }

    footer: RShape {
        color: Colors.theme.foreground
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

                    passwordDialog.reject()
                }
            }
            Button {
                text: qsTr("Ok")+ mytrans.emptyString
                onClicked: passwordDialog.accept()
            }
        }
    }

}
