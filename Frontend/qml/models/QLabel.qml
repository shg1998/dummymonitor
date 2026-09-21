import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/style"
import "qrc:/qml/extra"

Item {
    id: root
    width: labelID.implicitWidth + textID.implicitWidth + 15
    height: labelID.implicitHeight + 10
    property string label: "label"
    property string text: "value"

    property alias fontSize: fontSize.font.pixelSize
    property alias weight: fontSize.font.weight
    property color backgroundColor: Colors.theme.primary
    property real backgroundOpacity: 1

    Label {
        id: fontSize
        padding: 2
        text: "%1 : ".arg(qsTr(label))
        color: parent.color
      //  antialiasing: true
        font.pixelSize: 20
        font.capitalization: Font.AllUppercase
        background: Rectangle {
            opacity: root.backgroundOpacity
            color: backgroundColor
            radius: 5
         //   antialiasing: true
//            layer.enabled: true
//            layer.effect: QElevationEffect {
//                elevation: 5
//            }
        }
    }
    QText {
        id: textID
        font.letterSpacing: 0
        anchors.verticalCenter: labelID.verticalCenter
        font.pixelSize: labelID.font.pixelSize
        text: qsTr(root.text)
        anchors.left: labelID.right
        anchors.leftMargin: 5
    }
}
