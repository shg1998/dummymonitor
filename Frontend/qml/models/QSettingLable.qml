import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/style"

Text {
    property string format: " %1 :"
    property string subTitleFormat: "%1"
    property string subTitleText: ""
    property bool autoFormat: false
    text: qsTr("custom text")+ mytrans.emptyString
    color: Colors.white
    font.bold: true
    font.family: "Ubuntu Condensed"
    font.pixelSize: 20
  //  antialiasing: true
    font.capitalization: autoFormat ? Font.Capitalize : Font.MixedCase
    Component.onCompleted: text = format.arg(text)

    Label {
        enabled: subTitleText.length > 0
        visible: enabled
        font.pixelSize: parent.font.pixelSize * 0.7
        color: Colors.white
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        anchors.bottomMargin: -25
        anchors.leftMargin: 2
        padding: 3
        font.bold: true
        font.family: "Ubuntu Condensed"
     //   antialiasing: true
        background: Rectangle {
            radius: 4
            color: Qt.lighter(Colors.theme.background, 1.3)
        }
        text: subTitleFormat.arg(parent.subTitleText)
    }
}
