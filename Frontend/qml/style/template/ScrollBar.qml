import QtQuick 2.15
import QtQuick.Templates 2.15 as T
import "qrc:/qml/style"

T.ScrollBar {
    id: control
    size: 0.3
    position: 0.2
    active: true
    orientation: Qt.Vertical

    contentItem: Rectangle {
        implicitWidth: 15
        implicitHeight: 100
        radius: width / 2
        color: control.pressed ? Color.theme.secondary : Color.theme.background
        opacity: control.pressed ? 1 : 0.9
    }
}
