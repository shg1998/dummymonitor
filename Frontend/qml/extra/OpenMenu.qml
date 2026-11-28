import QtQuick 2.15
import "qrc:/setting"

Item {
    id: openMenuRoot
    property QtObject setting: GeneralSetting.menu
    property bool longPressedMode: false
    property bool init: false
    Loader {
        id: authLoader
        active: false
        onLoaded: {
            item.parent = openMenuRoot
            item.open()
        }
    }

    Connections {
        target: authLoader.item

        function onAccepted() {
            var pass = authLoader.item.pass
            authLoader.item.pass = ""
            if (pass === "1") {
                // normal login: no extra service tabs
                if (setting.exportUnlocked !== undefined)
                    setting.exportUnlocked = false
                openMenu();
            } else if (pass === "95739" && setting.exportUnlocked !== undefined) {
                // service login: the menu is the same plus the "Export" tab (Maintenance only)
                setting.exportUnlocked = true
                openMenu();
            } else {
                openMenuRoot.cancelAuth()
            }
        }

        function onRejected() {
            openMenuRoot.cancelAuth()
        }
    }

    function cancelAuth() {
        authLoader.item.pass = ""
        GeneralSetting.menu.name = ""

        var button = openMenuRoot.parent
        while (button && !button.hasOwnProperty("checked")) {
            button = button.parent
        }
        if (button)
            button.checked = false
    }

    function showAuth() {
        if (authLoader.item) {
            authLoader.item.open()
        } else if (!authLoader.active) {
            authLoader.setSource("qrc:/qml/views/QAuth.qml")
            authLoader.active = true
        }
    }
    function changemenu() {
        if (!setting)
            return          // the dock is shown before its settings are built
        if (setting.name !== GeneralSetting.menu.name) {
            if (setting.isRoleAdmin) {
                showAuth()
                return // از تابع خارج شود تا منو باز نشود
            }

            openMenu()
        }
    }
    function openMenu() {
        GeneralSetting.menu.opened = true
        GeneralSetting.menu.name = setting.name
        GeneralSetting.menu.tabs = setting.tabs
        GeneralSetting.menu.currentTabIndex = setting.currentTabIndex ? setting.currentTabIndex : 0
        GeneralSetting.menu.icon = setting.icon

        GeneralSetting.menu.model.children = setting.model.children ? setting.model.children : []
        GeneralSetting.menu.buttons = setting.buttons.children ? setting.buttons.children : []

        if (GeneralSetting.menu.isMainMenu)
            GeneralSetting.menu.isMainMenu = false

        if (!QDeviceProperty.menuOpened)
            QDeviceProperty.menuState = QConst.MENU_STATE_OPEN
    }

    // The name and icon of the button come from the setting. The dock's buttons get their setting later (the dock is
    // shown before the setting singletons are built), then the button takes them from here.
    function applyIdentity() {
        if (!setting || !parent)
            return
        if (parent.text) {
            parent.text = setting.name
        }
        if (parent.icon) {
            parent.icon.name = setting.icon
        }
    }

    onSettingChanged: applyIdentity()

    Component.onCompleted: {
        applyIdentity()
        if (longPressedMode) {
            parent.pressAndHold.connect(changemenu)
        } else {
            parent.clicked.connect(changemenu)
        }
    }
}
