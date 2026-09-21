import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

StackLayout {
    id: stackViews
    property var tabItems: []
    anchors.fill: parent
    anchors.margins: 10
    //antialiasing: true
    opacity: 1

    VisualItemModel {
        id: views
        children: tabItems
    }

    Repeater {
        model: views
    }
}
