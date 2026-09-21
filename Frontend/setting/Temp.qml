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

import "qrc:/qml/models"
import "qrc:/qml/style"

import "qrc:/setting/temp"

QtObject {
    objectName: "TEMPetting"
    property string name: qsTr("Temp Setup")+ mytrans.emptyString
    property string icon: "temp-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:1
    property bool isInitMode: false
    property bool _asynchronous:false

    //item
    property var initialize
    property var model
    property var buttons
    property var setup
    property var alarm

    //Alarm
    property bool tempT1Enabled:SettingsManager.getValue("temp/alarm/t1enable",false,Enumerations.QSETTING_TYPE_BOOL,"Temp")
    property real tempT1Low:SettingsManager.getValue("temp/alarm/t1low",30,Enumerations.QSETTING_TYPE_FLOAT,"Temp")
    property real tempT1High:SettingsManager.getValue("temp/alarm/t1high",45,Enumerations.QSETTING_TYPE_FLOAT,"Temp")
    property int tempT1Level:SettingsManager.getValue("temp/alarm/t1level",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Temp")

    property bool tempT2Enabled:SettingsManager.getValue("temp/alarm/t2enable",false,Enumerations.QSETTING_TYPE_BOOL,"Temp")
    property real tempT2Low:SettingsManager.getValue("temp/alarm/t2low",30,Enumerations.QSETTING_TYPE_FLOAT,"Temp")
    property real tempT2High:SettingsManager.getValue("temp/alarm/t2high",45,Enumerations.QSETTING_TYPE_FLOAT,"Temp")
    property int tempT2Level:SettingsManager.getValue("temp/alarm/t2level",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Temp")

    property bool tempDTEnabled:SettingsManager.getValue("temp/alarm/dtenable",false,Enumerations.QSETTING_TYPE_BOOL,"Temp")
    property real tempDTLow:SettingsManager.getValue("temp/alarm/dtlow",0,Enumerations.QSETTING_TYPE_FLOAT,"Temp")
    property real tempDTHigh:SettingsManager.getValue("temp/alarm/dthigh",10,Enumerations.QSETTING_TYPE_FLOAT,"Temp")
    property int tempDTLevel:SettingsManager.getValue("temp/alarm/dtlevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Temp")

    property var modelList: QConst.TEMP_ALARM_MODEL

    function getFilteredValues(min, max) {
        return modelList.filter(val => val >= min && val <= max);
    }
    function updateModel(comboBox, newModel, oldValue) {
            comboBox.model = newModel;
            let index = newModel.indexOf(oldValue);
            comboBox.currentIndex = index !== -1 ? index : 0;  // اگر مقدار قبلی موجود نیست، مقدار اول انتخاب شود
        }

    function init(){



        dsAlarm.alarmTempSetting.tempT1Low = tempT1Low
        dsAlarm.alarmTempSetting.tempT1High = tempT1High
        dsAlarm.alarmTempSetting.tempT2Low = tempT2Low
        dsAlarm.alarmTempSetting.tempT2High = tempT2High
        dsAlarm.alarmTempSetting.tempDTLow = tempDTLow
        dsAlarm.alarmTempSetting.tempDTHigh = tempDTHigh

        dsAlarm.setTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_1,tempT1Enabled)
        dsAlarm.setTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_2,tempT2Enabled)
        dsAlarm.setTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_DELTA,tempDTEnabled)

        dsAlarm.setTempLevel(Enumerations.ALARM_TEMP_ITEM_SETTING_1,tempT1Level)
        dsAlarm.setTempLevel(Enumerations.ALARM_TEMP_ITEM_SETTING_2,tempT2Level)
        dsAlarm.setTempLevel(Enumerations.ALARM_TEMP_ITEM_SETTING_DELTA,tempDTLevel)

        dsAlarm.emit_alarmTempSetting()

    }

    buttons: VisualItemModel {}
    alarm: ObjectModel {
        Loader {
            id: alarmLoader
            asynchronous: _asynchronous
            visible: status === Loader.Ready
            active: true
            sourceComponent: Alarm {}
            Connections {
                target:alarmLoader
                function onStatusChanged() {
                    if (alarmLoader.status === Loader.Ready) {
                        var loadedItem = alarmLoader.item;
                        if (loadedItem) {

                            loadedItem.tempT1EnabledValue = tempT1Enabled
                            loadedItem.tempT1LowValue = tempT1Low
                            loadedItem.tempT1HighValue = tempT1High
                            loadedItem.tempT1LevelValue = tempT1Level
                            loadedItem.tempT2EnabledValue = tempT2Enabled
                            loadedItem.tempT2LowValue = tempT2Low
                            loadedItem.tempT2HighValue = tempT2High
                            loadedItem.tempT2LevelValue = tempT2Level
                            loadedItem.tempDTEnabledValue = tempDTEnabled
                            loadedItem.tempDTLowValue = tempDTLow
                            loadedItem.tempDTHighValue = tempDTHigh
                            loadedItem.tempDTLevelValue = tempDTLevel

                            loadedItem.tempT1EnabledChanged.connect(function() {
                                tempT1Enabled = loadedItem.tempT1Enabled
                                dsAlarm.setTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_1,tempT1Enabled)
                                dsAlarm.emit_alarmTempSetting()
                                SettingsManager.setValue("temp/alarm/t1enable",tempT1Enabled,"Temp")
                            });

                            loadedItem.tempT1LevelChanged.connect(function() {
                                tempT1Level = loadedItem.tempT1Level
                                dsAlarm.setTempLevel(Enumerations.ALARM_TEMP_ITEM_SETTING_1,tempT1Level)
                                dsAlarm.emit_alarmTempSetting()
                                SettingsManager.setValue("temp/alarm/t1level",tempT1Level,"Temp")
                            });
                            loadedItem.tempT2EnabledChanged.connect(function() {
                                tempT2Enabled = loadedItem.tempT2Enabled
                                dsAlarm.setTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_2,tempT2Enabled)
                                dsAlarm.emit_alarmTempSetting()
                                SettingsManager.setValue("temp/alarm/t2enable",tempT2Enabled,"Temp")
                            });

                            loadedItem.tempT2LevelChanged.connect(function() {
                                tempT2Level = loadedItem.tempT2Level
                                dsAlarm.setTempLevel(Enumerations.ALARM_TEMP_ITEM_SETTING_2,tempT2Level)
                                dsAlarm.emit_alarmTempSetting()
                                SettingsManager.setValue("temp/alarm/t2level",tempT2Level,"Temp")
                            });
                            loadedItem.tempDTEnabledChanged.connect(function() {
                                tempDTEnabled = loadedItem.tempDTEnabled
                                dsAlarm.setTempEnable(Enumerations.ALARM_TEMP_ITEM_SETTING_DELTA,tempDTEnabled)
                                dsAlarm.emit_alarmTempSetting()
                                SettingsManager.setValue("temp/alarm/dtenable",tempDTEnabled,"Temp")

                            });

                            loadedItem.tempDTLevelChanged.connect(function() {
                                tempDTLevel = loadedItem.tempDTLevel
                                dsAlarm.setTempLevel(Enumerations.ALARM_TEMP_ITEM_SETTING_DELTA,tempDTLevel)
                                dsAlarm.emit_alarmTempSetting()
                                SettingsManager.setValue("temp/alarm/dtlevel",tempDTLevel,"Temp")

                            });
                        }
                    }
                }
            }
        }


    }
    setup: ObjectModel {
        Loader {
            id: setupLoader
            asynchronous: _asynchronous
            visible: status === Loader.Ready
            active: true
            sourceComponent: Setup {}

        }

    }

    model: VisualItemModel {

        TableModel {
            model: alarm
            headers: [qsTr("Name")+ mytrans.emptyString, qsTr("On/Off")+ mytrans.emptyString, qsTr("High")+ mytrans.emptyString
                , qsTr("Low")+ mytrans.emptyString, qsTr("Priority")+ mytrans.emptyString, qsTr("Alarm Outputs")+ mytrans.emptyString]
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
    Component.onCompleted: {
    }
    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
              //  console.log("Temp Initialize")
            }
        }
    }
}
