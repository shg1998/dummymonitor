import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"

ObjectModel {
    id: parent

    function extremeEnableCallback() {
//        enabled_systole = all_enabled
//        enabled_vfib_vtach = all_enabled
//        enabled_vtach = all_enabled
//        enabled_vent_brady = all_enabled
//        enabled_extreme_brady = all_enabled
//        enabled_extreme_tachy = all_enabled
        enabled_ront = all_enabled
        // HR (enabled_hr_pr) belongs to the ECG alarm tab, not to the arrhythmia list
        enabled_multiform_pvc = all_enabled
        enabled_pvc = all_enabled
        enabled_bigeminy = all_enabled
        enabled_tachy = all_enabled
        enabled_brady = all_enabled
        enabled_missed_beat = all_enabled
        enabled_pausesPerMin = all_enabled
        enabled_run_pvcs = all_enabled
        enabled_couplet = all_enabled
        enabled_trigeminy = all_enabled
        enabled_pacer_not_capture = all_enabled
        enabled_pacer_not_pacing = all_enabled
        enabled_nonsusVtach = all_enabled
        enabled_ventRhythm = all_enabled
        enabled_pause = all_enabled
        enabled_irrRhythm = all_enabled
        enabled_afib = all_enabled
        enabled_pvcsPerMin = all_enabled

        applyArrEnables()
    }

    // sends all arrhythmia on/off states to the alarm service and saves them
    // (used by All On / All Off / Lethals Only)
    function applyArrEnables() {
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE,enabled_systole)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH,enabled_vfib_vtach)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH,enabled_vtach)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY,enabled_vent_brady)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY,enabled_extreme_tachy)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY,enabled_extreme_brady)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT,enabled_ront)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs,enabled_run_pvcs)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet,enabled_couplet)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC,enabled_multiform_pvc)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC,enabled_pvc)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy,enabled_bigeminy)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy,enabled_trigeminy)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy,enabled_tachy)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady,enabled_brady)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture,enabled_pacer_not_capture)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing,enabled_pacer_not_pacing)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat,enabled_missed_beat)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach,enabled_nonsusVtach)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm,enabled_ventRhythm)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause,enabled_pause)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm,enabled_irrRhythm)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib,enabled_afib)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin,enabled_pvcsPerMin)
        dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin,enabled_pausesPerMin)

        dsAlarm.emit_alarmEcgSetting()


        SettingsManager.setValue("ecg/arralarm/systole_enabled",enabled_systole,"Ecg")
        SettingsManager.setValue("ecg/arralarm/vfib_vtach_enabled",enabled_vfib_vtach,"Ecg")
        SettingsManager.setValue("ecg/arralarm/vtach_enabled",enabled_vtach,"Ecg")
        SettingsManager.setValue("ecg/arralarm/vent_brady_enabled",enabled_vent_brady,"Ecg")
        SettingsManager.setValue("ecg/alarm/enabled_extreme_tachy",enabled_extreme_tachy,"Ecg")
        SettingsManager.setValue("ecg/alarm/enabled_extreme_brady",enabled_extreme_brady,"Ecg")
        SettingsManager.setValue("ecg/arralarm/ront_enabled",enabled_ront,"Ecg")
        SettingsManager.setValue("ecg/arralarm/run_pvcs_enabled",enabled_run_pvcs,"Ecg")
        SettingsManager.setValue("ecg/arralarm/couplet_enabled",enabled_couplet,"Ecg")
        SettingsManager.setValue("ecg/arralarm/multiform_pvc_enabled",enabled_multiform_pvc,"Ecg")
        SettingsManager.setValue("ecg/arralarm/pvc_enabled",enabled_pvc,"Ecg")
        SettingsManager.setValue("ecg/arralarm/bigeminy_enabled",enabled_bigeminy,"Ecg")
        SettingsManager.setValue("ecg/arralarm/trigeminy_enabled",enabled_trigeminy,"Ecg")
        SettingsManager.setValue("ecg/arralarm/tachy_enabled",enabled_tachy,"Ecg")
        SettingsManager.setValue("ecg/arralarm/brady_enabled",enabled_brady,"Ecg")
        SettingsManager.setValue("ecg/arralarm/pacer_not_capture_enabled",enabled_pacer_not_capture,"Ecg")
        SettingsManager.setValue("ecg/arralarm/pacer_not_pacing_enabled",enabled_pacer_not_pacing,"Ecg")
        SettingsManager.setValue("ecg/arralarm/missed_beat_enabled",enabled_missed_beat,"Ecg")
        SettingsManager.setValue("ecg/arralarm/nonsusVtach_enabled",enabled_nonsusVtach,"Ecg")
        SettingsManager.setValue("ecg/arralarm/ventRhythm_enabled",enabled_ventRhythm,"Ecg")
        SettingsManager.setValue("ecg/arralarm/pause_enabled",enabled_pause,"Ecg")
        SettingsManager.setValue("ecg/arralarm/irrRhythm_enabled",enabled_irrRhythm,"Ecg")
        SettingsManager.setValue("ecg/arralarm/afib_enabled",enabled_afib,"Ecg")
        SettingsManager.setValue("ecg/arralarm/pvcsPerMin_enabled",enabled_pvcsPerMin,"Ecg")
        SettingsManager.setValue("ecg/arralarm/pausesPerMin_enabled",enabled_pausesPerMin,"Ecg")


    }


    function updatelevel_hr_pr(level){
        _level_tachy.currentSelection = level
        _level_brady.currentSelection = level
    }

    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Asystole")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_systole
                enabled: false
                checked: enabled_systole
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_systole = _enabled_systole.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE,enabled_systole)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/systole_enabled",enabled_systole,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_systole
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_systole
                onSelectionChanged: {
                    level_systole = _level_systole.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE,level_systole)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/systole_level",level_systole,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 2
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("V-Fib/V-Tach")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_vfib_vtach
                enabled: false
                checked: enabled_vfib_vtach
                anchors.verticalCenter: parent.verticalCenter
                onClicked:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_vfib_vtach = _enabled_vfib_vtach.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH,enabled_vfib_vtach)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/vfib_vtach_enabled",enabled_vfib_vtach,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_vfib_vtach
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_vfib_vtach
                onCurrentSelectionChanged:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_vfib_vtach = _level_vfib_vtach.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH,level_vfib_vtach)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/vfib_vtach_level",level_vfib_vtach,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 3
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("V-Tach")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_vtach
                enabled: false
                checked: enabled_vtach
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_vtach = _enabled_vtach.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH,enabled_vtach)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/vtach_enabled",enabled_vtach,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_vtach
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_vtach
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_vtach = _level_vtach.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH,level_vtach)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/vtach_level",level_vtach,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {


                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                }
            }
        }
    }

    RowLayout {
        // ROW 4
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Vent Brady")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_vent_brady
                enabled: false
                checked: enabled_vent_brady
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_vent_brady = _enabled_vent_brady.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY,enabled_vent_brady)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/vent_brady_enabled",enabled_vent_brady,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_vent_brady
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_vent_brady
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_vent_brady = _level_vent_brady.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY,level_vent_brady)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/vent_brady_level",level_vent_brady,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 5
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Extreme Tachy")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_extreme_tachy
enabled: false
                anchors.verticalCenter: parent.verticalCenter
                checked: enabled_extreme_tachy
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_extreme_tachy = _enabled_extreme_tachy.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY,enabled_extreme_tachy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/extreme_tachy_enabled",enabled_extreme_tachy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_extreme_tachy
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_extreme_tachy
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_extreme_tachy = _level_extreme_tachy.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY,level_extreme_tachy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/extreme_tachy_level",level_extreme_tachy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter

                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }
    RowLayout {
        // ROW 6
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Extreme Brady")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_extreme_brady
                enabled: false
                checked: enabled_extreme_brady
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_extreme_brady = _enabled_extreme_brady.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY,enabled_extreme_brady)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/extreme_brady_enabled",enabled_extreme_brady,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_extreme_brady
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: level_extreme_brady
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_extreme_brady = _level_extreme_brady.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY,level_extreme_brady)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/extreme_brady_level",level_extreme_brady,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }
    RowLayout {
        // ROW 7
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("R on T")
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_ront
                checked: enabled_ront
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_ront = _enabled_ront.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT,enabled_ront)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/ront_enabled",enabled_ront,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_ront
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_ront
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_ront = _level_ront.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT,level_ront)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/ront_level",level_ront,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 8
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Run PVCs")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_run_pvcs
                checked: enabled_run_pvcs
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_run_pvcs = _enabled_run_pvcs.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs,enabled_run_pvcs)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/run_pvcs_enabled",enabled_run_pvcs,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_run_pvcs
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_run_pvcs
                onSelectionChanged: {
                    level_run_pvcs = _level_run_pvcs.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs,level_run_pvcs)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/run_pvcs_level",level_run_pvcs,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 9
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Couplet")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_couplet
                checked: enabled_couplet
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_couplet = _enabled_couplet.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet,enabled_couplet)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/couplet_enabled",enabled_couplet,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_couplet
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_couplet
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_couplet = _level_couplet.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet,level_couplet)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/couplet_level",level_couplet,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 10
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Multiform PVC")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_multiform_pvc
                checked: enabled_multiform_pvc
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_multiform_pvc = _enabled_multiform_pvc.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC,enabled_multiform_pvc)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/multiform_pvc_enabled",enabled_multiform_pvc,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_multiform_pvc
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_multiform_pvc
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_multiform_pvc = _level_multiform_pvc.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC,level_multiform_pvc)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/multiform_pvc_level",level_multiform_pvc,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {


                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                }
            }
        }
    }

    RowLayout {
        // ROW 11
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("PVC")
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_pvc
                checked: enabled_pvc
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_pvc = _enabled_pvc.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC,enabled_pvc)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pvc_enabled",enabled_pvc,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_pvc
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_pvc
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_pvc = _level_pvc.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC,level_pvc)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pvc_level",level_pvc,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 12
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Bigeminy")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_bigeminy
                checked: enabled_bigeminy
                anchors.verticalCenter: parent.verticalCenter
                onClicked:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_bigeminy = _enabled_bigeminy.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy,enabled_bigeminy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/bigeminy_enabled",enabled_bigeminy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_bigeminy
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_bigeminy
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_bigeminy = _level_bigeminy.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy,level_bigeminy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/bigeminy_level",level_bigeminy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {


                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                }
            }
        }
    }

    RowLayout {
        // ROW 13
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Trigeminy")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_trigeminy
                checked: enabled_trigeminy
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_trigeminy = _enabled_trigeminy.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy,enabled_trigeminy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/trigeminy_enabled",enabled_trigeminy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_trigeminy
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_trigeminy
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_trigeminy = _level_trigeminy.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy,level_trigeminy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/trigeminy_level",level_trigeminy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 14
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Tachy")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_tachy
                checked: enabled_tachy
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_tachy = _enabled_tachy.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy,enabled_tachy)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/tachy_enabled",enabled_tachy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_tachy
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_tachy
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                   // level_tachy = _level_tachy.currentSelection
                    levelTachyBradyCallback(currentSelection)
