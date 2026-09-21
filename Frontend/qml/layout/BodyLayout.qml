import QtQuick 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/style"

Rectangle {
    color: Colors.theme.foreground
    Layout.preferredWidth: parent.prefWidth(this)
    Layout.preferredHeight: parent.prefHeight(this)
  //  antialiasing: true
    Behavior on scale {
        NumberAnimation {
            duration: 100
            easing.type: Easing.InOutQuad
        }
    }
    Behavior on color {
        ColorAnimation {
            duration: 200
        }
    }
}
