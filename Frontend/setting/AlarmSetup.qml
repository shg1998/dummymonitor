pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQml.Models 2.1
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"

// All modules' alarm settings in one menu, one top tab per module (like Review).
// The tabs are the modules' own alarm tables (the same items their menus show), so every
// setting, binding and save path stays in the module's setting file.
// tabs/model are filled when the menu opens: OpenMenu.openMenu() sets the menu name first and
// only then copies `tabs` and `model.children`.
QtObject {
    id: root
    objectName: "AlarmSetupSetting"
    property string name: qsTr("Alarm Setup")+ mytrans.emptyString
    property string icon: "alarm-limit"
    property var tabs: [qsTr("Alarm Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex: 0
    property bool isRoleAdmin: false
    property bool menuState: QDeviceProperty.menuOpened
    property var buttons
    property var model
    //item
    property var initialize

    // module of each tab ("ecg", "arr", "st", "spo2", ...), for the footer buttons
    property var tabKeys: []
    readonly property string currentKey:
        GeneralSetting.menu.name === name && GeneralSetting.menu.currentTabIndex >= 0
        && GeneralSetting.menu.currentTabIndex < tabKeys.length
        ? tabKeys[GeneralSetting.menu.currentTabIndex] : ""

    // ECG tables shown here, to put back in their Loaders: [{ item, loader }]
    property var borrowedFromLoaders: []

    // ECG tables live in Loaders inside the ECG menu's own vertical tabs (ECG / Arrhythmia / ST)
    function ecgAlarmLoader(tabIndex) {
        var tabLoader = EcgSetting.model.children[tabIndex]
        var tabView = tabLoader ? tabLoader.item : null
        return tabView ? tabView.model[0] : null
    }

    // alarm is the first page of the other modules' menus
    function moduleAlarmTable(setting) {
        return setting.model.children[0]
    }

    function alarmSources() {
        var ecgLoader = ecgAlarmLoader(0)
        var arrLoader = ecgAlarmLoader(1)
        var stLoader = ecgAlarmLoader(2)
        var list = [
                    { key: "ecg",  name: qsTr("ECG")+ mytrans.emptyString,  item: ecgLoader ? ecgLoader.item : null, loader: ecgLoader },
                    { key: "arr",  name: qsTr("ARR")+ mytrans.emptyString,  item: arrLoader ? arrLoader.item : null, loader: arrLoader },
                    { key: "st",   name: qsTr("ST")+ mytrans.emptyString,   item: stLoader ? stLoader.item : null,   loader: stLoader },
                    { key: "spo2", name: qsTr("SpO2")+ mytrans.emptyString, item: moduleAlarmTable(Spo2Setting) },
                    { key: "nibp", name: qsTr("NIBP")+ mytrans.emptyString, item: moduleAlarmTable(NibpSetting) },
                    dsGas.isGas ? { key: "gas",  name: qsTr("GAS")+ mytrans.emptyString,  item: moduleAlarmTable(GasSetting) }
                                : { key: "resp", name: qsTr("RESP")+ mytrans.emptyString, item: moduleAlarmTable(RespSetting) },
                    { key: "ibp1", name: qsTr("IBP1")+ mytrans.emptyString, item: moduleAlarmTable(Ibp1Setting) },
                    { key: "ibp2", name: qsTr("IBP2")+ mytrans.emptyString, item: moduleAlarmTable(Ibp2Setting) },
                    { key: "temp", name: qsTr("TEMP")+ mytrans.emptyString, item: moduleAlarmTable(TempSetting) }
                ]
        if (dsBfa.isBfa)
            list.push({ key: "bfa", name: qsTr("BFA")+ mytrans.emptyString, item: moduleAlarmTable(BfaSetting) })

        return list.filter(function(source) { return source.item })
    }

    // runs synchronously on the menu name change, before openMenu() copies tabs and model
    function fillTabs() {
        var sources = alarmSources()
        var names = []
        var keys = []
        var items = []
        var fromLoaders = []
        for (var i = 0; i < sources.length; ++i) {
            names.push(sources[i].name)
            keys.push(sources[i].key)
            items.push(sources[i].item)
            if (sources[i].loader)
                fromLoaders.push({ item: sources[i].item, loader: sources[i].loader })
        }
        borrowedFromLoaders = fromLoaders

        currentTabIndex = Math.max(0, Math.min(currentTabIndex, names.length - 1))
        tabKeys = keys
        tabs = names
        model.children = items
    }

    // Once another menu has replaced the menu model, the menu view has released (and unparented)
    // this menu's items: put the ECG tables back in their Loaders. The other tables are placed by
    // their own menu. Nothing is moved when the menu is only closed, because the menu view still
    // holds the items until the next menu replaces them.
    function returnLoaderTables() {
        if (GeneralSetting.menu.name === root.name)
            return

        for (var i = 0; i < borrowedFromLoaders.length; ++i) {
            var entry = borrowedFromLoaders[i]
            entry.item.parent = entry.loader
            entry.item.width = entry.loader.width
            entry.item.height = entry.loader.height
            entry.item.visible = true
        }
        borrowedFromLoaders = []
    }

    // ECG Arrhythmia / ST alarm buttons, same actions as in the ECG menu (Relearn stays there)
    buttons: VisualItemModel {

        Button {
            id: arrAllOnBtn
            text: qsTr("All On")+ mytrans.emptyString
            visible: currentKey === "arr"
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                EcgSetting.all_enabled = true
                EcgSetting.arr_alarm.extremeEnableCallback()
            }
        }

        Button {
            id: arrAllOffBtn
            text: qsTr("All Off")+ mytrans.emptyString
            visible: currentKey === "arr"
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            checkable: true
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            // confirmation, as in the ECG menu
            ToolTip {
                id: arrAllOffTip
                visible: parent.checked
                font.pixelSize: 18
                margins: 10
                padding: 8
                textColor: Colors.white
                color: Qt.lighter(Colors.theme.action, 1.1)
                onClosed: arrAllOffBtn.checked = false
                contentItem: Column {
                    width: 300
                    height: 120
                    spacing: 10
                    QIconLabel {
                        anchors.horizontalCenter: parent.horizontalCenter
                        padding: 5
                        height: 100
                        elevationEffect: false
                        text: qsTr("Are you sure you want to turn off\nall the arrtythmia alarms?")+ mytrans.emptyString
                        icon.icon.name: "warning"
                        icon.icon.color: "yellow"
                        icon.display: AbstractButton.TextUnderIcon
                    }
                    Row {
                        spacing: 30
                        anchors.horizontalCenter: parent.horizontalCenter
                        Button {
                            text: qsTr("Ok")+ mytrans.emptyString
                            font.pixelSize: 23
                            onClicked: {

                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                EcgSetting.all_enabled = false
                                arrAllOffTip.close()
                                EcgSetting.arr_alarm.extremeEnableCallback()
                            }
                        }
                        Button {
                            text: qsTr("Cancel")+ mytrans.emptyString
                            font.pixelSize: 23
                            onClicked: {

                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                arrAllOffTip.close()
                            }
                        }
                    }
                }
            }
        }

        Button {
            id: arrLethalsOnlyBtn
            text: qsTr("Lethals Only")+ mytrans.emptyString
            visible: currentKey === "arr"
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                EcgSetting.lethalsOnlyCallback()
            }
        }

        Button {
            id: stAllOnBtn
            text: qsTr("All On")+ mytrans.emptyString
            visible: currentKey === "st"
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                EcgSetting.stAllEnableCallback(true)
            }
        }

        Button {
            id: stAllOffBtn
            text: qsTr("All Off")+ mytrans.emptyString
            visible: currentKey === "st"
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                EcgSetting.stAllEnableCallback(false)
            }
        }
    }

    model: VisualItemModel {}

    initialize: Item {
        Connections {
            target: GeneralSetting.menu
            function onNameChanged() {
                if (GeneralSetting.menu.name === root.name)
                    root.fillTabs()
            }
            function onCurrentTabIndexChanged() {
                // keep the selected module tab for the next opening
                if (GeneralSetting.menu.name === root.name && GeneralSetting.menu.currentTabIndex >= 0)
                    root.currentTabIndex = GeneralSetting.menu.currentTabIndex
            }
        }
        Connections {
            target: GeneralSetting.menu.model
            function onChildrenChanged() {
                // deferred: the menu view updates its items on the same change
                if (root.borrowedFromLoaders.length > 0)
                    returnTimer.restart()
            }
        }
        Timer {
            id: returnTimer
            interval: 0
            repeat: false
            onTriggered: root.returnLoaderTables()
        }
    }
}
