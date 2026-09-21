import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQml 2.15


Popup {
    id: popup
    signal outsideParentClicked
    enabled: parent.visible
    onEnabledChanged: {
        if (enabled) {
            open()
        }
    }
    background: Rectangle {
        color: "transparent"
        width: 0
        height: 0
        x: 0
        y: 0
    }
    closePolicy: Popup.CloseOnPressOutsideParent
    onClosed: {
        parent.visible = false
        parent.enabled = false
        outsideParentClicked()
    }
    onOpened: {
        parent.visible = true
        parent.enabled = true
    }
    Component.onCompleted: {
        parent.visible = true
        parent.enabled = true
        outsideParentClicked.connect(close)
    }


}
