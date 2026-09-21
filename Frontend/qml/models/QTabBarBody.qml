import QtQuick 2.15
import  QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

StackLayout {
    id: tabarbod
    anchors.fill:parent
    currentIndex: tabBar.currentIndex

    VisualItemModel {
        id: views
    }

    Repeater {
        model: views
    }
}
