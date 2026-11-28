pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/datamodel"
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/pages/layout"
import "qrc:/qml/style"
import "qrc:/src/js/utilitis.js" as JSUtils


QtObject {
    id:root
    objectName: "PageSetting"
    property string name: qsTr("Page Setup")+ mytrans.emptyString
    property string icon: "page-config"
    property var tabs:["Main","Parameters","Quick key","More"]
    property int count: tabs.length
    property int currentTabIndex:2
    property bool isRoleAdmin: false
    // Default quick keys (MenuButtons index, left to right): only buttons that do an action or are not opened from screen
    // (parameter setups are opened by their parameter box / signal), can be changed in Page Setup > Quick key
    // Volume, Record Setup, Record, Alarm Setup, ECG Lead, ECG Gain, acknowledge, Alarm pause, NIBP start, Review, freeze, Patient, Discharge, Standby
    readonly property var defaultShortcutIndex: [21, 16, 23, 22, 25, 26, 11, 10, 9, 12, 8, 7, 24, 27]
    // Increase when defaultShortcutIndex changes: saved quick keys of older version are replaced by new default once
    readonly property int shortcutVersion: 3
    readonly property bool shortcutOutdated: SettingsManager.getValue("page/quickkeyVersion",0,Enumerations.QSETTING_TYPE_INT,"Page") < shortcutVersion
    property var shortcutIndex: shortcutOutdated ? defaultShortcutIndex.slice() : loadShortcutIndex()

    // saved list can be empty/broken (e.g. saved as QJSValue by an older build): use default instead of an empty dock
    function loadShortcutIndex() {
        var saved = SettingsManager.getValue("page/quickkey",defaultShortcutIndex,Enumerations.QSETTING_TYPE_List,"Page").map(Number)
        var valid = saved.length === defaultShortcutIndex.length
                && saved.every(function(v) { return Number.isInteger(v) && v >= -1 })
        if (!valid)
            console.warn("Page: invalid saved quick keys", JSON.stringify(saved), "-> using default")
        return valid ? saved : defaultShortcutIndex.slice()
    }
    property var buttons
    property var model
    property int pageIndex:SettingsManager.getValue("page/currentPage",0,Enumerations.QSETTING_TYPE_INT,"Page")

    property var initialize

    function init(){

       // QDeviceProperty.currentPage  = pageIndex
    }

    function find(iter, value) {
        if (iter.includes(value))
            return iter.indexOf(value)
        else
            return -1
    }

    function includes(model, func) {
        // console.log(model)
        //TODO
        for (var i = 0; i < model.count; ++i)
            if (func(model.get(i))) {
                return model.get(i)
            }
        return null
    }
    function updateShortcutContact(indexList) {

        while (shortcutContact.count > 0) {
            shortcutContact.remove(0);
        }

        indexList.forEach(function(index) {
            for (var i = 0; i < menuContent.count; i++) {
                var item = menuContent.get(i);
                if (item.index === index) {
                    shortcutContact.append({ name: qsTr(item.name) + mytrans.emptyString, index: item.index, icon: item.icon });
                    break;
                }
            }
        });

    }

    Component.onCompleted: {
        if (shortcutOutdated || shortcutIndex.length !== SettingsManager.getValue("page/quickkey",[],Enumerations.QSETTING_TYPE_List,"Page").length) {
            SettingsManager.setValue("page/quickkey",shortcutIndex,"Page")
            SettingsManager.setValue("page/quickkeyVersion",shortcutVersion,"Page")
        }

        QDeviceProperty.shortcutKeys = shortcutIndex

        updateShortcutContact(shortcutIndex)

    }



    buttons: VisualItemModel {}

    model: VisualItemModel {

        Column {
            //TAB 1
            id: tabMain
            topPadding: 50
            leftPadding: 200
            spacing: 20
            width: BaseSize.menu.width

           // anchors.left: parent ? parent.left : undefined

            ButtonGroup {
                id: pageGroup
                exclusive: true
            }
            Repeater {
                model: [qsTr("Normal")+ mytrans.emptyString, qsTr("Full Parameter")+ mytrans.emptyString
                    , qsTr("Big Numeric"), qsTr("ECG Fullscreen")]
                delegate: CheckBox {
                    property color activeColor: "#2196F3"
                    property color borderColor: "white"
                    property color bgColor: "white"

                    text: modelData
                    ButtonGroup.group: pageGroup
                    checked: index === pageIndex
                    implicitHeight: 30
                    implicitWidth: 150
                    font.pixelSize: 20
                    font.bold: true

                    contentItem: Text {
                        text: parent.text
                        color: "white"
                        font.pixelSize: parent.font.pixelSize
                        font.bold: parent.font.bold
                        verticalAlignment: Text.AlignVCenter
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.indicator.right
                        anchors.leftMargin: 8
                    }

                    indicator: Rectangle {
                        implicitWidth: 25
                        implicitHeight: 25
                        radius: 4
                        border.width: 2
                        color: "#2b2b2b"
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left

                        Rectangle {
                            visible: parent.parent.checked
                            anchors.centerIn: parent
                            width: 15
                            height: 15
                            radius: 3
                            color: "#2196F3"
                        }
                    }
                    onClicked:
                    {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        pageIndex = index
                      //  console.log(pageIndex)
                        QDeviceProperty.currentPage  = pageIndex
                        SettingsManager.setValue("page/currentPage",pageIndex,"Page")

                    }
                }
            }
        }

        Column {
            //TAP 2
            leftPadding: 15
            spacing: (BaseSize.menu.height / 6) * 0.5
            width: BaseSize.menu.width
        }

        Column {
            //TAP 3
            leftPadding: 10
            spacing: (BaseSize.menu.height / 6) * 0.1
            width: BaseSize.menu.width
            //antialiasing: true

            GridView {
                id: gridViewID

                width: parent.width
                height: parent.height / 3
                cellWidth: 132
                cellHeight: 60
                leftMargin: 10
                interactive: false
                focus: false
                currentIndex: -1
                model: shortcutContact
                delegate: Rectangle {
                    property string text: name
                    property int delegateIndex: model.index

                    width: 125
                    height: 50
                    color: Color.theme.action
                    border.color: GridView.isCurrentItem ? Color.theme.secondary : Color.theme.action
                    border.width: GridView.isCurrentItem ? 3 : 0
                    radius: 10
                    // layer.enabled: true
                    //antialiasing: true

                    TapHandler {

                        onTapped: {
                            var modelIndex = JSUtils.findIndexOf(shortcutContact, function(item) {
                                return item.index === parent.delegateIndex;
                            });
                            gridViewID.currentIndex = modelIndex;
                            if (groupBtnID.checkedButton)
                            groupBtnID.checkedButton.checked = false
                        }
                    }

                    QText {
                        text: parent.text
                        anchors.top: parent.top
                        anchors.left: parent.left
                        anchors.right: parent.right
                        width: parent.width
                        elide: Text.ElideMiddle
                        anchors.topMargin: 12
                        font.pixelSize: 20
                        horizontalAlignment: Text.Center
                        LayoutMirroring.enabled: true
                        wrapMode: Text.WordWrap
                        font.capitalization: Font.Capitalize
                        color: Color.white
                    }

                    //                    layer.effect: QElevationEffect {
                    //                        elevation: 8
                    //                    }

                    //                    Behavior on border.color {
                    //                        ColorAnimation {
                    //                            easing: Easing.InOutQuad
                    //                            duration: 200
                    //                        }
                    //                    }
                }


            }
            ShortcutContact {
                id: shortcutContact
            }
            GridView {
                id: checkedGridViewID


                width: parent.width
                height: parent.height / 1.5
                cellWidth: 155
                cellHeight: 50
                leftMargin: 10
                interactive: false
                rightMargin: 10
                delegate: shortcutContactID


                ButtonGroup {
                    id: groupBtnID
                }

                Component {
                    id: shortcutContactID

                    CheckBox {
                        property int position: index

                        text: name
                        font.pixelSize: 15
                        enabled: gridViewID.currentItem ? true : false
                        opacity: enabled ? 1 : 0.7
                        ButtonGroup.group: groupBtnID
                        onCheckedChanged: {
                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                            if (checked) {
                                if (shortcutIndex.includes(position)) {
                                    var exist_index = find(shortcutIndex,
                                                           position)
                                    var exist_value = shortcutIndex[exist_index]
                                    var exist_text = text
                                    var select_item = includes(checkedGridViewID.model,
                                                               function (item) {
                                                                   return item.name === gridViewID.currentItem.text
                                                               })
                                    var select_value = select_item.index
                                    var select_index = find(shortcutIndex,
                                                            select_value)
                                    var select_text = select_item.name
                                    if (select_text !== exist_text) {
                                        shortcutIndex[exist_index] = -1
                                        shortcutIndex[gridViewID.currentIndex] = -1
                                        QDeviceProperty.shortcutKeys = shortcutIndex
                                        shortcutIndex[exist_index] = select_value
                                        gridViewID.itemAtIndex(exist_index).text = select_text
                                        shortcutIndex[gridViewID.currentIndex] = position
                                        gridViewID.currentItem.text = text
                                        QDeviceProperty.shortcutKeys = shortcutIndex
                                    }
                                } else {
                                    shortcutIndex[gridViewID.currentIndex] = -1
                                    QDeviceProperty.shortcutKeys = shortcutIndex
                                    shortcutIndex[gridViewID.currentIndex] = position
                                    gridViewID.currentItem.text = text
                                    QDeviceProperty.shortcutKeys = shortcutIndex
                                }
                                // console.log(shortcutIndex)
                                SettingsManager.setValue("page/quickkey",shortcutIndex,"Page")
                            }
                        }

                        QIconLabel {
                            width: 20
                            height: 20
                            text: ""
                            visible: QDeviceProperty.shortcutKeys.includes(parent.position)
                            elevationEffect: false

                            icon.icon {
                                name: "checkmark"
                                width: 11
                                height: 11
                                color: Color.theme.secondary
                            }

                            anchors {
                                right: parent.left
                                verticalCenter: parent.verticalCenter
                                rightMargin: 5
                            }
                        }
                    }
                }

                model: menuContent
            }
            MenuContent {
                id: menuContent
            }

        }

        Column {
            // TAB 3
            leftPadding: 8
            spacing: (BaseSize.menu.height / 12) * 0.1
            width: BaseSize.menu.width
        }
    }
    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
              //  console.log("Page Initialize")
            }
        }
    }

}
