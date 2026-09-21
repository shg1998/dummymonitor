import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Templates 2.15 as T
import "qrc:/qml/style"
import "qrc:/qml/extra"

T.CheckBox {
    id: root
    text: qsTr("CheckBox")+ mytrans.emptyString
    checkable: true
    checked: false
    //antialiasing: true
    implicitHeight: 35
    implicitWidth: 35
    spacing: 10

    font {
        pixelSize: 20
        bold: true
        family: "Ubuntu Condensed"
        capitalization: Font.Capitalize
    }
    indicator: Rectangle {
        implicitWidth: parent.implicitWidth
        implicitHeight: parent.implicitHeight
        anchors.margins: 10
        x: parent.leftPadding
        y: parent.height / 2 - height / 2
        radius: 8
        //antialiasing: true
//        layer.enabled: true
//        layer.effect: QElevationEffect {
//            elevation: 1
//        }
        color: Color.theme.action
        Rectangle {
            anchors.fill: parent
            anchors.centerIn: parent
            anchors.margins: 5
            radius: 5
            color: parent.parent.checked ? Color.theme.primary : Color.theme.action
            visible: parent.parent.checked
            //antialiasing: true
            scale: parent.parent.checked ? 1 : 0
            Behavior on scale {
                ScaleAnimator {
                    duration: 150
                    easing.type: Easing.InOutElastic
                    easing.amplitude: 6.0
                    easing.period: 3
                }
            }
        }
    }

    contentItem: Text {
        text: parent.text
        font: parent.font
        opacity: enabled ? 1.0 : 0.3
        color: parent.checked ? Color.white : Color.light
        verticalAlignment: Text.AlignVCenter
        leftPadding: parent.indicator.width + parent.spacing
        ColorAnimation on color {
            duration: 100
        }
    }
}
