pragma Singleton

import QtQuick 2.15
import "qrc:/qml/models"

QtObject {
    objectName: "VisualInstance"
    property var mainMenuBtn: VisualItemModel {
        QIconButton {
            icon.name: "poweroff"
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            defaultColor: "transparent"
            onClicked: {
                 dsDevice.requestPowerDialog()
            }
        }
    }

    property QtObject menu: QtObject {
        objectName: "Menu"
        property string icon: "main"
        property bool isMainMenu: true
        property bool opened: false
        property string name: ""
        property string currentTab: ""
        property int currentTabIndex: 0
        property var tabs: []
        property bool isRoleAdmin: false
        property bool showTab: tabs.length > 1 ? true : false
        onTabsChanged: showTab = tabs.length > 1 ? true : false
        property var model: VisualItemModel {}
        property var buttons: []
    }
}
