import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import QtQml.Models 2.1

import "qrc:/qml/models"
import "qrc:/qml/style"

ObjectModel {
    id: parent

    property int co2Unit: Enumerations.GAS_CO2_UNIT_V

    onCo2UnitChanged: {

        updateLowModel();
        updateHighModel();
        updateFico2Model();
    }
    Component.onCompleted: {
        updateLowModel();
        updateHighModel();
        updateFico2Model();
        updateRRLowModel();
        updateRRHighModel();
    }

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
                text: qsTr("EtCO2")
            }
        }

        Item {
            width: 70
            height: parent.height
            Layout.leftMargin: 0

            Switch {
                id: _enabled_EtCo2
                checked: alarmEnabledEtCo2
                onCheckedChanged: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    alarmEnabledEtCo2 = _enabled_EtCo2.checked
                    dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_EtCO2,alarmEnabledEtCo2)
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("gas/alarm/alarmEnabledEtCo2",alarmEnabledEtCo2,"GAS")
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 10

            ComboBox {
                id: _EtCo2_rangeH
                font.pixelSize: 30
                currentIndex: model.indexOf(highValueEtCo2)
                // model: getFilteredEtCo2(lowValueEtCo2 + 1, modelEtCo2()[modelEtCo2().length - 1])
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
                        highValueEtCo2 = _EtCo2_rangeH.currentValue
                        updateLowModel();

                     //   console.log("highValueEtCo2: "+highValueEtCo2)
                        dsAlarm.alarmGasSetting.etCo2High = highValueEtCo2
                        dsAlarm.emit_alarmGasSetting()

                        SettingsManager.setValue("gas/alarm/highValueEtCo2",highValueEtCo2,"GAS")


                    }
                }
            }
        }
        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            ComboBox {
                id: _EtCo2_rangeL
                font.pixelSize: 30
                currentIndex: model.indexOf(lowValueEtCo2)
                //  model: getFilteredEtCo2(modelEtCo2()[0], highValueEtCo2 - 1)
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
                        lowValueEtCo2 = _EtCo2_rangeL.currentValue
                        updateHighModel();

                        dsAlarm.alarmGasSetting.etCo2Low = lowValueEtCo2
                        dsAlarm.emit_alarmGasSetting()

                        SettingsManager.setValue("gas/alarm/lowValueEtCo2",lowValueEtCo2,"GAS")
                    }
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            LevelButton {
                id: _level_EtCo2
                currentSelection: levelEtCo2
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3]
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    levelEtCo2 = _level_EtCo2.currentSelection
                    dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_EtCO2,levelEtCo2)
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("gas/alarm/levelEtCo2",levelEtCo2,"GAS")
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
                text: qsTr("FiCo2")
            }
        }

        Item {
            width: 70
            height: parent.height
            Layout.leftMargin: 0

            Switch {
                id: _enabled_FiCo2
                checked: alarmEnabledFiCo2
                onCheckedChanged: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    alarmEnabledFiCo2 = _enabled_FiCo2.checked
                    dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_FiCO2,alarmEnabledFiCo2)
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("gas/alarm/alarmEnabledFiCo2",alarmEnabledFiCo2,"GAS")
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 10

            ComboBox {
                id: _FiCo2_rangeH
                font.pixelSize: 30
                // مدل واقعی توسط updateFico2Model() ست می‌شود (همان الگوی EtCO2)
                currentIndex: model.indexOf(highValueFiCo2)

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
                        // باگ قبلی: ایندکس لیست به‌جای مقدار واقعی فرستاده می‌شد
                        highValueFiCo2 = _FiCo2_rangeH.currentValue
                        dsAlarm.alarmGasSetting.fiCo2High = highValueFiCo2
                        dsAlarm.emit_alarmGasSetting()

                        SettingsManager.setValue("gas/alarm/highValueFiCo2",highValueFiCo2,"GAS")
                    }
                }
            }
        }
        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0
            Item {

                anchors.verticalCenter: parent.verticalCenter
            }
        }


        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            LevelButton {
                id: _level_FiCo2
                currentSelection: levelFiCo2
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3]
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    levelFiCo2 = _level_FiCo2.currentSelection
                    dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_FiCO2,levelFiCo2)
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("gas/alarm/levelFiCo2",levelFiCo2,"GAS")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 50
            Switch {
                id: _record_FiCo2
                anchors.verticalCenter: parent.verticalCenter
                onCheckedChanged: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    // saveCallback()
                }
            }
        }
    }

    RowLayout {
        width: parent.width
        height: 40
        z: 0
        spacing: 40
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 80
            height: parent.height
            Layout.leftMargin:  10

            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("awRR")
            }
        }

        Item {
            width: 70
            height: parent.height
            Layout.leftMargin: 10

            Switch {
                id: _enabled_resp
                checked: alarmEnabled
                onCheckedChanged: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    alarmEnabled = _enabled_resp.checked
                    dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_AWRR,alarmEnabled)
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("resp/alarm/enable",alarmEnabled,"Resp")
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 10

            ComboBox {
                id: _resp_rangeH
                font.pixelSize: 30
                currentIndex: model.indexOf(highValue)
                model: modelRR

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

                    highValue = _resp_rangeH.currentValue
                    updateRRLowModel();

                    dsAlarm.alarmGasSetting.awRRHigh = highValue
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("resp/alarm/highValue",highValue,"Resp")
                }
            }
        }
        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            ComboBox {
                id: _resp_rangeL
                font.pixelSize: 30
                currentIndex: model.indexOf(lowValue)
                model: modelRR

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

                    lowValue = _resp_rangeL.currentValue
                    updateRRHighModel();

                    dsAlarm.alarmGasSetting.awRRLow = lowValue
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("resp/alarm/lowValue",lowValue,"Resp")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0

            LevelButton {
                id: _level_resp
                currentSelection: level
                anchors.verticalCenter: parent.verticalCenter
                filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3]
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    level = _level_resp.currentSelection
                    dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_AWRR,level)

                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("resp/alarm/level",level,"Resp")
                }
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 50
            Switch {
                id: _record_resp
                anchors.verticalCenter: parent.verticalCenter
                onCheckedChanged: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    // saveCallback()
                }
            }
        }
    }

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
                text: qsTr("Apnea")
            }
        }

        Item {
            width: 70
            height: parent.height
            Layout.leftMargin: 0
            Switch {
                id: _enabled_apnea
                checked: alarmEnabledApnea
                onCheckedChanged: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    alarmEnabledApnea = _enabled_apnea.checked
                    dsAlarm.setGasEnable(Enumerations.ALARM_GAS_ITEM_SETTING_APNEA,alarmEnabledApnea)
                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("resp/alarm/enableapnea",alarmEnabledApnea,"Resp")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 10
            Item {

                anchors.verticalCenter: parent.verticalCenter
            }
        }
        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0
            Item {

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 0
            LevelButton {
                id: _level_apnea
                filter: [Enumerations.ALARM_LEVEL_1]
                currentSelection: levelApnea
                onCurrentSelectionChanged: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    levelApnea = _level_apnea.currentSelection
                    dsAlarm.setGasLevel(Enumerations.ALARM_GAS_ITEM_SETTING_APNEA,levelApnea)

                    dsAlarm.emit_alarmGasSetting()

                    SettingsManager.setValue("resp/alarm/levelapnea",levelApnea,"Resp")
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin: 50
            Switch {
                id: _record_apnea
                anchors.verticalCenter: parent.verticalCenter
                onCheckedChanged: {
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    //  saveCallback()
                }
            }
        }
    }

    RowLayout {
        width: parent.width
        height: 40

        z: 0
        spacing: 40
        Layout.alignment: Qt.AlignHCenter

        Rectangle {
            width: 500
            height: 5
            Layout.alignment: Qt.AlignHCenter
            color: Qt.darker(Colors.theme.mute, 1.2)
            radius: 5
        }
    }
    RowLayout {
        width: parent.width
        height: 40
        z: 0
        spacing: 40
        Layout.alignment: Qt.AlignLeft

        Item {
            width: 110
            height: parent.height
            Layout.leftMargin:  10
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Apnea Delay")
            }
        }
        Item {
            width: 110
            height: parent.height
            Layout.rightMargin: 10
            ComboBox {
                id: _apneaDelay
                unit: "Sec"
                font.pixelSize: 30
                currentIndex: apneaDelay
                model: QConst.RESP_APNEADELAY
                anchors.verticalCenter: parent.verticalCenter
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

                    apneaDelay = _apneaDelay.currentIndex
                    dsAlarm.alarmRespSetting.apneaDelay = apneaDelay;
                    dsAlarm.emit_alarmRespSetting()

                    dsGas.gasSetting.apneaDelay = QConst.RESP_APNEADELAY[apneaDelay]
                    dsGas.emit_gasSetting()

                    SettingsManager.setValue("resp/alarm/apneaDelay",apneaDelay,"Resp")
                }
            }
        }



    }


    function updateModelEtCo2(comboBox, newModel, oldValue) {
        comboBox.model = newModel;
        let index = newModel.indexOf(oldValue);
        comboBox.currentIndex = index !== -1 ? index : 0;  // اگر مقدار قبلی موجود نیست، مقدار اول انتخاب شود
    }

    function modelEtCo2() {
        switch(co2Unit){
        case Enumerations.GAS_CO2_UNIT_V:
            return modelEtCo2_V

        case Enumerations.GAS_CO2_UNIT_mmHg:
            return modelEtCo2_mmHg

        case Enumerations.GAS_CO2_UNIT_KPa:
            return modelEtCo2_Kpa

        }
        return [];
    }
    function modelFiCo2() {
        switch(co2Unit){
        case Enumerations.GAS_CO2_UNIT_V:
            return modelFico2_V

        case Enumerations.GAS_CO2_UNIT_mmHg:
            return modelFico2_mmHg

        case Enumerations.GAS_CO2_UNIT_KPa:
            return modelFico2_Kpa

        }
        return [];
    }
    function getFilteredEtCo2(min, max) {
        return modelEtCo2().filter(val => val >= min && val <= max);
    }
    function updateLowModel() {
        const model = getFilteredEtCo2(modelEtCo2()[0], highValueEtCo2 - 1);
        _EtCo2_rangeL.model = model;

        if (!model.includes(lowValueEtCo2)) {
            lowValueEtCo2 = model.length > 0 ? model[0] : 0;
            _EtCo2_rangeL.currentIndex = 0;
        } else {
            _EtCo2_rangeL.currentIndex = model.indexOf(lowValueEtCo2);
        }
    }

    function updateHighModel() {
        const model = getFilteredEtCo2(lowValueEtCo2 + 1, modelEtCo2()[modelEtCo2().length - 1]);
        _EtCo2_rangeH.model = model;

        if (!model.includes(highValueEtCo2)) {
            highValueEtCo2 = model.length > 0 ? model[model.length - 1] : 0;
            _EtCo2_rangeH.currentIndex = model.length - 1;
        } else {
            _EtCo2_rangeH.currentIndex = model.indexOf(highValueEtCo2);
        }
    }
    function updateFico2Model() {
        const model = modelFiCo2();
        _FiCo2_rangeH.model = model;
    }

    function getFilteredRR(min, max) {
        return modelRR.filter(val => val >= min && val <= max);
    }
    function updateRRLowModel() {
        const model = getFilteredRR(modelRR[0], highValue - 1);
        _resp_rangeL.model = model;

        if (!model.includes(lowValue)) {
            lowValue = model.length > 0 ? model[0] : 0;
            _resp_rangeL.currentIndex = 0;
        } else {
            _resp_rangeL.currentIndex = model.indexOf(lowValue);
        }
    }
    function updateRRHighModel() {
        const model = getFilteredRR(lowValue + 1, modelRR[modelRR.length - 1]);
        _resp_rangeH.model = model;

        if (!model.includes(highValue)) {
            highValue = model.length > 0 ? model[model.length - 1] : 0;
            _resp_rangeH.currentIndex = model.length - 1;
        } else {
            _resp_rangeH.currentIndex = model.indexOf(highValue);
        }
    }

}



