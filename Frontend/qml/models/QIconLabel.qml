import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import QtGraphicalEffects 1.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

Rectangle {
    property int padding: 10
    width: _icon.width + padding
    implicitHeight: 50
    color: "transparent"
    radius: 10
  //  antialiasing: true
    visible: enabled
    property alias icon: _icon
    property alias background: _background
    property int iconSize: 30
    property string text: qsTr("text")+ mytrans.emptyString
    property bool elevationEffect: true
    property int fontSize: 20

    Rectangle {
        id: _background
        anchors.fill: parent
        anchors.margins: 5
        color: parent.color
        radius: 12
      //  antialiasing: true
        Behavior on color {
            ColorAnimation {
                duration: 50
            }
        }
    }

    IconLabel {
        id: _icon
        anchors.left: parent.left
        anchors.leftMargin: parent.padding
        bottomPadding: parent.padding
        topPadding: parent.padding
        rightPadding: parent.padding
        text: parent.text
        color: "white"
        font.weight: Font.ExtraBold
        font.family: "Ubuntu Condensed"
        font.pixelSize: parent.fontSize
        display: AbstractButton.TextBesideIcon
        icon.name: "home"
        icon.width: parent.iconSize
        icon.height: parent.iconSize
        icon.color: "white"
        spacing: 5
        smooth: true
        anchors.verticalCenter: parent.verticalCenter
      //  antialiasing: true
    }

//    layer.enabled: elevationEffect
//    layer.effect: QElevationEffect {
//        elevation: elevationEffect ? 5 : 0
//    }
}
