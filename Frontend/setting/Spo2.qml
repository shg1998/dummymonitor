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

import "qrc:/setting/spo2"


QtObject {
    objectName: "Spo2Setting"
    property bool isActivated: false
    property string name: qsTr("SpO2 Setup")+ mytrans.emptyString
    property string icon: "spo2-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex: 1
    property var buttons
    property var model
    property bool isInitMode: false
    property bool _asynchronous:false

    //item
    property var initialize
    property var alarm
    property var setup

    property bool alarmEnabled:SettingsManager.getValue("spo2/alarm/enable",false,Enumerations.QSETTING_TYPE_BOOL,"Spo2")
    property int lowValue:SettingsManager.getValue("spo2/alarm/lowValue",90,Enumerations.QSETTING_TYPE_INT,"Spo2")
    property int highValue:SettingsManager.getValue("spo2/alarm/highValue",100,Enumerations.QSETTING_TYPE_INT,"Spo2")
    property int level:SettingsManager.getValue("spo2/alarm/level",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Spo2")
    property var modelList:QConst.SPO2_ALARM_MODEL
    function init(){

        dsAlarm.alarmSpo2Setting.spo2Low = lowValue
        dsAlarm.alarmSpo2Setting.spo2High= highValue
        dsAlarm.setSpo2Enable(Enumerations.ALARM_SPO2_ITEM_SETTING_SPO2,alarmEnabled)
        dsAlarm.setSpo2Level(Enumerations.ALARM_SPO2_ITEM_SETTING_SPO2,level)

        dsAlarm.emit_alarmSpo2Setting()


    }
    function getFilteredValues(min, max) {
        return modelList.filter(val => val >= min && val <= max);
    }
    function updateModel(comboBox, newModel, oldValue) {
        comboBox.model = newModel;
        let index = newModel.indexOf(oldValue);
        comboBox.currentIndex = index !== -1 ? index : 0;
    }
    buttons: VisualItemModel {}

    alarm:
    ObjectModel {
        Loader {
            id: alarmLoader
            asynchronous: _asynchronous
            visible: status === Loader.Ready
            sourceComponent: Alarm {}
            Connections {
                target:alarmLoader
                function onStatusChanged() {
                    if (alarmLoader.status === Loader.Ready) {
                        var loadedItem = alarmLoader.item;
                        if (loadedItem) {

                            loadedItem.alarmEnabledValue= alarmEnabled
                            loadedItem.lowValueValue = lowValue
                            loadedItem.highValueValue = highValue
                            loadedItem.levelValue =level



                            loadedItem.alarmEnabledChanged.connect(function() {
                                alarmEnabled = loadedItem.alarmEnabled
                                dsAlarm.setSpo2Enable(Enumerations.ALARM_SPO2_ITEM_SETTING_SPO2, alarmEnabled)
                                dsAlarm.emit_alarmSpo2Setting()
                                SettingsManager.setValue("spo2/alarm/enable",alarmEnabled,"Spo2")
                            });

                            loadedItem.levelChanged.connect(function() {
                                level = loadedItem.level
                                dsAlarm.setSpo2Level(Enumerations.ALARM_SPO2_ITEM_SETTING_SPO2, level)
                                dsAlarm.emit_alarmSpo2Setting()
                                SettingsManager.setValue("spo2/alarm/level",level,"Spo2")
                            });

                        }
                    }
                }
            }
        }
    }
    setup:
    ObjectModel {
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
            headers: [qsTr("Name")+ mytrans.emptyString, qsTr("On/Off")+ mytrans.emptyString
                , qsTr("High")+ mytrans.emptyString, qsTr("Low")+ mytrans.emptyString
                , qsTr("Priority")+ mytrans.emptyString, qsTr("Alarm Outputs")+ mytrans.emptyString]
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
              //  console.log("Spo2 Initialize")
            }
        }
    }
}
