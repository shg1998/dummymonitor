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

import "qrc:/setting/ibp/ibp2"

QtObject {
    objectName: "Ibp2Setting"
    property string name: qsTr("IBP2 Setup")+ mytrans.emptyString
    property string icon: "ibp1-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:1
    property bool isOnInit: false
    property ButtonGroup groupBtn
    property var buttons
    property var model
    property var var_IBP2_RANGE_MODEL: QConst.getIBPAlarmRange(
                                           dsIbp.ibp2Setting.label,
                                           dsPatient.patientSetting.category)
    property bool _asynchronous:false
    //item
    property var initialize
    property var alarmibp2
    property var setupibp2
    //Setup
    property int  highScaleibp2//:SettingsManager.getValue("ibp2/highScale",0,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int  lowScaleibp2//:SettingsManager.getValue("ibp2/lowScale",3,Enumerations.QSETTING_TYPE_INT,"IBP")


    //Alarm
    property bool ibpSYSEnabled:SettingsManager.getValue("ibp2/alarm/sysenable",false,Enumerations.QSETTING_TYPE_BOOL,"IBP")
    property int ibpSYSLow:SettingsManager.getValue("ibp2/alarm/syslow",90,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpSYSHigh:SettingsManager.getValue("ibp2/alarm/syshigh",160,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpSYSLevel:SettingsManager.getValue("ibp2/alarm/syslevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"IBP")

    property bool ibpDIAEnabled:SettingsManager.getValue("ibp2/alarm/diaenable",false,Enumerations.QSETTING_TYPE_BOOL,"IBP")
    property int ibpDIALow:SettingsManager.getValue("ibp2/alarm/dialow",50,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpDIAHigh:SettingsManager.getValue("ibp2/alarm/diahigh",90,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpDIALevel:SettingsManager.getValue("ibp2/alarm/dialevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"IBP")

    property bool ibpMAPEnabled:SettingsManager.getValue("ibp2/alarm/mapenable",false,Enumerations.QSETTING_TYPE_BOOL,"IBP")
    property int ibpMAPLow:SettingsManager.getValue("ibp2/alarm/maplow",60,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpMAPHigh:SettingsManager.getValue("ibp2/alarm/maphigh",110,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpMAPLevel:SettingsManager.getValue("ibp2/alarm/maplevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"IBP")

    property var modelList:QConst.IBP_ALARM_MODEL

    function init(){
        dsAlarm.alarmIbp2Setting.ibpSYSLow = ibpSYSLow
        dsAlarm.alarmIbp2Setting.ibpSYSHigh = ibpSYSHigh
        dsAlarm.alarmIbp2Setting.ibpDIALow = ibpDIALow
        dsAlarm.alarmIbp2Setting.ibpDIAHigh = ibpDIAHigh
        dsAlarm.alarmIbp2Setting.ibpMEANLow = ibpMAPLow
        dsAlarm.alarmIbp2Setting.ibpMEANHigh = ibpMAPHigh

        dsAlarm.setIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S, ibpSYSEnabled)

        dsAlarm.setIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIAEnabled)

        dsAlarm.setIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M,ibpMAPEnabled)

        dsAlarm.setIbp2Level(Enumerations.ALARM_IBP_ITEM_SETTING_S,ibpSYSLevel)

        dsAlarm.setIbp2Level(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIALevel)

        dsAlarm.setIbp2Level(Enumerations.ALARM_IBP2_ITEM_SETTING_M,ibpMAPLevel)


        dsAlarm.emit_alarmIbp2Setting()


        Qt.callLater(_setupIBP2.unitChangeCallback)


    }
    function getFilteredValues(min, max) {
        return modelList.filter(val => val >= min && val <= max);
    }
    function updateModel(comboBox, newModel, oldValue) {
        comboBox.model = newModel;
        let index = newModel.indexOf(oldValue);
        comboBox.currentIndex = index !== -1 ? index : 0;  // اگر مقدار قبلی موجود نیست، مقدار اول انتخاب شود
    }

    groupBtn: ButtonGroup {
        id: actionBtnsID
        checkState: Qt.Unchecked
        onCheckStateChanged: {
            if (!checkState) {
                if (!dsDevice.deviceSetting.demo) {
                    adjust_scale_btn.enabled = true
                    zero_btn.enabled = true
                }
            }
        }
        onCheckedButtonChanged: {
            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
            switch (checkedButton) {
                case zero_btn:
                adjust_scale_btn.enabled = false
                break
                case adjust_scale_btn:
                zero_btn.enabled = false
                break
            }
        }
    }




    buttons: VisualItemModel {

        Item {
            //            Timer {
            //                id: toggleTimer
            //                interval: 5000
            //                repeat: true
            //                running: !adjust_scale_btn.visible
            //                onTriggered: {
            //                    adjust_scale_btn.checked = !adjust_scale_btn.checked
            //                }
            //            }
        }

        QWaitButton {
            id: adjust_scale_btn
            visible: !dsIbp.ibp2Setting.alwaysAutoScale
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            defaultText: qsTr("Adjust Scale")+ mytrans.emptyString
            ButtonGroup.group: actionBtnsID
            opacity: enabled ? 1 : 0.5
            onCheckedChanged: {
                // dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                dsIbp.ibp2Setting.adjustScale = checked
                dsIbp.emit_ibp2Setting()
                Signals.clearChart()
            }

            ToolTip {
                id: adjust_scale_tip
                text: ""
                onTextChanged: text !== "" ? visible = true : visible = false
                visible: false
                timeout: 3000
                font.pixelSize: 15
                color: Colors.theme.secondary
                textColor: Colors.dark
            }

        }

        QWaitButton {
            id: zero_btn
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            defaultText: "Zero"
            ButtonGroup.group: actionBtnsID
            opacity: enabled ? 1 : 0.5
            onCheckedChanged: {
                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                dsIbp.ibp2Setting.zero = checked
                dsIbp.emit_ibp2Setting()
            }

            ToolTip {
                id: zero_tip
                text: ""
                onTextChanged: text !== "" ? visible = true : visible = false
                visible: false
                timeout: 3000
                font.pixelSize: 15
                textColor: Colors.dark
                color: Colors.theme.secondary
            }
            QText {
                id: zero_time
                anchors.left: parent.right
                anchors.leftMargin: 5
                font.bold: true
                font.pixelSize: 15
                font.family: QConst.T_FONT_DEFAULT
                text: ""
                padding: 2
                color: Colors.white
                anchors.verticalCenter: parent.verticalCenter
            }
        }

    }

    alarmibp2: ObjectModel {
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

                            loadedItem.sysEnabledValue = ibpSYSEnabled
                            loadedItem.sysLowValue = ibpSYSLow
                            loadedItem.sysHighValue = ibpSYSHigh
                            loadedItem.sysLevelValue = ibpSYSLevel
                            loadedItem.diaEnabledValue = ibpDIAEnabled
                            loadedItem.diaLowValue = ibpDIALow
                            loadedItem.diaHighValue = ibpDIAHigh
                            loadedItem.diaLevelValue = ibpDIALevel
                            loadedItem.mapEnabledValue = ibpMAPEnabled
                            loadedItem.mapLowValue = ibpMAPLow
                            loadedItem.mapHighValue = ibpMAPHigh
                            loadedItem.mapLevelValue = ibpMAPLevel

                            loadedItem.sysEnabledChanged.connect(function() {
                                ibpSYSEnabled = loadedItem.sysEnabled
                                dsAlarm.setIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S,ibpSYSEnabled)
                                dsAlarm.emit_alarmIbp2Setting()
                                SettingsManager.setValue("ibp2/alarm/sysenable",ibpSYSEnabled,"IBP")
                            });

                            loadedItem.sysLevelChanged.connect(function() {
                                ibpSYSLevel = loadedItem.sysLevel
                                dsAlarm.setIbp2Level(Enumerations.ALARM_IBP_ITEM_SETTING_S,ibpSYSLevel)
                                dsAlarm.emit_alarmIbp2Setting()
                                SettingsManager.setValue("ibp2/alarm/syslevel",ibpSYSLevel,"IBP")
                            });
                            loadedItem.diaEnabledChanged.connect(function() {
                                ibpDIAEnabled = loadedItem.diaEnabled
                                dsAlarm.setIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIAEnabled)
                                dsAlarm.emit_alarmIbp2Setting()
                                SettingsManager.setValue("ibp2/alarm/diaenable",ibpDIAEnabled,"IBP")
                            });

                            loadedItem.diaLevelChanged.connect(function() {
                                ibpDIALevel = loadedItem.diaLevel
                                dsAlarm.setIbp2Level(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIALevel)
                                dsAlarm.emit_alarmIbp2Setting()
                                SettingsManager.setValue("ibp2/alarm/dialevel",ibpDIALevel,"IBP")
                            });
                            loadedItem.mapEnabledChanged.connect(function() {
                                ibpMAPEnabled = loadedItem.mapEnabled
                                dsAlarm.setIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M,ibpMAPEnabled)
                                dsAlarm.emit_alarmIbp2Setting()
                                SettingsManager.setValue("ibp2/alarm/mapenable",ibpMAPEnabled,"IBP")
                            });

                            loadedItem.mapLevelChanged.connect(function() {
                                ibpMAPLevel = loadedItem.mapLevel
                                dsAlarm.setIbp2Level(Enumerations.ALARM_IBP_ITEM_SETTING_M,ibpMAPLevel)
                                dsAlarm.emit_alarmIbp2Setting()
                                SettingsManager.setValue("ibp2/alarm/maplevel",ibpMAPLevel,"IBP")
                            });

                        }
                    }
                }
            }
        }

    }

    setupibp2: ObjectModel {
        Setupibp2 {
            id: _setupIBP2
        }

    }

    model: VisualItemModel {

        TableModel {
            model: alarmibp2
            headers: [qsTr("Name")+ mytrans.emptyString, qsTr("On/Off")+ mytrans.emptyString,
                qsTr("High")+ mytrans.emptyString, qsTr("Low")+ mytrans.emptyString
                , qsTr("Priority")+ mytrans.emptyString, qsTr("Alarm Outputs")+ mytrans.emptyString]
            headerSpace: width / 9
            spacing: 20
        }

        TableModel {
            model: setupibp2
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }
    }





    function demoCallback() {
        switch (dsDevice.deviceSetting.demo) {
        case true:
            zero_btn.enabled = false
            adjust_scale_btn.enabled = false
            break
        case false:
            zero_btn.enabled = true
            adjust_scale_btn.enabled = true
            break
        }
    }

    function ibpDataCallback(ibp2Result) {
        switch (ibp2Result.msgZero) {
        case Enumerations.IBP_ZERO_INIT:
            break
        case Enumerations.IBP_ZERO_OVER_RANGE:
            zero_tip.text = qsTr("Can not zero: Overrange")+ mytrans.emptyString
            zero_tip.color = "red"
            zero_tip.textColor = Colors.white
            zero_btn.checked = false
            break
        case Enumerations.IBP_ZERO_UNSTABLE_PRESSURE:
            zero_tip.text = qsTr("Can not zero: Unstable pressure")+ mytrans.emptyString
            zero_tip.color = "red"
            zero_tip.textColor = Colors.white
            zero_btn.checked = false
            break
        case Enumerations.IBP_ZERO_OK:
            zero_btn.checked = false
            zero_tip.color = "springgreen"
            zero_tip.textColor = Colors.dark
            zero_tip.text = qsTr("Zero Completed")+ mytrans.emptyString
            zero_time.text = JSUtils.getFormattedDateTime(
                        "YYYY/MM/DD hh:mm:ss A")
            break
        case Enumerations.IBP_ZERO_IN_PROGRESS:

            break
        }

        switch (ibp2Result.msgFlag) {
        case Enumerations.IBP_FLAG_INIT:
            break
        case Enumerations.IBP_FLAG_SEARCH:
            if (!dsDevice.deviceSetting.demo) {
                zero_btn.enabled = true
                adjust_scale_btn.enabled = true
            }
            break
        case Enumerations.IBP_FLAG_NO_SENSOR:
            zero_btn.enabled = false
            adjust_scale_btn.enabled = false
            break
        }

        switch (ibp2Result.msgAdjustScale) {
        case Enumerations.IBP_ADJUST_SCALE_INIT:
            break
        case Enumerations.IBP_ADJUST_SCALE_IN_PROGRESS:
            adjust_scale_tip.text = ""
            break
        case Enumerations.IBP_ADJUST_SCALE_OK:
            if (adjust_scale_btn.checked) {
                adjust_scale_tip.text = ""
                adjust_scale_btn.checked = false
                adjust_scale_tip.text = ""
                _setupIBP2.adjustScaleCallback(ibp2Result)
            }
            break
        }

    }

    Component.onCompleted: {
        // GeneralSetting.menu.currentTabChanged.connect(tabChangeCallback)
        // init()

        dsIbp.ibp2ResultChanged.connect(ibpDataCallback)
        dsDevice.deviceSettingChanged.connect(demoCallback)
    }
    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
             //   console.log("Ibp2 Initialize")
            }
        }
    }
}
