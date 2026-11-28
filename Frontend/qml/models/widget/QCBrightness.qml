import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/setting"

Rectangle {
    width: 250
    height: 130
    radius: 15
    color: Colors.theme.background
    //antialiasing: true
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
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.topMargin: 1
        icon.name: "brightness"
        icon.width: parent.width * 0.25
        icon.height: parent.width * 0.25
        icon.color: Colors.white
        //antialiasing: true
        text: qsTr("%1".arg(control.value))
        color: Colors.white
        spacing: parent.width * 0.38
        font {
            pixelSize: 40
            bold: true
            family: "Ubuntu Condensed"
        }
    }
    Slider {
        id: control
        width: parent.width

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.leftMargin: 10
        //        anchors.bottomMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        //        anchors.bottom: parent.bottom
        from: BrightnessSetting.minLevel
        to: BrightnessSetting.maxLevel
        stepSize: 5
        snapMode: Slider.SnapAlways
        // the template slider is not live by default: value would only change on release,
        // and onMoved would keep sending the stale value
        live: true
        value: BrightnessSetting.level
        onMoved: BrightnessSetting.setLevel(control.value)
        // apply while dragging, write the setting once when the finger is lifted
        onPressedChanged: if (!pressed) BrightnessSetting.save()
    }
    Rectangle {
        width: parent.width
        height: parent.height * 0.25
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
           // anchors.margins: 5
            QText {
                Layout.alignment: Qt.AlignLeft
                font.pixelSize: 20
                text: qsTr("Night Mode") + mytrans.emptyString + " :"
            }
            Switch {
                Layout.alignment: Qt.AlignRight
                height: 45
                checked: BrightnessSetting.nightMode
                onClicked: BrightnessSetting.setNightMode(checked)
            }
        }
    }
}
