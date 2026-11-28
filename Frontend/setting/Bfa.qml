pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15
import QtQml.Models 2.1
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/src/js/utilitis.js" as JSUtils

QtObject {
    id: root

    objectName: "BfaSetting"
    property string name: qsTr("BFA Setup")+ mytrans.emptyString
    property string icon: "resp-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:0
    property bool isOnInit: false

    property var buttons
    property var model
    property bool _asynchronous:false
    //item
    property var initialize
    property var alarm
    property var setup

    property bool alarmEnabled: SettingsManager.getValue("bfa/enabled", false, Enumerations.QSETTING_TYPE_BOOL, "BFA")
    property int lowValue:SettingsManager.getValue("bfa/alarm/lowValue",34,Enumerations.QSETTING_TYPE_INT,"BFA")
    property int highValue:SettingsManager.getValue("bfa/alarm/highValue",36,Enumerations.QSETTING_TYPE_INT,"BFA")
    property int level:SettingsManager.getValue("bfa/alarm/level",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"BFA")

    property var modelBfaAlarm: QConst.BFAAlarm

    Component.onCompleted: {
        updateLowModel();
        updateHighModel();
    }

    function init(){

        dsAlarm.alarmBfaSetting.bfaLow = lowValue
        dsAlarm.alarmBfaSetting.bfaHigh =  highValue
        dsAlarm.setBfaEnable(Enumerations.ALARM_BFA_ITEM_SETTING_BFA, alarmEnabled)
        dsAlarm.setBfaLevel(Enumerations.ALARM_BFA_ITEM_SETTING_BFA,level)

        dsAlarm.emit_alarmBfaSetting()
    }

    function getFiltered(min, max) {
        return modelBfaAlarm.filter(val => val >= min && val <= max);
    }
    function updateLowModel() {
        const model = getFiltered(modelBfaAlarm[0], highValue - 1);
        _BfaAlarm_rangeL.model = model;

        if (!model.includes(lowValue)) {
            lowValue = model.length > 0 ? model[0] : 0;
            _BfaAlarm_rangeL.currentIndex = 0;
        } else {
            _BfaAlarm_rangeL.currentIndex = model.indexOf(lowValue);
        }
    }

    function updateHighModel() {
        const model = getFiltered(lowValue + 1, modelBfaAlarm[modelBfaAlarm.length - 1]);
        _BfaAlarm_rangeH.model = model;

        if (!model.includes(highValue)) {
            highValue = model.length > 0 ? model[model.length - 1] : 0;
            _BfaAlarm_rangeH.currentIndex = model.length - 1;
        } else {
            _BfaAlarm_rangeH.currentIndex = model.indexOf(highValue);
        }
    }
    buttons: VisualItemModel {}

    alarm:ObjectModel {
        id: parent

        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 90
                height: parent.height
                Layout.leftMargin:  10

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("BFA Alarm")+ mytrans.emptyString
                }
            }

            Item {
                width: 70
                height: parent.height
                Layout.leftMargin: 0

                Switch {
                    id: _enabled_bfa
                    checked: alarmEnabled
                    onToggled: {
                        dsDevice.playeSound(3)

                        root.alarmEnabled = checked

                        dsAlarm.setBfaEnable(
                            Enumerations.ALARM_BFA_ITEM_SETTING_BFA,
                            root.alarmEnabled
                        )

                        dsAlarm.emit_alarmBfaSetting()

                        SettingsManager.setValue(
                            "bfa/enabled",
                            root.alarmEnabled,
                            "BFA"
                        )
                    }

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 10

                ComboBox {
                    id: _BfaAlarm_rangeH
                    font.pixelSize: 30
                    currentIndex: model.indexOf(highValue)
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated:
                    {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        if (currentIndex >= 0) {
                            highValue = _BfaAlarm_rangeH.currentValue
                            updateLowModel();
                            dsAlarm.alarmBfaSetting.bfaHigh =  highValue
                            dsAlarm.emit_alarmBfaSetting()

                            SettingsManager.setValue("bfa/alarm/highValue",highValue,"BFA")
                        }
                    }
                }
            }
            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0

                ComboBox {
                    id: _BfaAlarm_rangeL
                    font.pixelSize: 30
                    currentIndex: model.indexOf(lowValue)
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated:
                    {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        if (currentIndex >= 0) {
                            lowValue = _BfaAlarm_rangeL.currentValue
                            updateHighModel();
                            dsAlarm.alarmBfaSetting.bfaLow = lowValue

                            dsAlarm.emit_alarmBfaSetting()

                            SettingsManager.setValue("bfa/alarm/lowValue",lowValue,"BFA")
                        }
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 0

                LevelButton {
                    id: _level_Bfa
                    currentSelection: level
                    anchors.verticalCenter: parent.verticalCenter
                    filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3]
                    onCurrentSelectionChanged: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        level = _level_Bfa.currentSelection
                        dsAlarm.setBfaLevel(Enumerations.ALARM_BFA_ITEM_SETTING_BFA,level)

                        dsAlarm.emit_alarmBfaSetting()
                        SettingsManager.setValue("bfa/alarm/level", level, "BFA")
                    }
                }
            }

            Item {
                width: 110
                height: parent.height
                Layout.leftMargin: 50
                Switch {
                    id: _record_EtCo2
                    anchors.verticalCenter: parent.verticalCenter
                    onCheckedChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        // saveCallback()
                    }
                }
            }
        }



    }


    model:VisualItemModel {
        TableModel {
            model: alarm
            headers: ["Name", "On/Off", "High", "Low", "Priority", "Alarm Outputs"]
            headerSpace: width / 9
            spacing: 20
        }

        TableModel {
            model: setup
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }
    }

    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
              //  console.log("BFA Initialize")
            }
        }
    }

}
