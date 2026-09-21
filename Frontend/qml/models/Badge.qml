import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/extra"
import "qrc:/qml/style"

Label {
    text: "10"
    height: parent.height / 2
    width: parent.width / 4
    font {
        pixelSize: 20
        bold: true
        family: QConst.T_FONT_DEFAULT
    }
    anchors.verticalCenter: parent.verticalCenter
 //   antialiasing: true
    wrapMode: Text.WordWrap
    horizontalAlignment: Text.AlignHCenter
    verticalAlignment: Text.AlignVCenter
    onTextChanged: color = "transparent"
    property color backgoundColor: Colors.theme.foreground
    property color textColor: Colors.white
    color: textColor

    background: Rectangle {
        color: backgoundColor
        radius: 5
     //   antialiasing: true
    }
//    layer.enabled: true
//    layer.effect: QElevationEffect {
//        elevation: 20
//    }

    Behavior on color {
        SequentialAnimation {
            ColorAnimation {
                to: "transparent"
                duration: 500
            }
            ColorAnimation {
                to: textColor
                duration: 500
            }
        }
    }
}
