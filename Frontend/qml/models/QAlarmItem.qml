import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/models"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"

    QIconLabel {
        id: _icon
        visible: !root.enabled
        enabled: !root.enabled
        icon.icon.name: "/alarm/alarm-off"
        icon.display: AbstractButton.IconOnly
        icon.icon.color: "red"
        anchors.bottom: root.iconBottom ? parent.bottom : undefined
        anchors.left: parent.left
        iconSize: root.iconSize
        padding: 5
        anchors.bottomMargin: 5
        elevationEffect: false
    }

