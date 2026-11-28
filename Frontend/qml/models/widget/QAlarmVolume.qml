import QSetting 1.0
import Bedside.Io.Extra 1.15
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
    height: 250
    radius: 15
    //antialiasing: true
    color: Colors.theme.background
    property var initialize

    property bool qrsStatus: VolumeSetting.qrsStatus
    property int  qrsVolume: VolumeSetting.qrsVolume
    property int  alarmVolume: VolumeSetting.alarmVolume
    //    layer.enabled: true
    //    layer.effect: QElevationEffect {
    //        elevation: 15
    //    }

    function init(){
        VolumeSetting.init()
    }

    Behavior on color {
        ColorAnimation {
            easing.type: Easing.InQuint
            duration: 200
        }
    }

    Column {
        spacing: 1
        topPadding: 5
        width: parent.width * 0.9
        anchors.horizontalCenter: parent.horizontalCenter
        height: parent.height
        Row {
            spacing: (width * 0.48) - children[1].width
            QSettingLable {
                text: qsTr("alarm volume")+ mytrans.emptyString
                font.capitalization: Font.Capitalize
                anchors.verticalCenter: parent.verticalCenter
            }
            QText {
                font.pixelSize: parent.width * 0.13
                text: qsTr("%1".arg(alarmVolumeID.value))
            }
        }
        Slider {
            id: alarmVolumeID
            width: parent.width
            height: parent.height * 0.2

            value: alarmVolume
            from: 0
            to: 10
            minimumValue: 1
            onValueChanged: {
                VolumeSetting.setAlarmVolume(value)
            }
        }

        Row {
            spacing: (width * 0.52) - children[1].width
            QSettingLable {
                text: qsTr("QRS Volume")+ mytrans.emptyString
                font.capitalization: Font.Capitalize
                anchors.verticalCenter: parent.verticalCenter
            }
            QText {
                font.pixelSize: parent.width * 0.13
                text: qsTr("%1".arg(qrsVolumeID.value))
            }
        }
        Slider {
            id: qrsVolumeID
            width: parent.width
            height: parent.height * 0.22
            value: qrsVolume
            from: 0
            to: 10
            enabled: qrsStatusID.checked
            opacity: qrsStatusID.checked ? 1 : 0.5
            onValueChanged: {
                VolumeSetting.setQrsVolume(value)
            }
        }
    }

    Rectangle {

        width: parent.width
        height: parent.height * 0.20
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
                font.pixelSize: 20
                text: qsTr("QRS")+ mytrans.emptyString + ": "
                Layout.alignment: Qt.AlignLeft
            }
            Switch {
                id: qrsStatusID
                Layout.alignment: Qt.AlignRight
                checked: qrsStatus
                height: 45
                onClicked:{
                    VolumeSetting.setQrsStatus(qrsStatusID.checked)
                }


            }
        }
    }
    // initialization is handled by VolumeSetting (setting/Volume.qml)
    initialize:Item {}

}
