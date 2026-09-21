import QtQuick 2.15
import "qrc:/qml/style"

MouseArea {
    id: mousearea
    anchors.fill: parent
    acceptedButtons: Qt.LeftButton | Qt.RightButton
    pressAndHoldInterval: Constants.interval.pressAndHold
    property bool longPressed: false
    onPressAndHold: longPressed = true
    onReleased: longPressed = false
}
