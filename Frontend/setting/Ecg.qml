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
import Qt.labs.settings 1.0

import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/src/js/utilitis.js" as JSUtils

import "qrc:/setting/ecg"


QtObject {
    id: ecgSetting
    objectName: "Ecg"
    property bool isActivated: false
    property string name: qsTr("ECG Setup")+ mytrans.emptyString
    property string icon: "ecg-config"
    property var tabs: [qsTr("ECG")+ mytrans.emptyString, qsTr("Arrhythmia")+ mytrans.emptyString, qsTr("ST")+ mytrans.emptyString]
    property bool isOnInit: false
    property bool isRoleAdmin: false
    property int count: tabs.length
    property int currentTabIndex: 0
    property var model
    property var buttons
    property bool isInitMode: false
    property var arr_alarm
    property var initialize
    property var threshold
    property var morethreshold
    property var ecg_alarm
    property var ecg_setup
    property var ecg_moreLead
    property bool all_enabled: false
    property int ecgCurrentIndex: 1
    property int arrhythmiaCurrentIndex: 1
    property int stCurrentIndex: 1

    property var stAlarm
    property var stSetup
    property var stAdjust

    property bool _asynchronous:false
    property bool loaded: false


    //EcgSetup
    property int wire:Enumerations.ECG_WIRE_3
    property int lead:Enumerations.ECG_LEAD_II
    property int gain
    property int sweep:1//25
    property int source
    property int filter
    property bool paceDetect
    property bool noiseDetect
    property bool smartLead
    property int analysisMode

    //ECGAlarm
    property bool enabled_hr_pr
    property int tachyRate:120
    property int bradyRate:50
    property int level_hr_pr
    property bool enabled_extreme_tachy
    property int extremeTachyRate:160
    property int level_extreme_tachy
    property bool enabled_extreme_brady
    property int extremeBradyRate:35
    property int level_extreme_brady



    //MoreThreshold
    property int vBradyPvcs:5
    property int vTachPvcs:6
    property int vBradyRate:40
    property int vTachRate:130

    //ArrAlarm
    property bool enabled_systole
    property int level_systole
    property bool enabled_vfib_vtach
    property int level_vfib_vtach
    property bool enabled_vtach
    property int level_vtach
    property bool enabled_vent_brady
    property int level_vent_brady
    // property bool enabled_extreme_tachy:SettingsManager.getValue("ecg/arralarm/extreme_tachy_enabled",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    // property int level_extreme_tachy:SettingsManager.getValue("ecg/arralarm/extreme_tachy_level",Enumerations.ALARM_LEVEL_1,Enumerations.QSETTING_TYPE_INT,"Ecg")
    // property bool enabled_extreme_brady:SettingsManager.getValue("ecg/arralarm/extreme_brady_enabled",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    // property int level_extreme_brady:SettingsManager.getValue("ecg/arralarm/extreme_brady_level",Enumerations.ALARM_LEVEL_1,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_ront
    property int level_ront
    property bool enabled_run_pvcs
    property int level_run_pvcs
    property bool enabled_couplet
    property int level_couplet
    property bool enabled_multiform_pvc
    property int level_multiform_pvc
    property bool enabled_pvc
    property int level_pvc
    property bool enabled_bigeminy
    property int level_bigeminy
    property bool enabled_trigeminy
    property int level_trigeminy
    property bool enabled_tachy
    property int level_tachy
    property bool enabled_brady
    property int level_brady
    property bool enabled_pacer_not_capture
    property int level_pacer_not_capture
    property bool enabled_pacer_not_pacing
    property int level_pacer_not_pacing
    property bool enabled_missed_beat
    property int level_missed_beat
    property bool enabled_nonsusVtach
    property int level_nonsusVtach
    property bool enabled_ventRhythm
    property int level_ventRhythm
    property bool enabled_pause
    property int level_pause
    property bool enabled_irrRhythm
    property int level_irrRhythm
    property bool enabled_afib
    property int level_afib
    property bool enabled_pvcsPerMin
    property int level_pvcsPerMin
    property bool enabled_pausesPerMin
    property int level_pausesPerMin

    //ArrThreshold
    property int asystoleDelay
    property int multiformWindow
    //extremeTachyRate
    property int pvcPerMinCount
    //tachyRate
    property int pausePerMinCount
    //bradyRate
    property real pauseThreshold
    //extremeBradyRate
    property int aFibIrrEndTime

    //STAlarm
    property bool enabled_lead_I:SettingsManager.getValue("ecg/st/alarm/enabled_lead_I",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_I:SettingsManager.getValue("ecg/st/alarm/high_lead_I",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_I:SettingsManager.getValue("ecg/st/alarm/low_lead_I",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_I:SettingsManager.getValue("ecg/st/alarm/level_lead_I",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_II:SettingsManager.getValue("ecg/st/alarm/enabled_lead_II",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_II:SettingsManager.getValue("ecg/st/alarm/high_lead_II",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_II:SettingsManager.getValue("ecg/st/alarm/low_lead_II",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_II:SettingsManager.getValue("ecg/st/alarm/level_lead_II",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_III:SettingsManager.getValue("ecg/st/alarm/enabled_lead_III",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_III:SettingsManager.getValue("ecg/st/alarm/high_lead_III",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_III:SettingsManager.getValue("ecg/st/alarm/low_lead_III",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_III:SettingsManager.getValue("ecg/st/alarm/level_lead_III",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_aVR:SettingsManager.getValue("ecg/st/alarm/enabled_lead_aVR",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_aVR:SettingsManager.getValue("ecg/st/alarm/high_lead_aVR",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_aVR:SettingsManager.getValue("ecg/st/alarm/low_lead_aVR",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_aVR:SettingsManager.getValue("ecg/st/alarm/level_lead_aVR",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_aVL:SettingsManager.getValue("ecg/st/alarm/enabled_lead_aVL",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_aVL:SettingsManager.getValue("ecg/st/alarm/high_lead_aVL",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_aVL:SettingsManager.getValue("ecg/st/alarm/low_lead_aVL",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_aVL:SettingsManager.getValue("ecg/st/alarm/level_lead_aVL",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_aVF:SettingsManager.getValue("ecg/st/alarm/enabled_lead_aVF",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_aVF:SettingsManager.getValue("ecg/st/alarm/high_lead_aVF",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_aVF:SettingsManager.getValue("ecg/st/alarm/low_lead_aVF",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_aVF:SettingsManager.getValue("ecg/st/alarm/level_lead_aVF",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_V1:SettingsManager.getValue("ecg/st/alarm/enabled_lead_V1",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_V1:SettingsManager.getValue("ecg/st/alarm/high_lead_V1",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_V1:SettingsManager.getValue("ecg/st/alarm/low_lead_V1",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_V1:SettingsManager.getValue("ecg/st/alarm/level_lead_V1",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_V2:SettingsManager.getValue("ecg/st/alarm/enabled_lead_V2",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_V2:SettingsManager.getValue("ecg/st/alarm/high_lead_V2",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_V2:SettingsManager.getValue("ecg/st/alarm/low_lead_V2",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_V2:SettingsManager.getValue("ecg/st/alarm/level_lead_V2",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_V3:SettingsManager.getValue("ecg/st/alarm/enabled_lead_V3",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_V3:SettingsManager.getValue("ecg/st/alarm/high_lead_V3",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_V3:SettingsManager.getValue("ecg/st/alarm/low_lead_V3",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_V3:SettingsManager.getValue("ecg/st/alarm/level_lead_V3",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_V4:SettingsManager.getValue("ecg/st/alarm/enabled_lead_V4",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_V4:SettingsManager.getValue("ecg/st/alarm/high_lead_V4",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_V4:SettingsManager.getValue("ecg/st/alarm/low_lead_V4",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_V4:SettingsManager.getValue("ecg/st/alarm/level_lead_V4",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_V5:SettingsManager.getValue("ecg/st/alarm/enabled_lead_V5",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_V5:SettingsManager.getValue("ecg/st/alarm/high_lead_V5",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_V5:SettingsManager.getValue("ecg/st/alarm/low_lead_V5",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_V5:SettingsManager.getValue("ecg/st/alarm/level_lead_V5",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property bool enabled_lead_V6:SettingsManager.getValue("ecg/st/alarm/enabled_lead_V6",false,Enumerations.QSETTING_TYPE_BOOL,"Ecg")
    property int high_lead_V6:SettingsManager.getValue("ecg/st/alarm/high_lead_V6",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int low_lead_V6:SettingsManager.getValue("ecg/st/alarm/low_lead_V6",0,Enumerations.QSETTING_TYPE_INT,"Ecg")
    property int level_lead_V6:SettingsManager.getValue("ecg/st/alarm/level_lead_V6",0,Enumerations.QSETTING_TYPE_INT,"Ecg")


    //STAdjust
    property int jShift
    property int isoShift
    property int stOffset
    property bool stAutoAdjust
    //STSrtup
    property bool stAnalyze


    property var modelExtremeTachBrady: QConst.EXTREME_TACHY_BRADY.slice(0,QConst.EXTREME_TACHY_BRADY.length)

    function getFilteredExtremeTachBrady(min, max) {
        return modelExtremeTachBrady.filter(val => val >= min && val <= max);
    }

    function levelTachyBradyCallback(level) {
        level_hr_pr = level
        ecgAlarm.updatelevel_hr_pr(level);
        dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR,level_hr_pr)
        // dsAlarm.emit_alarmEcgSetting()
        SettingsManager.setValue("ecg/alarm/level_hr_pr",level_hr_pr,"Ecg")

        level_tachy = level
        arrAlarm.updatelevel_hr_pr(level);
        dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy,level_tachy)
        // dsAlarm.emit_alarmEcgSetting()
        SettingsManager.setValue("ecg/arralarm/tachy_level",level_tachy,"Ecg")

        level_brady = level
        arrAlarm.updatelevel_hr_pr(level);
        dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady,level_brady)
        dsAlarm.emit_alarmEcgSetting()
        SettingsManager.setValue("ecg/arralarm/brady_level",level_brady,"Ecg")
    }


    function lethalsOnlyCallback() {
        enabled_systole = true
        enabled_vfib_vtach = true
        enabled_vtach = true
        enabled_vent_brady = true
        enabled_extreme_brady = true
        enabled_extreme_tachy = true
        enabled_extreme_brady = true
        enabled_extreme_tachy = true

        enabled_ront = false
        enabled_multiform_pvc = false
        enabled_pvc = false
        enabled_bigeminy = false
        enabled_tachy = false
        enabled_brady = false
        enabled_missed_beat = false
        enabled_pausesPerMin = false
        enabled_run_pvcs = false
        enabled_couplet = false
        enabled_trigeminy = false
        enabled_pacer_not_capture = false
        enabled_pacer_not_pacing = false
        enabled_nonsusVtach = false
        enabled_ventRhythm = false
        enabled_pause = false
        enabled_irrRhythm = false
        enabled_afib = false
        enabled_pvcsPerMin = false

        arrAlarm.applyArrEnables()
    }

    // ST alarm All On / All Off: every lead switch, saved like the single switches in STAlarm
    function stAllEnableCallback(enabled) {
        var leads = ["I", "II", "III", "aVR", "aVL", "aVF", "V1", "V2", "V3", "V4", "V5", "V6"]
        for (var i = 0; i < leads.length; ++i) {
            ecgSetting["enabled_lead_" + leads[i]] = enabled
            SettingsManager.setValue("ecg/st/alarm/enabled_lead_" + leads[i], enabled, "Ecg")
        }
        stalarm.applyStAlarms()
    }

    function findMissingIndex(arr) {
        let n = 12
        let expectedSum = (n * (n - 1)) / 2
        let total = arr.reduce(
                (accumulator, currentValue) => accumulator + currentValue, 0)
        return expectedSum - total
    }

    function leadCallBack(changed_lead, choose, last_index) {
        var current_indexs = [lead, lead2, lead3, lead4, lead5, lead6, lead7, lead8, lead9, lead10, lead11, lead12]
        var finded_lead = 0

        if (last_index !== -1) {
            current_indexs.filter(function (currentIndex, lead) {
                if (currentIndex === choose && lead !== changed_lead - 1) {
                    finded_lead = lead
                }
            })

            switch (finded_lead) {
            case 0:
                lead = last_index
                break
            case 1:
                lead2 = last_index
                break
            case 2:
                lead3 = last_index
                break
            case 3:
                lead4 = last_index
                break
            case 4:
                lead5 = last_index
                break
            case 5:
                lead6 = last_index
                break
            case 6:
                lead7 = last_index
                break
            case 7:
                lead8 = last_index
                break
            case 8:
                lead9 = last_index
                break
            case 9:
                lead10 = last_index
                break
            case 10:
                lead11 = last_index
                break
            case 11:
                lead12 = last_index
                break
            }
        }
    }


    arr_alarm:  ArrAlarm {id: arrAlarm}

    threshold: ArrThreshold{id: arrThreshold}

    ecg_alarm: EcgAlarm{id: ecgAlarm}

    ecg_setup: EcgSetup{id: ecgSetup}

    // stAdjust:  STAdjust{ id: _stadjust}

    //  ecg_moreLead: EcgMoreLeads{id: ecgMoreLeads}

    buttons: VisualItemModel {

        QWaitButton {
            id: learn_btn
            property bool lastState: false
            property bool canRelearn: true
            enabled: canRelearn
            opacity: enabled ? 1 : 0.7
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            delayText: qsTr("Learning")+ mytrans.emptyString
            defaultText: qsTr("Relearn")+ mytrans.emptyString
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                dsEcg.ecgSetting.relearn = Enumerations.ECG_RELEARN_ACTIVE
                // saveCallback()
                dsEcg.emit_ecgSetting()
            }
            onLastStateChanged: {
                learn_btn.checked = lastState
                if (lastState === false && learn_btn.canRelearn) {
                    learn_btn.enabled = true
                    learn_btn.opacity = 1
                } else {
                    learn_btn.enabled = false
                    learn_btn.opacity = 0.7
                }
                dsEcg.ecgSetting.relearn = Enumerations.ECG_RELEARN_DEACTIVE
                // saveCallback()
                dsEcg.emit_ecgSetting()


            }

            Connections {
                target: dsEcg
                function onEcgParamResultChanged(value) {
                    learn_btn.lastState = value.learningEcg
                }

                function onCanRelearnChanged(newCanRelearn) {
                    learn_btn.canRelearn = !newCanRelearn
                    if (learn_btn.canRelearn === true) {
                        learn_btn.enabled = true
                        learn_btn.opacity = 1
                    } else {
                        learn_btn.enabled = false
                        learn_btn.opacity = 0.7
                    }
                }


            }
        }

        Button {
            id: all_on_btn
            text: qsTr("All On")+ mytrans.emptyString
            visible:
            GeneralSetting.menu.currentTab === tabs[1]
            && arrhythmiaTabLoader.active
            && arrhythmiaTabLoader.item
            && arrhythmiaTabLoader.item.currentIndex === 0
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23

            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                all_enabled = true
                arrAlarm.extremeEnableCallback()
                // saveCallback()
            }
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
        }

        Button {
            // BUG : fix mutli emit when switch on/off enable buttons
            id: all_off_btn
            text: qsTr("All Off")+ mytrans.emptyString
            visible:
            GeneralSetting.menu.currentTab === tabs[1]
            && arrhythmiaTabLoader.active
            && arrhythmiaTabLoader.item
            && arrhythmiaTabLoader.item.currentIndex === 0
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            checkable: true

            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0

            ToolTip {
                id: all_of_tip
                text: qsTr("test tooltip")+ mytrans.emptyString
                visible: parent.checked
                font.pixelSize: 18
                margins: 10
                padding: 8
                textColor: Colors.white
                color: Qt.lighter(Colors.theme.action, 1.1)
                onClosed: all_off_btn.checked = false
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

                                all_enabled = false
                                all_of_tip.close()
                                arrAlarm.extremeEnableCallback()
                                // saveCallback()
                            }
                        }
                        Button {
                            text: qsTr("Cancel")+ mytrans.emptyString
                            font.pixelSize: 23
                            onClicked: {

                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                all_of_tip.close()
                                //saveCallback()
                            }
                        }
                    }
                }
            }
        }

        Button {
            id: lethals_only_btn
            visible:
            GeneralSetting.menu.currentTab === tabs[1]
            && arrhythmiaTabLoader.active
            && arrhythmiaTabLoader.item
            && arrhythmiaTabLoader.item.currentIndex === 0
            text: qsTr("Lethals Only")+ mytrans.emptyString
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                lethalsOnlyCallback()
                // saveCallback()
            }
        }

        Button {
            id: all_on_st
            visible:
            GeneralSetting.menu.currentTab === tabs[2]
            && stTabLoader.active
            && stTabLoader.item
            && stTabLoader.item.currentIndex === 0
            text: qsTr("All on")+ mytrans.emptyString
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                stAllEnableCallback(true)
            }
        }

        Button {
            id: all_off_st
            visible:
            GeneralSetting.menu.currentTab === tabs[2]
            && stTabLoader.active
            && stTabLoader.item
            && stTabLoader.item.currentIndex === 0
            text: qsTr("All Off")+ mytrans.emptyString
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 23
            opacity: visible ? 1 : 0
            scale: visible ? 1 : 0
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                stAllEnableCallback(false)
            }
        }


    }

    stAlarm: STAlarm{id: stalarm}

    stSetup: STSetup{id: stsetup}

    model: VisualItemModel {

        Loader {
            id: ecgTabLoader
            asynchronous: _asynchronous
            sourceComponent: Component {
                VerticalTabView {
                    id: ecgTab
                    // moreLead: wire !== Enumerations.ECG_WIRE_3 ? true : false
                    tabNames: [qsTr("ALarm")+ mytrans.emptyString
                        , qsTr("Setup")+ mytrans.emptyString/*, "More\nLeads"*/]
                    currentIndex: ecgCurrentIndex
                    onCurrentIndexChanged:
                    ecgCurrentIndex = currentIndex
                    model: [
                        Loader {
                            id: ecgTabAlarmTabLoader
                            asynchronous: _asynchronous
                            sourceComponent:
                                TableModel {
                                model: ecg_alarm
                                headers: [qsTr("Name")+ mytrans.emptyString, qsTr("On/Off")+ mytrans.emptyString
                                    , qsTr("High")+ mytrans.emptyString, qsTr("Low")+ mytrans.emptyString
                                    , qsTr("Priority")+ mytrans.emptyString, qsTr("Outputs") +  mytrans.emptyString]
                                headerSpace: width / 9
                                spacing: 20
                                light: true
                            }
                            onStatusChanged: {
                                if (status === Loader.Ready) {
                                    ecgAlarm.syncRates()
                                }
                            }
                        },
                        Loader {
                            id: ecgTabSetupTabLoader
                            asynchronous: _asynchronous
                            sourceComponent:
                                TableModel {
                                model: ecg_setup
                                headers: []
                                visibleHeader: false
                                headerSpace: width / 4.4
                                spacing: 25
                            }},
                        Loader {
                            id: ecgTabMoreLeadsTabLoader
                            asynchronous: _asynchronous
                            sourceComponent:
                                TableModel {
                                model: ecg_moreLead
                                headers: []
                                visibleHeader: false
                                headerSpace: width / 4.4
                                spacing: 25
                            }
                        }]

                    //                    states: [
                    //                        State {
                    //                            name: qsTr("ALarm")+ mytrans.emptyString
                    //                            when: ecgTab.currentIndex === 0
                    //                            PropertyChanges { target: lethals_only_btn; visible: false }
                    //                            PropertyChanges { target: all_off_btn; visible: false }
                    //                            PropertyChanges { target: all_on_btn; visible: false }
                    //                            PropertyChanges { target: all_on_st; visible: false }
                    //                            PropertyChanges { target: all_off_st; visible: false }
                    //                        },
                    //                        State {
                    //                            name: qsTr("Setup")+ mytrans.emptyString
                    //                            when: ecgTab.currentIndex === 1
                    //                            PropertyChanges { target: lethals_only_btn; visible: false }
                    //                            PropertyChanges { target: all_off_btn; visible: false }
                    //                            PropertyChanges { target: all_on_btn; visible: false }
                    //                            PropertyChanges { target: all_on_st; visible: false }
                    //                            PropertyChanges { target: all_off_st; visible: false }
                    //                        }
                    //                    ]

                }


            }
        }
        Loader {
            id: arrhythmiaTabLoader
            asynchronous: _asynchronous
            sourceComponent: Component {
                VerticalTabView {
                    id: arrhythmiaTab
                    tabNames: ["ALarm", "Threshold", "More Threshold"]
                    currentIndex: arrhythmiaCurrentIndex
                    onCurrentIndexChanged:
                    arrhythmiaCurrentIndex = currentIndex

                    model: [
                        Loader {
                            id: arrhythmiaTabAlarmTabLoader
                            asynchronous: _asynchronous
                            sourceComponent:
                                TableModel {
                                model: arr_alarm
                                headers: [qsTr("Name")+mytrans.emptyString
                                    , qsTr("On/Off") + mytrans.emptyString
                                    , qsTr("Priority")+mytrans.emptyString
                                    , qsTr("Outputs")+mytrans.emptyString]
                                headerSpace: width / 5
                                light: true

                            }

                        },
                        Loader {
                            id: arrhythmiaTabThresholdTabLoader
                            asynchronous: _asynchronous
                            sourceComponent:
                                TableModel {
                                model: threshold
                                headers: []
                                visibleHeader: false
                                headerSpace: width / 4.4
                                spacing: 25
                            }
                            onStatusChanged: {
                                if (status === Loader.Ready) {
                                    arrThreshold.syncRates()
                                }
                            }
                        },

                        MoreThreshold { id: moreThreshold }
                    ]


                }


            }
        }
        Loader {
            id: stTabLoader
            asynchronous: _asynchronous
            sourceComponent: Component {
                VerticalTabView {
                    id: stTab
                    tabNames: [qsTr("ALarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString
                        , qsTr("Adjust")+ mytrans.emptyString]
                    currentIndex: stCurrentIndex
                    property int myCurrentIndex: stCurrentIndex
                    onMyCurrentIndexChanged: {
                        _stadjust.update()
                    }

                    onCurrentIndexChanged:{
                        stCurrentIndex = currentIndex
                        _stadjust.update()
                    }



                    model: [
                        Loader {
                            id: stTabAlarmTabLoader
                            asynchronous: _asynchronous
                            sourceComponent:
                                TableModel {
                                model:  stAlarm
                                headers: [qsTr("Name") + mytrans.emptyString
                                    , qsTr("On/Off")+mytrans.emptyString
                                    , qsTr("High")+mytrans.emptyString
                                    , qsTr("Low") + mytrans.emptyString
                                    , qsTr("Priority") + mytrans.emptyString
                                    , qsTr("Outputs") + mytrans.emptyString]
                                headerSpace: width / 8.2
                                spacing: 20
                                light: true
                            }},
                        Loader {
                            id: stTabSetupTabLoader
                            asynchronous: _asynchronous
                            sourceComponent:
                                TableModel {
                                model: stSetup
                                headers: []
                                visibleHeader: false
                                headerSpace: width / 4.4
                                spacing: 25
                            }},
                        STAdjust{ id: _stadjust}

                    ]

                }
            }
        }

    }

    // Quick keys (dock): next ECG lead / gain, circular, same as EcgSetup Default ECG / Gain combos
    function nextLead() {
        var leads = QConverter.ecgLeadTypeToList(dsEcg.ecgSetting.wire)
        if (leads.length < 2)
            return

        dsEcg.ecgSetting.lead = lead = (dsEcg.ecgSetting.lead + 1) % leads.length
        dsEcg.emit_ecgSetting()

        SettingsManager.setValue("ecg/lead",lead,"Ecg")

        dsDevice.resetSignal()
    }

    function nextGain() {
        var gains = QConverter.ecgGainTypeToList()
        if (gains.length < 2)
            return

        dsEcg.ecgSetting.gain = gain = (dsEcg.ecgSetting.gain + 1) % gains.length
        dsEcg.emit_ecgSetting()

        dsDevice.resetSignal();

        SettingsManager.setValue("ecg/gain",gain,"Ecg")
    }

    function tabChangeCallback(){
        if(GeneralSetting.menu.name === name && GeneralSetting.menu.opened){
            stCurrentIndex = 1
        }
    }


    Component.onCompleted: {
        Qt.callLater(function() {
            loaded = true
            GeneralSetting.menu.currentTabChanged.connect(tabChangeCallback)

        })

    }
    initialize:Item {
        //        Connections {
        //            target: dsDevice
        //            function onInitialize(){
        //                //  Qt.callLater(init);
        //                console.log("Ecg Initialize")
        //            }
        //        }
        Connections {
            target: dsEcg
            // enabled: ecgSetting.loaded
            function onEcgSettingChanged() {


                //                //EcgSetup
                gain = dsEcg.ecgSetting.gain
                sweep = dsEcg.ecgSetting.sweep
                source = dsEcg.ecgSetting.source
                filter = dsEcg.ecgSetting.filter
                wire = dsEcg.ecgSetting.wire
                lead = dsEcg.ecgSetting.lead
                paceDetect = dsEcg.ecgSetting.paceDetect
                noiseDetect = dsEcg.ecgSetting.noiseDetect
                // smartLead = dsEcg.ecgSetting.
             //  analysisMode = dsEcg.ecgSetting.stAnalyze
                jShift = dsEcg.ecgSetting.jShift
                isoShift = dsEcg.ecgSetting.isoShift
                stOffset = dsEcg.ecgSetting.stOffset
                stAutoAdjust = dsEcg.ecgSetting.stAdjust
                stAnalyze = dsEcg.ecgSetting.stAnalyze



                Qt.callLater(function() {
                     ecgSetup.syncRates()
                })

            }
        }

        Connections {
            target: dsAlarm
            enabled: ecgSetting.loaded
            function onAlarmEcgSettingChanged() {

                // console.log("onEcgEnableChanged")

                //ECGAlarm
                enabled_hr_pr = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR)
                tachyRate = dsAlarm.alarmEcgSetting.tachyRate
                bradyRate = dsAlarm.alarmEcgSetting.bradyRate
                level_hr_pr = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_HR_PR)
                enabled_extreme_tachy = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY)
                extremeTachyRate = dsAlarm.alarmEcgSetting.extremeTachyRate
                level_extreme_tachy = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY)
                enabled_extreme_brady = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY)
                extremeBradyRate = dsAlarm.alarmEcgSetting.extremeBradyRate
                level_extreme_brady = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY)


                //MoreThreshold
                vBradyPvcs = dsAlarm.alarmEcgSetting.vBradyPvcs
                vTachPvcs = dsAlarm.alarmEcgSetting.vTachPvcs
                vBradyRate = dsAlarm.alarmEcgSetting.vBradyRate
                vTachRate = dsAlarm.alarmEcgSetting.vTachRate


                //ArrAlarm
                enabled_systole = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE)
                level_systole = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE)
                enabled_vfib_vtach = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH)
                level_vfib_vtach = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH)
                enabled_vtach = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH)
                level_vtach = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH)
                enabled_vent_brady = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY)
                level_vent_brady = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY)
                //enabled_extreme_tachy =
                //level_extreme_tachy =
                //enabled_extreme_brady =
                //level_extreme_brady =
                enabled_ront = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT)
                level_ront = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT)
                enabled_run_pvcs = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs)
                enabled_couplet = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet)
                level_run_pvcs = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs)
                level_couplet = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet)
                enabled_multiform_pvc = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC)
                level_multiform_pvc = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC)
                enabled_pvc = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC)
                level_pvc = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC)
                enabled_bigeminy = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy)
                level_bigeminy = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy)
                enabled_trigeminy = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy)
                level_trigeminy = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy)
                enabled_tachy = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy)
                level_tachy = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy)
                enabled_brady = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady)
                level_brady = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady)
                enabled_pacer_not_capture = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture)
                level_pacer_not_capture = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture)
                enabled_pacer_not_pacing = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing)
                level_pacer_not_pacing = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing)
                enabled_missed_beat = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat)
                level_missed_beat = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat)
                enabled_nonsusVtach = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach)
                level_nonsusVtach = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach)
                enabled_ventRhythm = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm)
                level_ventRhythm = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm)
                enabled_pause = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause)
                level_pause = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause)
                enabled_irrRhythm = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm)
                level_irrRhythm = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm)
                enabled_afib = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib)
                level_afib = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib)
                enabled_pvcsPerMin = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin)
                level_pvcsPerMin = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin)
                enabled_pausesPerMin = dsAlarm.getEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin)
                level_pausesPerMin = dsAlarm.getEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin)


                //ArrThreshold
                asystoleDelay = dsAlarm.alarmEcgSetting.asystoleDelay
                multiformWindow = dsAlarm.alarmEcgSetting.multiformWindow
                //extremeTachyRate
                pvcPerMinCount = dsAlarm.alarmEcgSetting.pvcPerMinCount
                //tachyRate
                pausePerMinCount = dsAlarm.alarmEcgSetting.pausePerMinCount
                //bradyRate
                pauseThreshold = dsAlarm.alarmEcgSetting.pauseThreshold
                //extremeBradyRate
                aFibIrrEndTime = dsAlarm.alarmEcgSetting.aFibIrrEndTime

                Qt.callLater(function() {
                    ecgAlarm.syncRates()
                    arrThreshold.syncRates()
                })
            }
        }
    }
}
