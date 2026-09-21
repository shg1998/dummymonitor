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

import "qrc:/setting/resp"

QtObject {
    objectName: "RespSetting"
    property string name: qsTr("RESP Setup")+ mytrans.emptyString
    property string icon: "resp-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:1
    property var buttons
    property var model
    property bool _asynchronous:false

    //item
    property var initialize
    property var alarm
    property var setup

    //Alarm
    property bool alarmEnabled:SettingsManager.getValue("resp/alarm/enable",false,Enumerations.QSETTING_TYPE_BOOL,"Resp")
    property int lowValue:SettingsManager.getValue("resp/alarm/lowValue",34,Enumerations.QSETTING_TYPE_INT,"Resp")
    property int highValue:SettingsManager.getValue("resp/alarm/highValue",36,Enumerations.QSETTING_TYPE_INT,"Resp")
    property int level:SettingsManager.getValue("resp/alarm/level",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Resp")

    property bool alarmEnabledApnea:SettingsManager.getValue("resp/alarm/enableapnea",false,Enumerations.QSETTING_TYPE_BOOL,"Resp")
    property int levelApnea:SettingsManager.getValue("resp/alarm/levelapnea",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Resp")

    property int apneaDelay:SettingsManager.getValue("resp/alarm/apneaDelay",0,Enumerations.QSETTING_TYPE_INT,"Resp")

    property var modelList:QConst.RESP_ALARM_MODEL

    function init(){

        dsAlarm.alarmRespSetting.respLow = lowValue
        dsAlarm.alarmRespSetting.respHigh = highValue
        dsAlarm.setRespEnable(Enumerations.ALARM_RESP_ITEM_SETTING_RATE, alarmEnabled)
        dsAlarm.setRespEnable(Enumerations.ALARM_RESP_ITEM_SETTING_APNEA, alarmEnabledApnea)
        dsAlarm.setRespLevel(Enumerations.ALARM_RESP_ITEM_SETTING_RATE, level)
        dsAlarm.setRespLevel(Enumerations.ALARM_RESP_ITEM_SETTING_APNEA, levelApnea)
        dsAlarm.alarmRespSetting.apneaDelay = apneaDelay;
        dsAlarm.emit_alarmRespSetting()
    }
    function getFilteredValues(min, max) {
        return modelList.filter(val => val >= min && val <= max);
    }
    function updateModel(comboBox, newModel, oldValue) {
        comboBox.model = newModel;
        let index = newModel.indexOf(oldValue);
        comboBox.currentIndex = index !== -1 ? index : 0;  // اگر مقدار قبلی موجود نیست، مقدار اول انتخاب شود
    }
    buttons: VisualItemModel {}

    alarm: ObjectModel {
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
                            loadedItem.alarmEnabledApneaValue= alarmEnabledApnea
                            loadedItem.levelApneaValue =levelApnea

                            loadedItem.alarmEnabledChanged.connect(function() {
                                alarmEnabled = loadedItem.alarmEnabled
                                dsAlarm.setRespEnable(Enumerations.ALARM_RESP_ITEM_SETTING_RATE, alarmEnabled)
                                dsAlarm.emit_alarmRespSetting()
                                SettingsManager.setValue("resp/alarm/enable",alarmEnabled,"Resp")
                            });
                            loadedItem.levelChanged.connect(function() {
                                level = loadedItem.level
                                dsAlarm.setRespLevel(Enumerations.ALARM_RESP_ITEM_SETTING_RATE, level)
                                dsAlarm.emit_alarmRespSetting()
                                SettingsManager.setValue("resp/alarm/level",level,"Resp")
                            });
                            loadedItem.alarmEnabledApneaChanged.connect(function() {
                                alarmEnabledApnea = loadedItem.alarmEnabledApnea
                                dsAlarm.setRespEnable(Enumerations.ALARM_RESP_ITEM_SETTING_APNEA, alarmEnabledApnea)
                                dsAlarm.emit_alarmRespSetting()
                                SettingsManager.setValue("resp/alarm/enableapnea",alarmEnabledApnea,"Resp")
                            });
                            loadedItem.levelApneaChanged.connect(function() {
                                levelApnea = loadedItem.levelApnea
                                dsAlarm.setRespLevel(Enumerations.ALARM_RESP_ITEM_SETTING_APNEA, levelApnea)
                                dsAlarm.emit_alarmRespSetting()
                                SettingsManager.setValue("resp/alarm/levelapnea",levelApnea,"Resp")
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
              //  console.log("Resp Initialize")
            }
        }
    }
}
