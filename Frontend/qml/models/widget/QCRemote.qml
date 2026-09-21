import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import "qrc:/qml/style"
import "qrc:/qml/extra"
import "qrc:/qml/models"

Rectangle {
    width: parent.width
    height: 80
    radius: 15
    color:  Colors.theme.background
    //antialiasing: true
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
    Row {
        //        anchors.fill: parent
        spacing: parent.width * 0.1
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        QIconButton {
            id: mirrorbutton
            icon.name: "mirror"
            checkable: true
            checked: false
            icon.width: parent.parent.width * 0.8
            icon.height: parent.parent.width * 0.8
            icon.color: Colors.white
            //antialiasing: true
            padding: 8
            spacing: (parent.parent.width * 0.4)
            defaultColor: Colors.theme.foreground
            pressedColor: Colors.theme.foreground
            elevationEffect: true

        }
        Column {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 5
            QText {
                font.pixelSize: 14
                property string mode: mirrorbutton.checked ? qsTr("ON")+ mytrans.emptyString : qsTr("OFF")+ mytrans.emptyString
                text: qsTr("Bed TO Bed")+ mytrans.emptyString +qsTr(" : %1".arg(mode))
            }
            QText {
                font.pixelSize: 12
                enabled: mirrorbutton.checked
                visible: mirrorbutton.checked
                text: qsTr("Remote IP")+ mytrans.emptyString +  qsTr(" : %1".arg(dsNetwork.networkSetting.ip))
            }
        }
    }
}
