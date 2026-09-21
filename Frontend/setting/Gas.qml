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

import "qrc:/setting/gas"

QtObject {
    id: root

    objectName: "GasSetting"
    property string name: qsTr("GAS Setup")+ mytrans.emptyString
    property string icon: "resp-config"
    property var tabs: [qsTr("Alarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:1
    property bool isOnInit: false

    property var buttons
    property var model
    property bool _asynchronous:false
    //item
    property var initialize
    property var alarm
    property var setup

    property int co2Unit: SettingsManager.getValue("gas/co2Unit",Enumerations.GAS_CO2_UNIT_V,Enumerations.QSETTING_TYPE_INT,"GAS")
    property int workMode: SettingsManager.getValue("gas/workMode",Enumerations.GAS_SENSOR_MODE_MEASUREMENT,Enumerations.QSETTING_TYPE_INT,"GAS")
    property int sweep: SettingsManager.getValue("gas/sweep",Enumerations.GAS_SWEEP_12_5,Enumerations.QSETTING_TYPE_INT,"GAS")
    property bool fillSignal: SettingsManager.getValue("gas/fillSignal",false,Enumerations.QSETTING_TYPE_BOOL,"GAS")
    property int scaleSignal: SettingsManager.getValue("gas/scaleSignal",Enumerations.GAS_SCALE_V_20,Enumerations.QSETTING_TYPE_INT,"GAS")
    property int waveForm: SettingsManager.getValue("gas/waveForm",Enumerations.GAS_WAVEFORM_CO2,Enumerations.QSETTING_TYPE_INT,"GAS")
    property int compensate: SettingsManager.getValue("gas/compensate",10,Enumerations.QSETTING_TYPE_INT,"GAS")
    property bool _compensateSyncedFromDevice: false
    property bool _zeroWasInProgress: false
    property int gasUnit: SettingsManager.getValue("gas/gasUnit",Enumerations.GAS_UNIT_V,Enumerations.QSETTING_TYPE_INT,"GAS")
    property int agent: SettingsManager.getValue("gas/agent",Enumerations.GAS_AGENT_ID_Halothane,Enumerations.QSETTING_TYPE_INT,"GAS")
    //Alarm
    property bool alarmEnabledEtCo2:SettingsManager.getValue("gas/alarm/alarmEnabledEtCo2",false,Enumerations.QSETTING_TYPE_BOOL,"GAS")
    property real highValueEtCo2:SettingsManager.getValue("gas/alarm/highValueEtCo2",10,Enumerations.QSETTING_TYPE_FLOAT,"GAS")
    property real lowValueEtCo2:SettingsManager.getValue("gas/alarm/lowValueEtCo2",1,Enumerations.QSETTING_TYPE_FLOAT,"GAS")
    property int levelEtCo2:SettingsManager.getValue("gas/alarm/levelEtCo2",1,Enumerations.QSETTING_TYPE_INT,"GAS")

    property bool alarmEnabledFiCo2:SettingsManager.getValue("gas/alarm/alarmEnabledFiCo2",false,Enumerations.QSETTING_TYPE_BOOL,"GAS")
    property real highValueFiCo2:SettingsManager.getValue("gas/alarm/highValueFiCo2",1,Enumerations.QSETTING_TYPE_FLOAT,"GAS")
    // property int lowValueFiCo2
    property int levelFiCo2:SettingsManager.getValue("gas/alarm/levelFiCo2",1,Enumerations.QSETTING_TYPE_INT,"GAS")

    property bool alarmEnabled:SettingsManager.getValue("resp/alarm/enable",false,Enumerations.QSETTING_TYPE_BOOL,"Resp")
    property int lowValue:SettingsManager.getValue("resp/alarm/lowValue",34,Enumerations.QSETTING_TYPE_INT,"Resp")
    property int highValue:SettingsManager.getValue("resp/alarm/highValue",36,Enumerations.QSETTING_TYPE_INT,"Resp")
    property int level:SettingsManager.getValue("resp/alarm/level",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Resp")

    property bool alarmEnabledApnea:SettingsManager.getValue("resp/alarm/enableapnea",false,Enumerations.QSETTING_TYPE_BOOL,"Resp")
    property int levelApnea:SettingsManager.getValue("resp/alarm/levelapnea",Enumerations.ALARM_LEVEL_2,Enumerations.QSETTING_TYPE_INT,"Resp")

    property int apneaDelay:SettingsManager.getValue("resp/alarm/apneaDelay",0,Enumerations.QSETTING_TYPE_INT,"Resp")
    property bool _apneaDelaySyncedFromDevice: false

    property var modelEtCo2_V: QConst.GAS_Alarm_EtCo2_V
    property var modelEtCo2_mmHg:QConst.GAS_Alarm_EtCo2_mmHg
    property var modelEtCo2_Kpa:QConst.GAS_Alarm_EtCo2_Kpa
    property var modelRR:QConst.RESP_ALARM
    property var modelFico2_V:QConst.GAS_Alarm_Fico2_V
    property var modelFico2_mmHg:QConst.GAS_Alarm_Fico2_mmHg
    property var modelFico2_Kpa:QConst.GAS_Alarm_Fico2_Kpa

    function init(){

        dsGas.gasSetting.co2Unit = co2Unit
        dsGas.gasSetting.sweep = sweep
        dsGas.gasSetting.scale = scaleSignal
        dsGas.gasSetting.waveform = waveForm
        dsGas.gasSetting.gasUnit = gasUnit
        dsGas.gasSetting.agent = agent
        dsGas.gasSetting.workMode = workMode
        dsGas.gasSetting.fillSignal = fillSignal

        // Compensate and apneaDelay are authoritative on the module: don't push our
        // (possibly stale) local value until we've read back the module's actual
        // current value.
        if (_compensateSyncedFromDevice) {
            dsGas.gasSetting.compensate = compensate
        }
        if (_apneaDelaySyncedFromDevice) {
            dsGas.gasSetting.apneaDelay = QConst.RESP_APNEADELAY[apneaDelay]
        }

        dsGas.emit_gasSetting()

        dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_EtCO2,alarmEnabledEtCo2)
        dsAlarm.alarmGasSetting.etCo2Low = lowValueEtCo2
        dsAlarm.alarmGasSetting.etCo2High = highValueEtCo2
        dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_EtCO2,levelEtCo2)

        dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_FiCO2,alarmEnabledFiCo2)
        dsAlarm.alarmGasSetting.fiCo2High = highValueFiCo2
        dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_FiCO2,levelFiCo2)

        dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_AWRR,alarmEnabled)
        dsAlarm.alarmGasSetting.awRRLow = lowValue
        dsAlarm.alarmGasSetting.awRRHigh = highValue
        dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_AWRR,level)

        dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_APNEA,alarmEnabledApnea)
        dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_APNEA,levelApnea)

        // Resp->
        dsAlarm.alarmGasSetting.apneaDelay = apneaDelay;
        dsAlarm.emit_alarmGasSetting()
    }

    function gasParamCallback(value){
        if(!_compensateSyncedFromDevice){
            var index = QConst.GASCompensate.indexOf(value.o2compensationconc)
            // اگر مقدار گزارش‌شده در لیست پیدا نشود، یعنی دستگاه در حالت Off است
            // (لیست: ["Off",30,40,...,100] -> تبدیل ایندکس نمایش به مقدار پروتکل)
            compensate = (index === -1 || index === 0)
                    ? Enumerations.GAS_O2_COMPENSATE_Off
                    : index - 1
            dsGas.gasSetting.compensate = compensate
            _compensateSyncedFromDevice = true
            SettingsManager.setValue("gas/compensate",compensate,"GAS")
        }

        if(!_apneaDelaySyncedFromDevice){
            var apneaIndex = QConst.RESP_APNEADELAY.indexOf(value.nobreathstimeoutvalue)
            if(apneaIndex !== -1){
                apneaDelay = apneaIndex
                dsGas.gasSetting.apneaDelay = value.nobreathstimeoutvalue
                _apneaDelaySyncedFromDevice = true
                SettingsManager.setValue("resp/alarm/apneaDelay",apneaIndex,"Resp")
            }
        }

        // Service status register (doc §3.12): bit0 = ZERO_DISAB, bit1 = ZERO_IN_PROGRESS
        var serviceStatusRegister = value.servicestatusregister
        var zeroDisabled    = (serviceStatusRegister & 0x01) !== 0
        var zeroInProgress  = (serviceStatusRegister & 0x02) !== 0

        zero_btn.enabled = !zeroDisabled && !zeroInProgress

        if (zeroInProgress) {
            zero_tip.color = Colors.theme.secondary
            zero_tip.textColor = Colors.dark
            zero_tip.text = qsTr("Zeroing...") + mytrans.emptyString
        } else if (_zeroWasInProgress) {
            // گذر از «در حال انجام» به «تمام‌شده» یعنی صفر کردن با موفقیت کامل شد
            zero_btn.checked = false
            zero_tip.color = "springgreen"
            zero_tip.textColor = Colors.dark
            zero_tip.text = qsTr("Zero Completed") + mytrans.emptyString
            zero_time.text = JSUtils.getFormattedDateTime("YYYY/MM/DD hh:mm:ss A")
        }

        _zeroWasInProgress = zeroInProgress
    }

    buttons: VisualItemModel {
        QWaitButton {
            id: zero_btn
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            defaultText: "Zero"
            opacity: enabled ? 1 : 0.5
            onCheckedChanged: {
                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                dsGas.gasSetting.zero = checked
                dsGas.emit_gasSetting()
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

    alarm: Alarm{
        co2Unit: root.co2Unit
    }
    setup: Setup{}

    model:VisualItemModel {
        TableModel {
            model: alarm
            headers: [qsTr("Name")+ mytrans.emptyString, qsTr("On/Off")+ mytrans.emptyString, qsTr("High")+ mytrans.emptyString, qsTr("Low")+ mytrans.emptyString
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

        dsGas.isGasChanged.connect(function() {
            // console.log("isGas: "+dsGas.isGas);
        })

        dsGas.gasResultChanged.connect(gasParamCallback)
    }
    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
               // console.log("Gas Initialize")
            }
        }
    }
}
