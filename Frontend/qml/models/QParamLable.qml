import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/style"

Label {
    property string largText: qsTr("ECG")+ mytrans.emptyString
    property string smallText: qsTr("bpm")+ mytrans.emptyString
    property real textScale: 0.66
    property color backgroundColor: "blue"
    anchors.left: parent.left
    anchors.top: parent.top
    anchors.margins: 6
    property bool elevationEffect: false
    color: Colors.theme.background
    width: parent.width * 0.23
    height: parent.height * 0.16
    text: qsTr(largText)
    padding: 5
    font.bold: true
    font.pixelSize: minimumPixelSize + Math.round(
                        Math.sqrt(parent.width * 0.25 + parent.height * 0.25))
    font.weight: Font.ExtraBold
    font.family: "Ubuntu Condensed"
    verticalAlignment: Text.AlignVCenter
  //  antialiasing: true
    property int radius: 5
    QText {
        color: parent.color
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 1
        anchors.rightMargin: 2
        text: qsTr(smallText)
        font.bold: true
        font.pixelSize: parent.font.pixelSize * textScale
    }
    background: Rectangle {
        anchors.margins: 2
        color: backgroundColor
        radius: parent.radius
     //   antialiasing: true
//        layer.enabled: elevationEffect
//        layer.effect: QElevationEffect {
//            elevation: elevationEffect ? 5 : 0
//        }
    }
}
