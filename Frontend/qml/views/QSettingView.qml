import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/setting"

Loader {
    id: loader
    property int currentIndex: 0
    asynchronous: false
    active: true
    sourceComponent:
        StackLayout {
        id: root
        width: parent.width
        height: parent.height
        enabled: !GeneralSetting.menu.isMainMenu
        visible: !GeneralSetting.menu.isMainMenu
        currentIndex: loader.currentIndex
        property var items: GeneralSetting.menu.model.children

        VisualItemModel {
            id: views
            children: root.items
        }
        Repeater {
            model: views
        }
    }
}
