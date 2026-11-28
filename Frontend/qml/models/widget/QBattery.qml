import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import Bedside.Io.Extra 1.15
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"

Rectangle {

    width: parent.width
    height: 120
    radius: 15
    color: Colors.theme.background
  //  antialiasing: true
  //  layer.enabled: true
    property int batteryValue: 100 // -2 -> no battry
    // low battery: flag from Peripheral (voltage <= 10.36 V) or under 15 % (15 % == 10.36 V)
    property bool batteryLow: false
    readonly property bool isLow: batteryLow || batteryValue < 15
    property int batteryStatus:
        batteryValue == 100
            ? Enumerations.BATTERY_FULL
            : isLow
                ? Enumerations.BATTERY_LOW
                : Enumerations.BATTERY_NORMAL

//    layer.effect: QElevationEffect {
//        elevation: 15
//    }
    Behavior on color {
        ColorAnimation {
            easing.type: Easing.InQuint
            duration: 200
        }
    }
    QText {
        text: batteryValue < 0 ? "--" : qsTr("%1%".arg(batteryValue))
        anchors.right: parent.right
        //        anchors.bottom: parent.bottom
        anchors.verticalCenter: parent.verticalCenter
        anchors.rightMargin: 20
        //        anchors.bottomMargin: 25
        font.pixelSize: 45
    }
    QText {
        text: qsTr("Battery Status") + " : %1".arg(QConverter.battetyToString(batteryStatus))
        anchors.horizontalCenter: parent.horizontalCenter
        font.pixelSize: 15
        anchors.top: parent.top
        anchors.topMargin: 10
    }
    Rectangle {
        radius: 15
        width: parent.width * 0.45
        height: parent.height * 0.7
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        anchors.margins: 5
        //antialiasing: true
        color: Colors.theme.foreground
        clip: true
//        layer.enabled: true
//        layer.effect: QElevationEffect {
//            elevation: 5
//        }

        Rectangle {
            width: parent.width
            anchors.margins: 5
            height: Math.max(0, parent.height * (Math.max(0, batteryValue) / 100) - anchors.margins * 2)
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            radius: 15
            //antialiasing: true
            color: parent.parent.isLow ? Colors.danger
                                       : (batteryValue > 75 ? Colors.success : Colors.white)
            function calHeight() {
                height = Math.max(0, parent.height * (Math.max(0, batteryValue) / 100) - anchors.margins)
            }
            Component.onCompleted: batteryValueChanged.connect(calHeight)
        }
    }
    Connections {
        target: dsDevice

        function onStatusBatteryChanged(value, ac) {
            batteryValue = value

        }

        function onStatusLowBatteryChanged(low) {
            batteryLow = low
        }
    }

}
