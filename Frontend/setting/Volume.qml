pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQml.Models 2.1
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"


QtObject {
    id: root
    objectName: "VolumeSetting"
    property string name: qsTr("Volume")+ mytrans.emptyString
    property string icon: "volume"
    property var tabs: [qsTr("Main")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:0
    property bool menuState: QDeviceProperty.menuOpened
    property var buttons
    property var model
    //item
    property var initialize
    property var setup

    property int  alarmVolume: SettingsManager.getValue("volume/alarmVolume",50,Enumerations.QSETTING_TYPE_INT,"Volume")
    property bool qrsStatus: SettingsManager.getValue("volume/qrsStatus",false,Enumerations.QSETTING_TYPE_BOOL,"Volume")
    property int  qrsVolume: SettingsManager.getValue("volume/qrsVolume",50,Enumerations.QSETTING_TYPE_INT,"Volume")
    property bool volumeStatus: SettingsManager.getValue("volume/keyStatus",false,Enumerations.QSETTING_TYPE_BOOL,"Volume")
    property int  volume: SettingsManager.getValue("volume/keyVolume",5,Enumerations.QSETTING_TYPE_INT,"Volume")

    function init(){
        dsDevice.volumeSetting.alarmVolume = alarmVolume
        dsDevice.volumeSetting.beatVolume = qrsStatus ? qrsVolume : 0
        dsDevice.volumeSetting.keyVolume = volumeStatus ? volume : 0

        dsDevice.emit_volumeSetting()
    }

    function setAlarmVolume(value){
        value = Math.max(1, Math.round(value))
        if (value === alarmVolume)
            return
        alarmVolume = value
        dsDevice.volumeSetting.alarmVolume = alarmVolume
        dsDevice.emit_volumeSetting()
        SettingsManager.setValue("volume/alarmVolume",alarmVolume,"Volume")
    }

    function setQrsStatus(value){
        if (value === qrsStatus)
            return
        qrsStatus = value
        dsDevice.volumeSetting.beatVolume = qrsStatus ? qrsVolume : 0
        dsDevice.emit_volumeSetting()
        SettingsManager.setValue("volume/qrsStatus",qrsStatus,"Volume")
    }

    function setQrsVolume(value){
        value = Math.round(value)
        if (value === qrsVolume)
            return
        qrsVolume = value
        if (qrsStatus) {
            dsDevice.volumeSetting.beatVolume = qrsVolume
            dsDevice.emit_volumeSetting()
        }
        SettingsManager.setValue("volume/qrsVolume",qrsVolume,"Volume")
    }

    function setVolumeStatus(value){
        if (value === volumeStatus)
            return
        volumeStatus = value
        dsDevice.volumeSetting.keyVolume = volumeStatus ? volume : 0
        dsDevice.emit_volumeSetting()
        SettingsManager.setValue("volume/keyStatus",volumeStatus,"Volume")
    }

    function setVolume(value){
        value = Math.round(value)
        if (value === volume)
            return
        volume = value
        if (volumeStatus) {
            dsDevice.volumeSetting.keyVolume = volume
            dsDevice.emit_volumeSetting()
        }
        SettingsManager.setValue("volume/keyVolume",volume,"Volume")
    }

    // stepper value for a volume: kept in 0..10 (minimum 1 for the alarm)
    function clampLevel(value, minimum){
        return Math.max(minimum, Math.min(10, Math.round(value)))
    }

    // QRS / key steppers: 0 means muted, any other value sets the volume and unmutes
    function setQrsLevel(value){
        value = Math.round(value)
        if (value <= 0) {
            setQrsStatus(false)
            return
        }
        setQrsVolume(value)
        setQrsStatus(true)
    }

    function toggleQrsMute(){
        if (qrsStatus) {
            setQrsStatus(false)
            return
        }
        // unmute back to the last volume
        setQrsVolume(clampLevel(qrsVolume, 1))
        setQrsStatus(true)
    }

    function setVolumeLevel(value){
        value = Math.round(value)
        if (value <= 0) {
            setVolumeStatus(false)
            return
        }
        setVolume(value)
        setVolumeStatus(true)
    }

    function toggleVolumeMute(){
        if (volumeStatus) {
            setVolumeStatus(false)
            return
        }
        setVolume(clampLevel(volume, 1))
        setVolumeStatus(true)
    }

    buttons: VisualItemModel {}

    setup:
    ObjectModel {
        Item{
            width: volumeColumn.width
            height: volumeColumn.height
            Column {
                id: volumeColumn
                spacing: 35

                // Alarm Volume (can not be muted, so no speaker button)
                Column
                {
                    spacing: 10

                    QText {
                        text: qsTr("Alarm Volume")+ mytrans.emptyString
                    }

                    Row
                    {
                        spacing: 30

                        CountBox
                        {
                            id: _alarmVolumeID
                            implicitWidth: 260
                            implicitHeight: 60
                            from: 1
                            to: 10
                            plusMinus: true
                            onValueChanged: setAlarmVolume(value)
                        }
                        Binding {
                            target: _alarmVolumeID
                            property: "value"
                            value: clampLevel(alarmVolume, 1)
                        }
                    }
                }

                // QRS Volume
                Column
                {
                    spacing: 10

                    QText {
                        text: qsTr("QRS Volume")+ mytrans.emptyString
                    }

                    Row
                    {
                        spacing: 30

                        CountBox
                        {
                            id: _qrsVolumeID
                            implicitWidth: 260
                            implicitHeight: 60
                            from: 0
                            to: 10
                            plusMinus: true
                            onValueChanged: setQrsLevel(value)
                        }
                        Binding {
                            target: _qrsVolumeID
                            property: "value"
                            value: qrsStatus ? clampLevel(qrsVolume, 0) : 0
                        }

                        // speaker: tap to mute / unmute
                        QIconButton
                        {
                            width: 60
                            height: 60
                            anchors.verticalCenter: parent.verticalCenter
                            enabled: true
                            opacity: enabled ? 1 : 0.4
                            defaultColor: Qt.lighter(Colors.theme.action, 1.2)
                            pressedColor: Colors.theme.secondary
                            icon.name: qrsStatus ? "volume" : "volume-off"
                            icon.color: Colors.white
                            onClicked: {
                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                                toggleQrsMute()
                            }
                        }
                    }
                }

                // Key Volume
                Column
                {
                    spacing: 10

                    QText {
                        text: qsTr("Key Volume")+ mytrans.emptyString
                    }

                    Row
                    {
                        spacing: 30

                        CountBox
                        {
                            id: _volumeID
                            implicitWidth: 260
                            implicitHeight: 60
                            from: 0
                            to: 10
                            plusMinus: true
                            onValueChanged: setVolumeLevel(value)
                        }
                        Binding {
                            target: _volumeID
                            property: "value"
                            value: volumeStatus ? clampLevel(volume, 0) : 0
                        }

                        // speaker: tap to mute / unmute
                        QIconButton
                        {
                            width: 60
                            height: 60
                            anchors.verticalCenter: parent.verticalCenter
                            enabled: true
                            opacity: enabled ? 1 : 0.4
                            defaultColor: Qt.lighter(Colors.theme.action, 1.2)
                            pressedColor: Colors.theme.secondary
                            icon.name: volumeStatus ? "volume" : "volume-off"
                            icon.color: Colors.white
                            onClicked: {
                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                                toggleVolumeMute()
                            }
                        }
                    }
                }
            }
        }
    }


    model: VisualItemModel {

        TableModel {
            model:  setup
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }

    }


    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
            }
        }

    }
}
