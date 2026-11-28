import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/layout"
import "qrc:/qml/datamodel"
import "qrc:/qml/models"

QGridLayoutMenu {
    id: root
    width: parent.width
    height: parent.height
    rows: 100
    columns: 100
    columnSpacing: 10
    rowSpacing: 10
    rowSpan: rows / 3.5

    ButtonGroup {
        id: groupBtnID
        onCheckedButtonChanged: QDeviceProperty.checkedButton = checkedButton
    }

    property var items: MenuButtons {}

    function clone(obj) { //TODO improve this section
        if (null === obj || "object" != typeof obj)
            return obj
        const copy = []
        for (const attr in obj) {
            copy[attr] = obj[attr]
        }
        return copy
    }

    Repeater {
        model: clone(root.items.children).slice(18, root.items.children.length)
        MenuItemLayout {
            children: [modelData]
        }
    }

    // empty cells to fill the page (6 x 3 = 18 cells)
    Repeater {
        model: Math.max(0, 18 - (root.items.children.length - 18))

        MenuItemLayout {
            color: "transparent"
        }
    }
}
