pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQml.Models 2.1
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/pages/layout"
import "qrc:/qml/style"


QtObject {
    id: root
    objectName: "TimepieceSetting"
    property string name: qsTr("Timepiece")+ mytrans.emptyString
    property string icon: "time"
    property var tabs: [qsTr("Main")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:0
    property bool menuState: QDeviceProperty.menuOpened
    property var buttons
    property var model
    //item
    property var initialize
    property var setup

    property int timerType:SettingsManager.getValue("timepiece/timerType",0,Enumerations.QSETTING_TYPE_INT,"Timepiece")
    property int direction:SettingsManager.getValue("timepiece/timerDirection",0,Enumerations.QSETTING_TYPE_INT,"Timepiece")

    property int hours: 0
    property int minutes: 5
    property int seconds: 0
    property string formattedTime:
        hours.toString().padStart(2, "0") + ":" +
        minutes.toString().padStart(2, "0") + ":" +
        seconds.toString().padStart(2, "0")

    //property int timerReminder
    property int timerReminderVolume:SettingsManager.getValue("timepiece/timerReminderVolume",0,Enumerations.QSETTING_TYPE_INT,"Timepiece")

    function init(){

        dsDevice.timepieceSetting.timerType = timerType
        dsDevice.timepieceSetting.direction = direction
        dsDevice.timepieceSetting.hours = hours
        dsDevice.timepieceSetting.minutes = minutes
        dsDevice.timepieceSetting.seconds = seconds
        dsDevice.timepieceSetting.timerReminderVolume = timerReminderVolume

        dsDevice.emit_timepieceSetting();
    }

    buttons: VisualItemModel {}

    setup:
    ObjectModel {
        Item{
            ColumnLayout {
                anchors.fill: parent
                spacing: 25
                RowLayout
                {
                    width: parent.width
                    height: 40
                    z: 0
                    spacing: 40
                    Layout.alignment: Qt.AlignHCenter

                    Item
                    {
                        width: 180
                        height: parent.height
                        QText {
                            text: qsTr("Timer Type")+ mytrans.emptyString
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    Item
                    {
                        width: 180
                        height: parent.height

                        ComboBox
                        {
                            id: _timerTypeID
                            width: 150
                            font.family: "Ubuntu Condensed"
                            font.pixelSize: 25
                            activeFocusOnTab: true

                            model: [qsTr("Normal")+ mytrans.emptyString, qsTr("Advanced")+ mytrans.emptyString
                                , qsTr("Cycled")+ mytrans.emptyString, qsTr("Unlimited")+ mytrans.emptyString
                                , qsTr("Clock")+ mytrans.emptyString]
                            currentIndex: timerType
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
                                timerType = currentIndex
                                dsDevice.timepieceSetting.timerType = timerType
                                dsDevice.emit_timepieceSetting();
                                SettingsManager.setValue("timepiece/timerType",timerType,"Timepiece")
                                //console.log("timer type: ")
                                //console.log(timerType)
                                if (timerType === 3 || timerType === 4)
                                {
                                    _directionStateID.visible       = false
                                    _directionLableID.visible       = false
                                    _runTimeLableID .visible        = false
                                    _formattedTimeID.visible        = false
                                    _reminderVolumeLableID.visible  = false
                                    _timerReminderVolumeID.visible  = false
                                }
                                else
                                {
                                    _directionStateID.visible       = true
                                    _directionLableID.visible       = true
                                    _runTimeLableID .visible        = true
                                    _formattedTimeID.visible        = true
                                    _reminderVolumeLableID.visible  = true
                                    _timerReminderVolumeID.visible  = true
                                }


                            }
                        }
                    }


                    Item
                    {
                        id: _directionLableID
                        width: 180
                        height: parent.height
                        QText {
                            text: qsTr("Direction")+ mytrans.emptyString
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    Item
                    {
                        width: 180
                        height: parent.height
                        ComboBox
                        {
                            id: _directionStateID
                            width: 150
                            font.family: "Ubuntu Condensed"
                            font.pixelSize: 25
                            activeFocusOnTab: true

                            model: [qsTr("Up")+ mytrans.emptyString, qsTr("Down")+ mytrans.emptyString]
                            currentIndex: direction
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

                                direction = currentIndex
                                dsDevice.timepieceSetting.direction = direction
                                dsDevice.emit_timepieceSetting();
                                SettingsManager.setValue("timepiece/timerDirection",direction,"Timepiece")
                                //console.log("timer direction: ")
                                //console.log(direction)
                            }
                        }
                    }
                }

                RowLayout
                {
                    width: parent.width
                    height: 40
                    z: 0
                    spacing: 40
                    Layout.alignment: Qt.AlignHCenter

                    Item
                    {
                        id: _runTimeLableID
                        width: 180
                        height: parent.height
                        QText {
                            text: qsTr("Run Time")+ mytrans.emptyString
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    Item
                    {
                        id: _formattedTimeID
                        width: 180
                        height: parent.height

                        RowLayout
                        {
                            //anchors.centerIn: parent
                            spacing: 2
                            width: 150
                            height: parent.height

                            TextField {
                                id: _hoursField
                                width: 42
                                font.family: "Ubuntu Condensed"
                                font.pixelSize: 25
                                color: "white"
                                placeholderText: "00"
                                horizontalAlignment: Text.AlignHCenter
                                validator: IntValidator { bottom: 0; top: 23 }
                                text: hours < 10 ? "0" + hours : hours
                                onTextChanged: {
                                    hours = parseInt(text)
                                    dsDevice.timepieceSetting.hours = hours
                                    dsDevice.emit_timepieceSetting();
                                }
                            }

                            Text {
                                text: ":"
                                font.family: "Ubuntu Condensed"
                                font.pixelSize: 25
                                color: "white"
                                verticalAlignment: Text.AlignVCenter
                            }

                            TextField {
                                id: _minutesField
                                width: 42
                                font.family: "Ubuntu Condensed"
                                font.pixelSize: 25
                                placeholderText: "00"
                                color: "white"
                                horizontalAlignment: Text.AlignHCenter
                                validator: IntValidator { bottom: 0; top: 59 }
                                text: minutes < 10 ? "0" + minutes : minutes
                                onTextChanged: {

                                    minutes = parseInt(text)
                                    dsDevice.timepieceSetting.minutes = minutes
                                    dsDevice.emit_timepieceSetting();
                                }
                            }

                            Text {
                                text: ":"
                                font.family: "Ubuntu Condensed"
                                font.pixelSize: 25
                                color: "white"
                                verticalAlignment: Text.AlignVCenter
                            }

                            TextField {
                                id: _secondsField
                                width: 42
                                font.family: "Ubuntu Condensed"
                                font.pixelSize: 25
                                placeholderText: "00"
                                color: "white"
                                horizontalAlignment: Text.AlignHCenter
                                validator: IntValidator { bottom: 0; top: 59 }
                                text: seconds < 10 ? "0" + seconds : seconds
                                onTextChanged: {

                                    seconds = parseInt(text)
                                    dsDevice.timepieceSetting.seconds = seconds
                                    dsDevice.emit_timepieceSetting();
                                }
                            }
                        }
                    }


                    Item
                    {
                        id: _reminderVolumeLableID
                        width: 180
                        height: parent.height
                        QText {
                            text: qsTr("Reminder Volume")+ mytrans.emptyString
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    Item
                    {

                        width: 180
                        height: parent.height


                        CountBox
                        {
                            id: _timerReminderVolumeID
                            implicitHeight: 45//parent.height
                            implicitWidth: 150
                            //                                anchors.right: parent.right
                            //anchors.rightMargin: 145
                            anchors.bottom: parent.bottom
                            //anchors.bottomMargin: 5

                            from: 0
                            to: 10
                            value: timerReminderVolume
                            onEditingFinished:
                            {
                                timerReminderVolume = _timerReminderVolumeID.value
                                SettingsManager.setValue("timepiece/timerReminderVolume",timerReminderVolume,"Timepiece")
                                //console.log("timer reminder volume: ")
                                //console.log(timerReminderVolume)

                                dsDevice.timepieceSetting.timerReminderVolume = timerReminderVolume
                                dsDevice.emit_timepieceSetting();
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
