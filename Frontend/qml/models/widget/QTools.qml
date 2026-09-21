import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"

Rectangle {
    id: root
    width: parent.width
    height: 150 / 2
    radius: 15
    color: Colors.theme.background
    //antialiasing: true
//    layer.enabled: true
//    layer.effect: QElevationEffect {
//        elevation: 15
//    }
    Column {
        anchors.centerIn: parent
        spacing: 10
        Row {
            spacing: 10
            QIconButton {
                checkable: true
                checked: false
                icon.name: "ethernet"
                width: root.width * 0.25
                height: root.width * 0.25
                defaultColor: Colors.theme.foreground
                onCheckedChanged: {
                    dsNetwork.networkSetting.enabel = checked
                    dsNetwork.emit_networkSetting()
                }
            }
            QIconButton {
                checkable: true
                checked: false
                icon.name: "lock"
                width: root.width * 0.25
                height: root.width * 0.25
                defaultColor: Colors.theme.foreground
            }
        }
        Row {
            spacing: 10
            QIconButton {
                checkable: true
                checked: false
                icon.name: "privacy"
                width: root.width * 0.25
                height: root.width * 0.25
                defaultColor: Colors.theme.foreground
            }
            QIconButton {
                checkable: true
                checked: false
                icon.name: checked ? "wifi" : "no-wifi"
                width: root.width * 0.25
                height: root.width * 0.25
                defaultColor: Colors.theme.foreground
                // onCheckedChanged: dsDevice.hardware.wifiState = checked
            }
        }
    }
}