//                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy,level_tachy)
//                    dsAlarm.emit_alarmEcgSetting()
//                    SettingsManager.setValue("ecg/arralarm/tachy_level",level_tachy,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 15
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Brady")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_brady
                checked: enabled_brady
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_brady = _enabled_brady.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady,enabled_brady)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/brady_enabled",enabled_brady,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_brady
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2]
                currentSelection: level_brady
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                   // level_brady = _level_brady.currentSelection
                    levelTachyBradyCallback(currentSelection)
//                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady,level_brady)
//                    dsAlarm.emit_alarmEcgSetting()
//                    SettingsManager.setValue("ecg/arralarm/brady_level",level_brady,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 16
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Pacer Not Capture")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_pacer_not_capture
                checked: enabled_pacer_not_capture
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_pacer_not_capture = _enabled_pacer_not_capture.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture,enabled_pacer_not_capture)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pacer_not_capture_enabled",enabled_pacer_not_capture,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_pacer_not_capture
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_pacer_not_capture
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_pacer_not_capture = _level_pacer_not_capture.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture,level_pacer_not_capture)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pacer_not_capture_level",level_pacer_not_capture,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter

                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 17
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Pacer Not Pacing")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_pacer_not_pacing
                checked: enabled_pacer_not_pacing
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_pacer_not_pacing = _enabled_pacer_not_pacing.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing,enabled_pacer_not_pacing)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pacer_not_pacing_enabled",enabled_pacer_not_pacing,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_pacer_not_pacing
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_pacer_not_pacing
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_pacer_not_pacing = _level_pacer_not_pacing.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing,level_pacer_not_pacing)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pacer_not_pacing_level",level_pacer_not_pacing,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 18
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Missed Beat")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_missed_beat
                checked: enabled_missed_beat
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_missed_beat = _enabled_missed_beat.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat,enabled_missed_beat)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/missed_beat_enabled",enabled_missed_beat,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_missed_beat
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_missed_beat
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_missed_beat = _level_missed_beat.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat,level_missed_beat)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/missed_beat_level",level_missed_beat,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 19
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Nonsus V-Tach")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_nonsusVtach
                checked: enabled_nonsusVtach
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_nonsusVtach = _enabled_nonsusVtach.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach,enabled_nonsusVtach)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/nonsusVtach_enabled",enabled_nonsusVtach,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_nonsusVtach
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_nonsusVtach
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_nonsusVtach = _level_nonsusVtach.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach,level_nonsusVtach)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/nonsusVtach_level",level_nonsusVtach,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {


                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                }
            }
        }
    }

    RowLayout {
        // ROW 20
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Vent Rhythm")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_ventRhythm
                checked: enabled_ventRhythm
                anchors.verticalCenter: parent.verticalCenter
                onClicked:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_ventRhythm = _enabled_ventRhythm.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm,enabled_ventRhythm)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/ventRhythm_enabled",enabled_ventRhythm,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_ventRhythm
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_ventRhythm
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_ventRhythm = _level_ventRhythm.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm,level_ventRhythm)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/ventRhythm_level",level_ventRhythm,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

    RowLayout {
        // ROW 21
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                Layout.leftMargin: 5
                text: qsTr("Pause")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_pause
                checked: enabled_pause
                anchors.verticalCenter: parent.verticalCenter
                onClicked:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_pause = _enabled_pause.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause,enabled_pause)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pause_enabled",enabled_pause,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_pause
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_pause
                onCurrentSelectionChanged:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_pause = _level_pause.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause,level_pause)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pause_level",level_pause,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {


                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                }
            }
        }
    }
    RowLayout {
        // ROW 21
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Irr Rhythm")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_irrRhythm
                checked: enabled_irrRhythm
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_irrRhythm = _enabled_irrRhythm.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm,enabled_irrRhythm)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/irrRhythm_enabled",enabled_irrRhythm,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_irrRhythm
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_3, Enumerations.ALARM_LEVEL_4]
                currentSelection: level_irrRhythm
                onCurrentSelectionChanged:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_irrRhythm = _level_irrRhythm.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm,level_irrRhythm)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/irrRhythm_level",level_irrRhythm,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked:
                {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }
    RowLayout {
        // ROW 22
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("A-Fib")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_afib
                checked: enabled_afib
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_afib = _enabled_afib.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib,enabled_afib)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/afib_enabled",enabled_afib,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_afib
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_afib
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_afib = _level_afib.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib,level_afib)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/afib_level",level_afib,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {


                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                }
            }
        }
    }

    RowLayout {
        // ROW 23
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("PVCs/min")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_pvcsPerMin
                checked: enabled_pvcsPerMin
                anchors.verticalCenter: parent.verticalCenter
                onClicked:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_pvcsPerMin = _enabled_pvcsPerMin.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin,enabled_pvcsPerMin)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pvcsPerMin_enabled",enabled_pvcsPerMin,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            LevelButton {
                id: _level_pvcsPerMin
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_pvcsPerMin
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_pvcsPerMin = _level_pvcsPerMin.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin,level_pvcsPerMin)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pvcsPerMin_level",level_pvcsPerMin,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {


                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                }
            }
        }
    }

    RowLayout {
        // ROW 24
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Pauses/min")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _enabled_pausesPerMin
                checked: enabled_pausesPerMin
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    enabled_pausesPerMin = _enabled_pausesPerMin.checked
                    dsAlarm.setEcgEnable(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin,enabled_pausesPerMin)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pausesPerMin_enabled",enabled_pausesPerMin,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height

            LevelButton {
                id: _level_pausesPerMin
                anchors.verticalCenter: parent.verticalCenter
                currentSelection: level_pausesPerMin
                onCurrentSelectionChanged:{

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level_pausesPerMin = _level_pausesPerMin.currentSelection
                    dsAlarm.setEcgLevel(Enumerations.ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin,level_pausesPerMin)
                    dsAlarm.emit_alarmEcgSetting()
                    SettingsManager.setValue("ecg/arralarm/pausesPerMin_level",level_pausesPerMin,"Ecg")
                }
            }
        }

        Item {
            width: 210
            height: parent.height

            Switch {
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                }
            }
        }
    }

}



