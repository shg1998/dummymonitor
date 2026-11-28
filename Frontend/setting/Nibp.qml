pragma Singleton

import QDateTime 1.0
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

import "qrc:/setting/nibp"

QtObject {
    objectName: "NibpSetting"
    property bool isActivated: false
    property string name: qsTr("NIBP Setup")+ mytrans.emptyString
    property string icon: "nibp-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]//, "Sequence"]
    property int count: tabs.length
    property int currentTabIndex:1
    property string msgError: ""
    property var var_NIBP_RANGE_MODEL: QConst.getNIBPAlarmRange(dsPatient.patientSetting.category)
    property bool _asynchronous:false
    property bool lock: start_btn.checked
    property bool queue: false
    //item
    property var initialize
    property var model
    property var buttons
    property var setup
    property var alarm

    property string nexttimeText: ""
    property string repetitionDisplay: ""
    property var statTimer: null
    //Setup
    property int unit:SettingsManager.getValue("nibp/unit",Enumerations.NIBP_UNIT_mmHg,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int initialPressure:SettingsManager.getValue("nibp/initialPressure",Enumerations.NIBP_INITIALPRESSURE_ADULT_140,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int interval: SettingsManager.getValue("nibp/interval", Enumerations.NIBP_INTERVL_MANUAL, Enumerations.QSETTING_TYPE_INT, "Nibp");

    property int intervalAutoTime:SettingsManager.getValue("nibp/intervalAutoTime",Enumerations.NIBP_INTERVAL_AUTO_TIME_5_MIN,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property bool showPr:SettingsManager.getValue("nibp/showPr",false,Enumerations.QSETTING_TYPE_BOOL,"Nibp")
    property int startMode:SettingsManager.getValue("nibp/startMode",Enumerations.NIBP_STARTMODE_INTERVAL,Enumerations.QSETTING_TYPE_INT,"Nibp")
    //alarm
    property bool nibpSYSEnabled:SettingsManager.getValue("nibp/alarm/sysenable",false,Enumerations.QSETTING_TYPE_BOOL,"Nibp")
    property int nibpSYSLow:SettingsManager.getValue("nibp/alarm/syslow",90,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int nibpSYSHigh:SettingsManager.getValue("nibp/alarm/syshigh",160,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int nibpSYSLevel:SettingsManager.getValue("nibp/alarm/syslevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Nibp")

    property bool nibpDIAEnabled:SettingsManager.getValue("nibp/alarm/diaenable",false,Enumerations.QSETTING_TYPE_BOOL,"Nibp")
    property int nibpDIALow:SettingsManager.getValue("nibp/alarm/dialow",50,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int nibpDIAHigh:SettingsManager.getValue("nibp/alarm/diahigh",90,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int nibpDIALevel:SettingsManager.getValue("nibp/alarm/dialevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Nibp")

    property bool nibpMAPEnabled:SettingsManager.getValue("nibp/alarm/mapenable",false,Enumerations.QSETTING_TYPE_BOOL,"Nibp")
    property int nibpMAPLow:SettingsManager.getValue("nibp/alarm/maplow",60,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int nibpMAPHigh:SettingsManager.getValue("nibp/alarm/maphigh",110,Enumerations.QSETTING_TYPE_INT,"Nibp")
    property int nibpMAPLevel:SettingsManager.getValue("nibp/alarm/maplevel",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Nibp")

    property var modelList:QConst.NIBP_ALARM_MODEL

    onLockChanged: {
        if(lock == false && queue == true){
            dsNibp.emit_nibpSetting()
        }
    }

    function init(){

        dsNibp.nibpSetting.unit = unit
        dsNibp.nibpSetting.initialPressure = initialPressure
        dsNibp.nibpSetting.interval = interval
        dsNibp.nibpSetting.intervalAutoTime = intervalAutoTime
        dsNibp.nibpSetting.showPr = showPr
        dsNibp.nibpSetting.startMode = startMode


        dsAlarm.alarmNibpSetting.nibpSYSLow = nibpSYSLow
        dsAlarm.alarmNibpSetting.nibpSYSHigh = nibpSYSHigh
        dsAlarm.alarmNibpSetting.nibpDIALow = nibpDIALow
        dsAlarm.alarmNibpSetting.nibpDIAHigh = nibpDIAHigh
        dsAlarm.alarmNibpSetting.nibpMAPLow = nibpMAPLow
        dsAlarm.alarmNibpSetting.nibpMAPHigh = nibpMAPHigh

        dsAlarm.setNibpEnable(Enumerations.ALARM_NIBP_ITEM_SETTING_S,nibpSYSEnabled)
        dsAlarm.setNibpEnable(Enumerations.ALARM_NIBP_ITEM_SETTING_D,nibpDIAEnabled)
        dsAlarm.setNibpEnable(Enumerations.ALARM_NIBP_ITEM_SETTING_M,nibpMAPEnabled)

        dsAlarm.setNibpLevel(Enumerations.ALARM_NIBP_ITEM_SETTING_S,nibpSYSLevel)
        dsAlarm.setNibpLevel(Enumerations.ALARM_NIBP_ITEM_SETTING_D,nibpDIALevel)
        dsAlarm.setNibpLevel(Enumerations.ALARM_NIBP_ITEM_SETTING_M,nibpMAPLevel)


        dsAlarm.emit_alarmNibpSetting()
    }
    function getFilteredValues(min, max) {
        return modelList.filter(val => val >= min && val <= max);
    }
    function updateModel(comboBox, newModel, oldValue) {
        comboBox.model = newModel;
        let index = newModel.indexOf(oldValue);
        comboBox.currentIndex = index !== -1 ? index : 0;  // اگر مقدار قبلی موجود نیست، مقدار اول انتخاب شود
    }

    function startCallback() {



        if (dsNibp.start) {
            dsNibp.nibpSetting.state = Enumerations.NIBP_STATE_START
            dsNibp.emit_nibpSetting()
            //stat_btn.enabled = false
            start_btn.checked = true
            if(interval === Enumerations.NIBP_INTERVL_STAT){
                start_btn.repetition = 0;
                start_btn.statTime = new Date();
                updateTimer.start()
            }


        } else {
            if (dsNibp.nibpSetting.state !== Enumerations.NIBP_STATE_NO_ACTION) {
                dsNibp.nibpSetting.state = Enumerations.NIBP_STATE_STOP
                dsNibp.emit_nibpSetting()
            }
            start_btn.checked = false
            updateTimer.stop()
        }
    }

    function initPressureCallback() {
        if (dsPatient.patientSetting.category === Enumerations.PATIENT_MODE_ADULT)
            initialPressure.model = QConverter.nibpPressureAdultToList()
        else
            initialPressure.model = QConverter.nibpPressureNeoToList()
    }

    function nibpRtcpDataCallback(nibpRtcpResult) {
        std_tip.text = " " + qsTr("Cuff")+ mytrans.emptyString + " : %1 ".arg(nibpRtcpResult.pressure)

    }


    function nibpDataCallback(nibpResult) {


        switch (dsNibp.nibpSetting.state) {
            //        case Enumerations.NIBP_STATE_RESET:
            //            dsNibp.nibpSetting.state = Enumerations.NIBP_STATE_NO_ACTION
            //            dsNibp.emit_nibpSetting()
            //            start_btn.enabled = true
            //            stat_btn.enabled = true
            //            break
        case Enumerations.NIBP_STATE_START:
            if(interval ===   Enumerations.NIBP_INTERVL_MANUAL){
                dsNibp.nibpSetting.state = Enumerations.NIBP_STATE_NO_ACTION
                dsNibp.emit_nibpSetting()
                start_btn.checked = false
            }else if(interval === Enumerations.NIBP_INTERVL_AUTO){
                // console.log(SystemDateTime.getDate(nibpResult.nextTime))
                nexttimeText = Qt.formatDateTime(nibpResult.nextTime, "hh:mm:ss")


            }
            else if(interval === Enumerations.NIBP_INTERVL_STAT){
//                let currentTime = new Date();
//                let  timeDifference = currentTime - start_btn.statTime;
//                let remainingTime = (5 * 60 * 1000) - timeDifference;

//                if(remainingTime <= 0){
//                    dsNibp.nibpSetting.state = Enumerations.NIBP_STATE_NO_ACTION
//                    dsNibp.emit_nibpSetting()
//                    start_btn.checked = false
//                    start_btn.statTime = null;
//                }
//                    let minutes = Math.floor(remainingTime / 60000);
//                    let seconds = Math.floor((remainingTime % 60000) / 1000);

                    start_btn.repetition += 1
//                    repetitionDisplay = start_btn.repetition + " "+ "%1:%2".arg(minutes).arg(seconds.toString().padStart(2, "0"))
//                    statTipID.text = "Repeition : %1".arg(start_btn.repetition)



            }

            break
        }

        if (nibpResult.moduleStatus === Enumerations.NIBP_MODULE_STATUS_ERROR) {
            if (nibpResult.msgError !== Enumerations.NIBP_ERROR_MESSAGE_N0_ERROR) {
                msgError = QConverter.nibpErrorMessageToString(
                            nibpResult.msgError)
                if (nibpResult.msgError !== Enumerations.NIBP_ERROR_MESSAGE_USER_STOP)
                    error_tip.show(msgError)
                start_btn.forceStop()
            }
        }

        if (nibpResult.moduleStatus === Enumerations.NIBP_MODULE_STATUS_NO_ERROR_NOT_AUTOSTART) {
            msgError = ""
        }
    }

    buttons: VisualItemModel {
        QDRButton {
            id: start_btn
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            text: checked ? qsTr("NIBP STOP")+ mytrans.emptyString : qsTr("NIBP START")+ mytrans.emptyString
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            visible: !GeneralSetting.menu.isMainMenu
            waiting: false
            duration: 500
            checked: dsNibp.nibpSetting.state === Enumerations.NIBP_STATE_START
            // low battery: dsNibp refuses the start and main.qml shows the big message, so release the button
            Connections {
                target: dsNibp
                function onStartRejectedLowBattery() {
                    if (start_btn.checked && !dsNibp.start)
                        start_btn.checked = false
                }
            }

            Component.onCompleted: {
                dsNibp.start = dsNibp.nibpSetting.state === Enumerations.NIBP_STATE_START
            }
            property int repetition: 0
            property var statTime
            ToolTip {
                id: std_tip
                visible: start_btn.checked
                font.pixelSize: 20
                color: Colors.theme.background
            }

            ToolTip {
                id: error_tip
                text: ""
                font.pixelSize: 20
                timeout: 2000
                color: Colors.theme.background
                Component.onCompleted: hide()
            }
            ToolTip {
                id: statTipID
                visible: start_btn.checked && interval==Enumerations.NIBP_INTERVL_STAT
                font.pixelSize: 20
                color: Colors.theme.background
            }

            onCheckedChanged: {
                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                // console.log("btn start change")
                if (dsNibp.start !== checked) {
                    dsNibp.start = checked
                }
               // startCallback()
                std_tip.text = 0;
            }
            onFinished: {
                //  stat_btn.enabled = true
            }
            Timer {
                id: waitingTimer
                interval: 5000
                repeat: false
                onTriggered: {
                    start_btn.waiting = false
                }
            }
            function wait(){
                start_btn.waiting = true
                waitingTimer.start();
            }

        }

        QText{
            id: nexttime
            visible: interval === Enumerations.NIBP_INTERVL_AUTO && start_btn.checked
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            text: qsTr("Next Time")+ mytrans.emptyString + ": "+nexttimeText
        }
        QText{
            id: repetitiontxt
            visible: interval === Enumerations.NIBP_INTERVL_STAT && start_btn.checked
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            text: qsTr("Repetition")+ mytrans.emptyString + ": "+repetitionDisplay
        }
        Timer {
            id: updateTimer
            interval: 1000 // هر ثانیه یک بار
            repeat: true
            running: false

            onTriggered: {
                let currentTime = new Date()
                let timeDifference = currentTime - start_btn.statTime
                let remainingTime = (5 * 60 * 1000) - timeDifference

                if (remainingTime <= 0) {
                    dsNibp.nibpSetting.state = Enumerations.NIBP_STATE_NO_ACTION
                    dsNibp.emit_nibpSetting()
                    start_btn.checked = false
                    start_btn.statTime = null
                    updateTimer.stop()
                    repetitionDisplay = qsTr("Finished")+ mytrans.emptyString
                } else {
                    let minutes = Math.floor(remainingTime / 60000)
                    let seconds = Math.floor((remainingTime % 60000) / 1000)
                    repetitionDisplay = start_btn.repetition + "  -  " + qsTr("RemainingTime")+ mytrans.emptyString + ":" +
                                        "%1:%2".arg(minutes).arg(seconds.toString().padStart(2, "0"))
                }
            }
        }


    }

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

                            loadedItem.sysEnabledValue = nibpSYSEnabled
                            loadedItem.sysLowValue = nibpSYSLow
                            loadedItem.sysHighValue = nibpSYSHigh
                            loadedItem.sysLevelValue = nibpSYSLevel
                            loadedItem.diaEnabledValue = nibpDIAEnabled
                            loadedItem.diaLowValue = nibpDIALow
                            loadedItem.diaHighValue = nibpDIAHigh
                            loadedItem.diaLevelValue = nibpDIALevel
                            loadedItem.mapEnabledValue = nibpMAPEnabled
                            loadedItem.mapLowValue = nibpMAPLow
                            loadedItem.mapHighValue = nibpMAPHigh
                            loadedItem.mapLevelValue = nibpMAPLevel

                            loadedItem.sysEnabledChanged.connect(function() {
                                nibpSYSEnabled = loadedItem.sysEnabled
                                dsAlarm.setNibpEnable(Enumerations.ALARM_NIBP_ITEM_SETTING_S,nibpSYSEnabled)
                                dsAlarm.emit_alarmNibpSetting()
                                SettingsManager.setValue("nibp/alarm/sysenable",nibpSYSEnabled,"Nibp")
                            });

                            loadedItem.sysLevelChanged.connect(function() {
                                nibpSYSLevel = loadedItem.sysLevel
                                dsAlarm.setNibpLevel(Enumerations.ALARM_NIBP_ITEM_SETTING_S,nibpSYSLevel)
                                dsAlarm.emit_alarmNibpSetting()
                                SettingsManager.setValue("nibp/alarm/syslevel",nibpSYSLevel,"Nibp")
                            });
                            loadedItem.diaEnabledChanged.connect(function() {
                                nibpDIAEnabled = loadedItem.diaEnabled
                                dsAlarm.setNibpEnable(Enumerations.ALARM_NIBP_ITEM_SETTING_D,nibpDIAEnabled)
                                dsAlarm.emit_alarmNibpSetting()
                                SettingsManager.setValue("nibp/alarm/diaenable",nibpDIAEnabled,"Nibp")
                            });

                            loadedItem.diaLevelChanged.connect(function() {
                                nibpDIALevel = loadedItem.diaLevel
                                dsAlarm.setNibpLevel(Enumerations.ALARM_NIBP_ITEM_SETTING_D,nibpDIALevel)
                                dsAlarm.emit_alarmNibpSetting()
                                SettingsManager.setValue("nibp/alarm/dialevel",nibpDIALevel,"Nibp")
                            });
                            loadedItem.mapEnabledChanged.connect(function() {
                                nibpMAPEnabled = loadedItem.mapEnabled
                                dsAlarm.setNibpEnable(Enumerations.ALARM_NIBP_ITEM_SETTING_M,nibpMAPEnabled)
                                dsAlarm.emit_alarmNibpSetting()
                                SettingsManager.setValue("nibp/alarm/mapenable",nibpMAPEnabled,"Nibp")
                            });

                            loadedItem.mapLevelChanged.connect(function() {
                                nibpMAPLevel = loadedItem.mapLevel
                                dsAlarm.setNibpLevel(Enumerations.ALARM_NIBP_ITEM_SETTING_M,nibpMAPLevel)
                                dsAlarm.emit_alarmNibpSetting()
                                SettingsManager.setValue("nibp/alarm/maplevel",nibpMAPLevel,"Nibp")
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
            Connections {
                target:setupLoader
                function onStatusChanged() {
                    if (setupLoader.status === Loader.Ready) {
                        var loadedItem = setupLoader.item;
                        if (loadedItem) {

                            loadedItem.unitValue = unit
                            loadedItem.initialPressureValue = initialPressure
                            loadedItem.intervalValue = interval
                            loadedItem.intervalAutoTimeValue = intervalAutoTime
                            loadedItem.showPrValue = showPr
                            loadedItem.startModeValue = startMode

                            loadedItem.unitChanged.connect(function() {
                                unit = loadedItem.unit
                                dsNibp.nibpSetting.unit = unit
                                SettingsManager.setValue("nibp/unit",unit,"Nibp")
                                dsNibp.emit_nibpSetting()
                            });
                            loadedItem.initialPressureChanged.connect(function() {
                                initialPressure = loadedItem.initialPressure
                                dsNibp.nibpSetting.initialPressure = initialPressure
                                SettingsManager.setValue("nibp/initialPressure",initialPressure,"Nibp")
                                if(!lock){
                                    dsNibp.emit_nibpSetting()
                                    start_btn.wait()
                                }else{
                                    queue = true
                                }

                            });
                            loadedItem.intervalChanged.connect(function() {
                                // console.log("intervalValue: "+loadedItem.interval)
                                interval = loadedItem.interval
                                dsNibp.nibpSetting.interval = interval
                                SettingsManager.setValue("nibp/interval",interval,"Nibp")
                                if(!lock){
                                    dsNibp.emit_nibpSetting()
                                }else{
                                    queue = true
                                }
                            });
                            loadedItem.intervalAutoTimeChanged.connect(function() {
                                intervalAutoTime = loadedItem.intervalAutoTime
                                dsNibp.nibpSetting.intervalAutoTime = intervalAutoTime
                                SettingsManager.setValue("nibp/intervalAutoTime",intervalAutoTime,"Nibp")
                                if(!lock){
                                    dsNibp.emit_nibpSetting()
                                }else{
                                    queue = true
                                }
                            });
                            loadedItem.showPrChanged.connect(function() {
                                showPr = loadedItem.showPr
                                dsNibp.nibpSetting.showPr = showPr
                                SettingsManager.setValue("nibp/showPr",showPr,"Nibp")
                                dsNibp.emit_nibpSetting()
                            });
                            loadedItem.startModeChanged.connect(function() {
                                startMode = loadedItem.startMode
                                dsNibp.nibpSetting.startMode = startMode
                                SettingsManager.setValue("nibp/startMode",startMode,"Nibp")
                                if(!lock){
                                    dsNibp.emit_nibpSetting()
                                }else{
                                    queue = true
                                }
                            });
                        }
                    }
                }
            }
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
        dsNibp.nibpResultChanged.connect(nibpDataCallback)
        dsNibp.nibpRtcpResultChanged.connect(nibpRtcpDataCallback)
        dsPatient.patientSettingChanged.connect(initPressureCallback)
        dsNibp.startChanged.connect(function(newVal) {
            startCallback()
        })

    }

    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
               // console.log("Nibp Initialize")
            }
        }
    }
}
