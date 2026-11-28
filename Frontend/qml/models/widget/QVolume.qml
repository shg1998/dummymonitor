import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import QtQuick.Layouts 1.15

import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/setting"

Rectangle {
    width: 200
    height: 180
    radius: 15
    //antialiasing: true
    color: Colors.theme.background
    //    layer.enabled: true
    //    layer.effect: QElevationEffect {
    //        elevation: 15
    //    }
    Behavior on color {
        ColorAnimation {
            easing.type: Easing.InQuint
            duration: 200
        }
    }

    IconLabel {
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
            leftMargin: 10
            topMargin: 10
            rightMargin: 10
        }
        icon.width: parent.width * 0.2
        icon.height: parent.width * 0.2
        icon.name: control.value === 0 ? "volume-off" : "volume"
        icon.color: Colors.white
        //antialiasing: true
        text: qsTr("%1".arg(control.value))
        spacing: (parent.width * 0.38)
        color: Colors.white
        font {
            pixelSize: parent.width * 0.15
            bold: true
            family: "Ubuntu Condensed"
        }
    }

    Rectangle {
        width: parent.width
        height: parent.height * 0.28
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.leftMargin: 5
        anchors.rightMargin: 5
        anchors.bottomMargin: 5
        //antialiasing: true
        color: Colors.theme.foreground
        radius: 8
        RowLayout {
            anchors.fill: parent
            QText {
                font.pixelSize: parent.height * 0.37
                text: qsTr("Volume")+ mytrans.emptyString + " : "
                Layout.alignment: Qt.AlignLeft
            }
            Switch {
                id: volumeEnabled
                Layout.alignment: Qt.AlignRight
                height: 45
                checked: VolumeSetting.volumeStatus
                onClicked: VolumeSetting.setVolumeStatus(checked)
            }
        }
    }
    Slider {
        id: control
        width: parent.width

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.leftMargin: 10
        anchors.bottomMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        value: VolumeSetting.volume
        from: 0
        to: 10
        enabled: volumeEnabled.checked
        opacity: volumeEnabled.checked ? 1 : 0.5
        onValueChanged: VolumeSetting.setVolume(value)
    }
}
