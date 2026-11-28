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
import "qrc:/qml/style/template" as IbpStyle

import "qrc:/setting/ibp/ibp1"

QtObject {
    id: root
    objectName: "Ibp1Setting"
    property string name: qsTr("IBP1 Setup")+ mytrans.emptyString
    property string icon: "ibp1-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:1
    property bool isOnInit: false
    property ButtonGroup groupBtn
    property var buttons
    property var model
    property var var_IBP_RANGE_MODEL: QConst.getIBPAlarmRange(
                                          dsIbp.ibp1Setting.label,
                                          dsPatient.patientSetting.category)
    property bool _asynchronous:false
    property bool scaleDataReady: false
    property bool scaleCommandReady: false
    property bool scaleRequestPending: false

    property Timer scaleRequestTimeout: Timer {
        interval: 3000
        onTriggered: root.cancelScaleRequest()
    }

    property Timer autoScaleTimer: Timer {
        interval: 5000
        repeat: true
        triggeredOnStart: true

        running: dsIbp.ibp1Setting.alwaysAutoScale
                 && dsIbp.ibp1Setting.isModuleActive
                 && root.scaleDataReady
                 && !dsDevice.deviceSetting.demo
                 && !dsDevice.deviceSetting.standby
                 && dsPatient.patientSetting.id > 0

        onTriggered: root.requestScale(true)

        onRunningChanged: {
            if(!running)
                root.cancelScaleRequest()
        }
    }

    function requestScale(automatic) {
        if(automatic !== Boolean(dsIbp.ibp1Setting.alwaysAutoScale)
                || scaleRequestPending
                || !scaleCommandReady
                || dsDevice.deviceSetting.demo
                || dsIbp.ibp1Setting.zero
                || dsIbp.ibp1Setting.calib)
            return false

        scaleRequestPending = true

        dsIbp.ibp1Setting.adjustScale = true
        dsIbp.emit_ibp1Setting()

        scaleRequestTimeout.restart()
        return true
    }

    function cancelScaleRequest() {
        const hadRequest =
                scaleRequestPending || dsIbp.ibp1Setting.adjustScale

        scaleRequestPending = false
        scaleRequestTimeout.stop()

        dsIbp.ibp1Setting.adjustScale = false
        adjust_scale_btn.checked = false

        if(hadRequest)
            dsIbp.emit_ibp1Setting()
    }

    //item
    property var initialize
    property var alarm
    property var setup
    //Setup
    property int highScale//:SettingsManager.getValue("ibp/highScale",0,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int lowScale//:SettingsManager.getValue("ibp/lowScale",3,Enumerations.QSETTING_TYPE_INT,"IBP")



    //Alarm
    property bool ibpSYSEnabled:SettingsManager.getValue("ibp/alarm/sysenable",false,Enumerations.QSETTING_TYPE_BOOL,"IBP")
    property int ibpSYSLow:SettingsManager.getValue("ibp/alarm/syslow",90,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpSYSHigh:SettingsManager.getValue("ibp/alarm/syshigh",160,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpSYSLevel:SettingsManager.getValue("ibp/alarm/syslevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"IBP")

    property bool ibpDIAEnabled:SettingsManager.getValue("ibp/alarm/diaenable",false,Enumerations.QSETTING_TYPE_BOOL,"IBP")
    property int ibpDIALow:SettingsManager.getValue("ibp/alarm/dialow",50,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpDIAHigh:SettingsManager.getValue("ibp/alarm/diahigh",90,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpDIALevel:SettingsManager.getValue("ibp/alarm/dialevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"IBP")

    property bool ibpMAPEnabled:SettingsManager.getValue("ibp/alarm/mapenable",false,Enumerations.QSETTING_TYPE_BOOL,"IBP")
    property int ibpMAPLow:SettingsManager.getValue("ibp/alarm/maplow",60,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpMAPHigh:SettingsManager.getValue("ibp/alarm/maphigh",110,Enumerations.QSETTING_TYPE_INT,"IBP")
    property int ibpMAPLevel:SettingsManager.getValue("ibp/alarm/maplevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"IBP")

    property var modelList:QConst.IBP_ALARM_MODEL

    function init(){


        dsAlarm.alarmIbp1Setting.ibpSYSLow = ibpSYSLow
        dsAlarm.alarmIbp1Setting.ibpSYSHigh = ibpSYSHigh
        dsAlarm.alarmIbp1Setting.ibpDIALow = ibpDIALow
        dsAlarm.alarmIbp1Setting.ibpDIAHigh = ibpDIAHigh
        dsAlarm.alarmIbp1Setting.ibpMEANLow = ibpMAPLow
        dsAlarm.alarmIbp1Setting.ibpMEANHigh = ibpMAPHigh

        dsAlarm.setIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S, ibpSYSEnabled)

        dsAlarm.setIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIAEnabled)

        dsAlarm.setIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M,ibpMAPEnabled)

        dsAlarm.setIbp1Level(Enumerations.ALARM_IBP_ITEM_SETTING_S,ibpSYSLevel)

        dsAlarm.setIbp1Level(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIALevel)

        dsAlarm.setIbp1Level(Enumerations.ALARM_IBP1_ITEM_SETTING_M,ibpMAPLevel)


        dsAlarm.emit_alarmIbp1Setting()


        Qt.callLater(_setup.initializeScale)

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
                    adjust_scale_btn.scaleActionAllowed = true
                    zero_btn.enabled = true
                }
            }
        }
        onCheckedButtonChanged: {
            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
            switch (checkedButton) {
                case zero_btn:
                adjust_scale_btn.scaleActionAllowed = false
                break
                case adjust_scale_btn:
                zero_btn.enabled = false
                break
            }
        }
    }




    buttons: VisualItemModel {



        QWaitButton {
            id: adjust_scale_btn
            property bool scaleActionAllowed: true
            enabled: scaleActionAllowed && !dsIbp.ibp1Setting.alwaysAutoScale
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            defaultText: "Adjust Scale"
            ButtonGroup.group: actionBtnsID
            opacity: enabled ? 1 : 0.5
            onCheckedChanged: {
                if(checked) {
                    if(!root.requestScale(false))
                        checked = false
                } else if(root.scaleRequestPending) {
                    root.cancelScaleRequest()
                }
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
            delayText: qsTr("Zeroing") + mytrans.emptyString
            ButtonGroup.group: actionBtnsID
            opacity: enabled ? 1 : 0.5
            onCheckedChanged: {
                if (checked) {
                    zero_tip.close()
                    zero_tip.text = ""
                    root.cancelScaleRequest()
                }
                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                dsIbp.ibp1Setting.zero = checked
                dsIbp.emit_ibp1Setting()
            }

            IbpStyle.ToolTip {
                id: zero_tip

                text: ""
                visible: false
                onTextChanged: visible = text !== ""

                delay: 0
                timeout: 6000

                font.pixelSize: 26
                font.bold: true
                padding: 18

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
                                dsAlarm.setIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S,ibpSYSEnabled)
                                dsAlarm.emit_alarmIbp1Setting()
                                SettingsManager.setValue("ibp/alarm/sysenable",ibpSYSEnabled,"IBP")
                            });
//                            loadedItem.sysLowChanged.connect(function() {
//                                ibpSYSLow = loadedItem.sysLow
//                                dsAlarm.alarmIbp1Setting.ibpSYSLow = ibpSYSLow
//                                dsAlarm.emit_alarmIbp1Setting()
//                                SettingsManager.setValue("ibp/alarm/syslow",ibpSYSLow,"IBP")
//                            });
//                            loadedItem.sysHighChanged.connect(function() {
//                                ibpSYSHigh = loadedItem.sysHigh
//                                dsAlarm.alarmIbp1Setting.ibpSYSHigh = ibpSYSHigh
//                                dsAlarm.emit_alarmIbp1Setting()
//                                SettingsManager.setValue("ibp/alarm/syshigh",ibpSYSHigh,"IBP")

//                            });
                            loadedItem.sysLevelChanged.connect(function() {
                                ibpSYSLevel = loadedItem.sysLevel
                                dsAlarm.setIbp1Level(Enumerations.ALARM_IBP_ITEM_SETTING_S,ibpSYSLevel)
                                dsAlarm.emit_alarmIbp1Setting()
                                SettingsManager.setValue("ibp/alarm/syslevel",ibpSYSLevel,"IBP")
                            });
                            loadedItem.diaEnabledChanged.connect(function() {
                                ibpDIAEnabled = loadedItem.diaEnabled
                                dsAlarm.setIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIAEnabled)
                                dsAlarm.emit_alarmIbp1Setting()
                                SettingsManager.setValue("ibp/alarm/diaenable",ibpDIAEnabled,"IBP")
                            });
//                            loadedItem.diaLowChanged.connect(function() {
//                                ibpDIALow = loadedItem.diaLow
//                                dsAlarm.alarmIbp1Setting.ibpDIALow = ibpDIALow
//                                dsAlarm.emit_alarmIbp1Setting()
//                                SettingsManager.setValue("ibp/alarm/dialow",ibpDIALow,"IBP")
//                            });
//                            loadedItem.diaHighChanged.connect(function() {
//                                ibpDIAHigh = loadedItem.diaHigh
//                                dsAlarm.alarmIbp1Setting.ibpDIAHigh = ibpDIAHigh
//                                dsAlarm.emit_alarmIbp1Setting()
//                                SettingsManager.setValue("ibp/alarm/diahigh",ibpDIAHigh,"IBP")

//                            });
                            loadedItem.diaLevelChanged.connect(function() {
                                ibpDIALevel = loadedItem.diaLevel
                                dsAlarm.setIbp1Level(Enumerations.ALARM_IBP_ITEM_SETTING_D,ibpDIALevel)
                                dsAlarm.emit_alarmIbp1Setting()
                                SettingsManager.setValue("ibp/alarm/dialevel",ibpDIALevel,"IBP")
                            });
                            loadedItem.mapEnabledChanged.connect(function() {
                                ibpMAPEnabled = loadedItem.mapEnabled
                                dsAlarm.setIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M,ibpMAPEnabled)
                                dsAlarm.emit_alarmIbp1Setting()
                                SettingsManager.setValue("ibp/alarm/mapenable",ibpMAPEnabled,"IBP")
                            });
//                            loadedItem.mapLowChanged.connect(function() {
//                                ibpMAPLow = loadedItem.mapLow
//                                dsAlarm.alarmIbp1Setting.ibpMAPLow = ibpMAPLow
//                                dsAlarm.emit_alarmIbp1Setting()
//                                SettingsManager.setValue("ibp/alarm/maplow",ibpMAPLow,"IBP")

//                            });
//                            loadedItem.mapHighChanged.connect(function() {
//                                ibpMAPHigh = loadedItem.mapHigh
//                                dsAlarm.alarmIbp1Setting.ibpMAPHigh = ibpMAPHigh
//                                dsAlarm.emit_alarmIbp1Setting()
//                                SettingsManager.setValue("ibp/alarm/maphigh",ibpMAPHigh,"IBP")

//                            });
                            loadedItem.mapLevelChanged.connect(function() {
                                ibpMAPLevel = loadedItem.mapLevel
                                dsAlarm.setIbp1Level(Enumerations.ALARM_IBP_ITEM_SETTING_M,ibpMAPLevel)
                                dsAlarm.emit_alarmIbp1Setting()
                                SettingsManager.setValue("ibp/alarm/maplevel",ibpMAPLevel,"IBP")
                            });

                        }
                    }
                }
            }
        }

    }

    setup: ObjectModel {
        Setup {
            id: _setup
            onCancelAdjustScale: root.cancelScaleRequest()
        }
    }

    model: VisualItemModel {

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





    function demoCallback() {
        switch (dsDevice.deviceSetting.demo) {
        case true:
            zero_btn.enabled = false
            adjust_scale_btn.scaleActionAllowed = false
            break
        case false:
            zero_btn.enabled = true
            adjust_scale_btn.scaleActionAllowed = true
            break
        }
    }

    function ibpDataCallback(ibp1Result) {

        scaleCommandReady =
                ibp1Result.msgAdjustScale === Enumerations.IBP_ADJUST_SCALE_INIT

        scaleDataReady =
                ibp1Result.msgFlag !== Enumerations.IBP_FLAG_NO_SENSOR
                && ibp1Result.msgFlag !== Enumerations.IBP_FLAG_SEARCH
                && ibp1Result.mean !== 9999
                && ibp1Result.mean !== 9998

        if(ibp1Result.msgFlag === Enumerations.IBP_FLAG_NO_SENSOR)
            cancelScaleRequest()

        switch (ibp1Result.msgZero) {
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

        switch (ibp1Result.msgFlag) {
        case Enumerations.IBP_FLAG_INIT:
            break
        case Enumerations.IBP_FLAG_SEARCH:
            if (!dsDevice.deviceSetting.demo) {
                zero_btn.enabled = true
                adjust_scale_btn.scaleActionAllowed = true
            }
            break
        case Enumerations.IBP_FLAG_NO_SENSOR:
            zero_btn.enabled = false
            adjust_scale_btn.scaleActionAllowed = false
            break
        }

        switch (ibp1Result.msgAdjustScale) {
        case Enumerations.IBP_ADJUST_SCALE_INIT:
            break
        case Enumerations.IBP_ADJUST_SCALE_IN_PROGRESS:
            adjust_scale_tip.text = ""
            break
        case Enumerations.IBP_ADJUST_SCALE_OK:
            if(scaleRequestPending) {
                scaleRequestPending = false
                scaleRequestTimeout.stop()

                dsIbp.ibp1Setting.adjustScale = false
                adjust_scale_btn.checked = false
                adjust_scale_tip.text = ""

                if(ibp1Result.adjustHighScale > ibp1Result.adjustLowScale)
                    _setup.adjustScaleCallback(ibp1Result)
                else
                    dsIbp.emit_ibp1Setting()
            }
            break
        }

    }

    Component.onCompleted: {
        // GeneralSetting.menu.currentTabChanged.connect(tabChangeCallback)
        // init()

        dsIbp.ibp1ResultChanged.connect(ibpDataCallback)
        dsDevice.deviceSettingChanged.connect(demoCallback)
    }
    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
              //  console.log("Ibp1 Initialize")
            }
        }
    }
}
