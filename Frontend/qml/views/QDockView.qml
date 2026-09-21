import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/style"
import "qrc:/qml/extra"
import "qrc:/qml/layout"
import "qrc:/qml/models"
import "qrc:/setting"
import "qrc:/qml/datamodel"

Pane {
    id: root
    width: parent.width * 0.992
    height: parent.height * 0.9
    spacing: 0
    padding: 5
    anchors {
        bottom: parent.bottom
        horizontalCenter: parent.horizontalCenter
        bottomMargin: 5
    }
    //antialiasing: true
    enabled: visible
    state: QDeviceProperty.dockState

    property var items: []
    property color backgroundColor: Colors.theme.foreground
    property int radius: 15
    property var emptyItem: Item {}
    property bool menuButtonsReady: false

    // Cached functions to avoid repeated calculations
    readonly property var stateToBool: function(state) {
        return state === QConst.MENU_STATE_OPEN
    }

    readonly property var boolToState: function(checked) {
        return checked ? QConst.MENU_STATE_OPEN : QConst.MENU_STATE_CLOSE
    }

    MenuButtons {
        id: itemsID
    }


    ButtonGroup {
        id: groupBtnID
        onCheckedButtonChanged: QDeviceProperty.checkedButton = checkedButton
    }

    background: Rectangle {
        color: Colors.theme.foreground
        anchors.fill: parent
        radius: parent.radius
        //antialiasing: true
        //        layer.enabled: true
        //        layer.effect: QElevationEffect {
        //            elevation: 70
        //        }
    }

    QGridLayout {
        id: gridLayoutID
        anchors {
            fill: parent
            leftMargin: 5
            topMargin: 5
        }
        rows: 1000
        columns: 1000
        columnSpacing: 0
        rowSpacing: 0

        // Main Menu Button
        DockButton {
            id: menuBtnID
            Layout.preferredWidth: parent.prefWidth(this)
            Layout.preferredHeight: parent.prefHeight(this)
            Layout.rowSpan: 1000
            Layout.columnSpan: 60
            visible: true
            checkable: true
            ButtonGroup.group: groupBtnID
            defaultColor: Colors.theme.background
            icon.name: "main"
            text: qsTr("Main Menu")+ mytrans.emptyString
            onCheckedChanged: QDeviceProperty.menuState = root.boolToState(checked)
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                GeneralSetting.menu.isMainMenu = true
                GeneralSetting.menu.buttons = GeneralSetting.mainMenuBtn.children
                GeneralSetting.menu.name = "Main Menu"
                GeneralSetting.menu.icon = "main"
            }
            Connections {
                target: QDeviceProperty
                function onMenuStateChanged() {
                    if (menuBtnID.checked) {
                        menuBtnID.checked = root.stateToBool(QDeviceProperty.menuState)
                    }
                }
            }
        }

        // Shortcut Items using Repeater for better performance
        Repeater {
            id: shortcutRepeater
            model: 14
            delegate: Rectangle {
                id: shortcutRect
                readonly property int shortcutIndex: index
                readonly property int itemIndex: QDeviceProperty.shortcutKeys[index] || 0
                readonly property bool isSpecial: index === 11

                radius: 10
                color: isSpecial ? Qt.darker(root.backgroundColor, 1.8) : Qt.darker(root.backgroundColor, 1.1)
                //antialiasing: true
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 1000
                Layout.columnSpan: 60

                // Use Loader for better memory management
                Loader {
                    anchors.fill: parent
                    sourceComponent: itemIndex < itemsID.children.length ? itemComponent : null

                    property int targetIndex: shortcutRect.itemIndex

                    Component {
                        id: itemComponent
                        Item {
                            children: [itemsID.children[parent.targetIndex] || root.emptyItem]
                        }
                    }
                }
            }
        }

        // Fixed, rightmost button: cycles through all pages circularly
        DockButton {
            id: pageSwitchBtn
            Layout.preferredWidth: parent.prefWidth(this)
            Layout.preferredHeight: parent.prefHeight(this)
            Layout.rowSpan: 1000
            Layout.columnSpan: 60
            visible: true
            checkable: false
            enabled: !pageSwitchStartupTimer.running
            opacity: enabled ? 1 : 0.5
            defaultColor: Colors.theme.background
            icon.name: "small-right"
            property int pageCount: 4
            text: qsTr("Page")+ mytrans.emptyString + " " + (QDeviceProperty.currentPage + 1) + "/" + pageCount
            onClicked: {
                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                QDeviceProperty.currentPage = (QDeviceProperty.currentPage + 1) % pageCount
                SettingsManager.setValue("page/currentPage",QDeviceProperty.currentPage,"Page")
            }

            // تمام صفحات نیاز به حدود 30 ثانیه دارند تا لود شوند؛ در این بازه دکمه غیرفعال است
            Timer {
                id: pageSwitchStartupTimer
                interval: 30000
                running: true
                repeat: false
            }
        }
    }

    Component.onCompleted: {
        BaseSize.dockView.position.x = x
        BaseSize.dockView.position.y = y
        QDeviceProperty.dockState = Enumerations.DOCK_STATE_SHOW
        QDeviceProperty.menuState = QConst.MENU_STATE_CLOSE
        QDeviceProperty.dockBtnSize = 15
        menuButtonsReady = true
    }

    Connections {
        target: QDeviceProperty

        function onMenuStateChanged() {
            QDeviceProperty.menuOpened = root.stateToBool(QDeviceProperty.menuState)
        }

        function onChangeShortcutChanged() {
            if (QDeviceProperty.changeShortcut) {
                // Swap items 0 and 13
                const temp = QDeviceProperty.shortcutKeys[0]
                QDeviceProperty.shortcutKeys[0] = QDeviceProperty.shortcutKeys[13]
                QDeviceProperty.shortcutKeys[13] = temp
            }

            // Force update of the repeater
            shortcutRepeater.model = 0
            shortcutRepeater.model = 14
        }
    }
}
