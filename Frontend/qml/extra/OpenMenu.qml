import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/setting"
import "qrc:/qml/views"

Item {
    property QtObject setting: GeneralSetting.menu
    property bool longPressedMode: false
    property bool init: false
    QAuth{
        id: modal
        visible: false
        onAccepted: {
            if (pass === "1") {
                pass = ""
                openMenu();
            }else{
                reject()
            }
        }
        onRejected: {
            pass = "";

            GeneralSetting.menu.name = ""

            var p = parent
            while (p && !p.hasOwnProperty("checked")) {
                p = p.parent
            }
            if (p && p.checked !== undefined) {
                // برای غیرفعال‌کردن گروه موقتی (اگر داخل ButtonGroup است)
              //  const oldGroup = p.ButtonGroup.group
              //  p.ButtonGroup.group = null
                p.checked = false
              //  p.ButtonGroup.group = GeneralSetting.menu.name !== ""?oldGroup:null
            }

        }
    }
    function changemenu() {
        if (setting.name !== GeneralSetting.menu.name) {
            if (setting.isRoleAdmin) {
                modal.visible = true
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

    Component.onCompleted: {
        if (parent.text) {
            parent.text = setting.name
        }
        if (parent.icon) {
            parent.icon.name = setting.icon
        }
        if (longPressedMode) {
            parent.pressAndHold.connect(changemenu)
        } else {
            parent.clicked.connect(changemenu)
        }
    }
}
