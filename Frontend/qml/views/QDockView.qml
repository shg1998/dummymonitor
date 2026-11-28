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
    // set by main.qml (binding to QPageView.pagesLoaded): the page switch button works when all pages are built
    property bool pagesReady: false

    // startup diagnostics (BEDUI_CENSUS / BEDUI_SAMPLE): how many QML objects the dock and every settings singleton
    // created, see startupobjects.h. main.qml emits censusRequested once everything is built.
    function runCensus() {
        dsDevice.startupCensus("dock buttons", [root])
        var singletons = []
        for (var i = 0; i < itemsID.children.length; ++i) {
            var setting = itemsID.children[i]._setting
            if (setting)
                singletons.push(setting)
        }
        dsDevice.startupCensusEach("settings singleton", singletons)
    }
    Connections {
        target: window
        function onCensusRequested() { root.runCensus() }
    }

    // quick keys count comes from Page Setup (default list may have less than 14 keys),
    // buttons (Main Menu + quick keys + Page switch) share the dock width
    readonly property int shortcutCount: QDeviceProperty.shortcutKeys ? QDeviceProperty.shortcutKeys.length : 0
    readonly property int buttonSpan: Math.floor(960 / (shortcutCount + 2))

    function rebuildShortcuts() {
        shortcutRepeater.model = 0
        shortcutRepeater.model = Qt.binding(function() { return root.shortcutCount })
    }

    // Cached functions to avoid repeated calculations
    readonly property var stateToBool: function(state) {
        return state === QConst.MENU_STATE_OPEN
    }

    readonly property var boolToState: function(checked) {
        return checked ? QConst.MENU_STATE_OPEN : QConst.MENU_STATE_CLOSE
    }

    // RESP and GAS are never active together: a shortcut to the inactive one shows the active one's button
    // (unless the active one already has its own shortcut)
    // (compared by settingKey, not by the singletons: asking for RespSetting / GasSetting here would build them)
    function activeModuleIndex(itemIndex) {
        var item = itemsID.children[itemIndex]
        if (!item || (item.settingKey !== "resp" && item.settingKey !== "gas"))
            return itemIndex

        var activeKey = dsGas.isGas ? "gas" : "resp"
        if (item.settingKey === activeKey)
            return itemIndex

        for (var i = 0; i < itemsID.children.length; ++i) {
            if (itemsID.children[i].settingKey === activeKey)
                return QDeviceProperty.shortcutKeys.indexOf(i) === -1 ? i : itemIndex
        }
        return itemIndex
    }

    // Builds the setting singletons (the pages of every menu, about 2.5 s for the main thread) by giving each button its
    // setting. main.qml calls it after the dock has been shown and starts the replica connection when it is done, so
    // the first data still arrives after every singleton and its Connections exist.
    function resolveSettings() {
        for (var i = 0; i < itemsID.children.length; ++i) {
            var button = itemsID.children[i]
            if (button.resolveSetting)
                button.resolveSetting()
        }
    }

    MenuButtons {
        id: itemsID
        deferSettings: true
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
        // One row, every button spans all of it. This was 1000 rows (rowSpan 1000): about a million cells in Qt's grid
        // engine, copied and scanned again on every layout change (the startup profile showed
        // QGridLayoutEngine::itemAt/maybeExpandGrid and big memcpy). prefHeight() = height / rows * rowSpan is unchanged.
        rows: 1
        columns: 1000
        columnSpacing: 0
        rowSpacing: 0

        // Main Menu Button
        DockButton {
            id: menuBtnID
            Layout.preferredWidth: parent.prefWidth(this)
            Layout.preferredHeight: parent.prefHeight(this)
            Layout.rowSpan: 1
            Layout.columnSpan: root.buttonSpan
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
            model: root.shortcutCount
            delegate: Rectangle {
                id: shortcutRect
                readonly property int shortcutIndex: index
                readonly property int itemIndex: root.activeModuleIndex(QDeviceProperty.shortcutKeys[index] || 0)
                readonly property bool isSpecial: QDeviceProperty.shortcutKeys[index] === 11   // acknowledge, wherever it is placed

                radius: 10
                color: isSpecial ? Qt.darker(root.backgroundColor, 1.8) : Qt.darker(root.backgroundColor, 1.1)
                //antialiasing: true
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 1
                Layout.columnSpan: root.buttonSpan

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
            Layout.rowSpan: 1
            Layout.columnSpan: root.buttonSpan
            visible: true
            checkable: false
            enabled: root.pagesReady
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
        }
    }

    Component.onCompleted: {
        BaseSize.dockView.position.x = x
        BaseSize.dockView.position.y = y
        QDeviceProperty.dockState = Enumerations.DOCK_STATE_SHOW
        QDeviceProperty.menuState = QConst.MENU_STATE_CLOSE
        QDeviceProperty.dockBtnSize = 15
        // PageSetting loads saved quick keys into QDeviceProperty.shortcutKeys; make sure it is created and applied
        if (!QDeviceProperty.shortcutKeys || QDeviceProperty.shortcutKeys.length === 0)
            QDeviceProperty.shortcutKeys = PageSetting.shortcutIndex
        menuButtonsReady = true
    }

    Connections {
        target: QDeviceProperty

        function onMenuStateChanged() {
            QDeviceProperty.menuOpened = root.stateToBool(QDeviceProperty.menuState)
        }

        function onChangeShortcutChanged() {
            if (QDeviceProperty.changeShortcut) {
                // Swap first and last items
                const last = root.shortcutCount - 1
                const temp = QDeviceProperty.shortcutKeys[0]
                QDeviceProperty.shortcutKeys[0] = QDeviceProperty.shortcutKeys[last]
                QDeviceProperty.shortcutKeys[last] = temp
            }

            // Force update of the repeater
            root.rebuildShortcuts()
        }
    }

    Connections {
        target: dsGas
        function onIsGasChanged() {
            // RESP <-> GAS swap: rebuild so the dock buttons are re-parented cleanly
            root.rebuildShortcuts()
        }
    }
}
