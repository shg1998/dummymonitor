import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import Bedside.Io.Extra 1.15
import "qrc:/qml/style"
import "qrc:/qml/extra"
import "qrc:/qml/models"

Rectangle {
    id: mainRect
    width: parent.width
    height: 80
    radius: 15

    property string ip: ""
    property string ipCentral: ""

    color: mirrorbutton.checked ? Colors.theme.primary : Colors.theme.background
    //antialiasing: true
    border.color: "transparent"
    border.width: 3

    function loadNetworkSettings() {
        ip = SettingsManager.getValue("Network/ip", "", Enumerations.QSETTING_TYPE_STRING, "NETWORK")
        ipCentral = SettingsManager.getValue("Network/ipCentral", "", Enumerations.QSETTING_TYPE_STRING, "NETWORK")
       // console.log("✅ Loaded - IP:", ip, "| Central IP:", ipCentral)
    }


    Component.onCompleted: {
        loadNetworkSettings()
    }

    onVisibleChanged: {
        if (visible) {
            loadNetworkSettings()
        }
    }


    MouseArea {
        id: mirrorbutton
        anchors.fill: parent
        z: 2
        property bool checked: false
        property bool wating: false
        onClicked: {

            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            checked = !checked
            wating = true
            stateMode.mode = qsTr("Waiting")+ mytrans.emptyString
            delayTimer.start() // Start the timer
            mirrorbutton.enabled = false
        }

        Timer {
            id: delayTimer
            interval: Constants.interval.btnCentral
            repeat: false
            onTriggered: {
                mirrorbutton.wating = false
                mirrorbutton.enabled = true
                if (mirrorbutton.checked)
                    stateMode.mode = qsTr("ON")+ mytrans.emptyString
                else
                    stateMode.mode = qsTr("OFF")+ mytrans.emptyString
            }
        }

        onCheckedChanged: {
            if(!checked){
                dsNetwork.networkSetting.ip = "";
                dsNetwork.networkSetting.ipCentral =  "";
            }else {
                dsNetwork.networkSetting.ipCentral =  ipCentral;
            }
            dsNetwork.networkSetting.isCentral = checked
            dsNetwork.emit_networkSetting()
        }
    }

    Behavior on color {
        ColorAnimation {
            easing.type: Easing.InQuad
            duration: 100
        }
    }
    //    layer.enabled: true
    //    layer.effect: QElevationEffect {
    //        elevation: 15
    //    }
    QIconLabel {
        id: icon
        color: "transparent"
        icon.display: AbstractButton.IconOnly
        icon.icon.color: mirrorbutton.checked ? Colors.dark : "white"
        width: actionBar.buttonWidth
        height: actionBar.buttonHeight
        iconSize: 40
        elevationEffect: false
        icon.icon.name: "central"
        anchors.verticalCenter: parent.verticalCenter
        anchors.left: parent.left
    }

    Row {
        height: parent.height
        anchors.left: icon.right
        anchors.leftMargin: -10
        anchors.verticalCenter: parent.verticalCenter

        Column {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 5
            QText {
                id: stateMode
                font.pixelSize: 18
                color: mirrorbutton.checked ? Colors.dark : "white"
                property string mode: qsTr("OFF")+ mytrans.emptyString
                text: qsTr("Central View") + mytrans.emptyString +  qsTr(" : %1".arg(mode))
            }
            Column {
                opacity: mirrorbutton.checked ? 1 : 0
                Behavior on opacity {
                    OpacityAnimator {
                        duration: 200
                    }
                }
                QText {
                    font.pixelSize: 14
                    enabled: mirrorbutton.checked
                    visible: mirrorbutton.checked
                    font.bold: true
                    color: Colors.dark
                    text:qsTr("Central IP")+ mytrans.emptyString + qsTr(" : %1".arg(
                             mainRect.ipCentral))
                }
                QText {
                    font.pixelSize: 14
                    enabled: mirrorbutton.checked
                    visible: mirrorbutton.checked
                    font.bold: true
                    color: Colors.dark
                    text: qsTr("Device IP")+ mytrans.emptyString +  qsTr(" : %1".arg(mainRect.ip))
                }
            }
        }
    }
}
