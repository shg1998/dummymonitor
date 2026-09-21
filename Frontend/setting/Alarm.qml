pragma Singleton

import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15
import QtQml.Models 2.1
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/pages/layout"
import "qrc:/qml/style"



QtObject {
    id: root
    objectName: "AlarmList"
    property string name: qsTr("Alarm List")+ mytrans.emptyString
    property string icon: "alarm-setup"
    property var tabs: [qsTr("Technical")+ mytrans.emptyString, qsTr("Physiological")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex: 1
    property var buttons
    property var limits
    property bool isInitMode: false
    property var model
    property var initialize

    property var technical
    property var physiological


    function init(){

        dsAlarm.alarmSetting.alarmPause = true
    }

    buttons: VisualItemModel {}

    limits: VisualItemModel {}

    model: VisualItemModel {

        ListView {
            model: dsAlarm.technicals
            spacing: 4
            clip: true
            delegate:Rectangle{
                width: ListView.view.width / 2
                height:50
                anchors.left: parent.left
                anchors.leftMargin: (ListView.view.width / 2) /2
                radius: 8
                color: getColor(modelData.level)
                Text  {
                    font.pixelSize: 22
                    anchors.centerIn: parent
                    text: modelData.text
                    font.bold: true
                    font.hintingPreference: Font.PreferFullHinting
                    color: (modelData.level === Enumerations.ALARM_COLOR_GRAY || modelData.level === Enumerations.ALARM_COLOR_RED) ? Colors.white : Colors.dark
                }
                // text: "Tech Alarm - ID: " + modelData.condition + " - text: " + modelData.text+ " - level: " + modelData.level+ " - color: " + modelData.color+ " - time: " + modelData.time+ " - ack: " + modelData.ack
                function getColor(LEVEL) {
                    switch (LEVEL) {
                    case Enumerations.ALARM_COLOR_RED:
                        return QConst.ALARM_COLOR_LEVEL_1
                    case Enumerations.ALARM_COLOR_YELLOW:
                        return QConst.ALARM_COLOR_LEVEL_2
                    case Enumerations.ALARM_COLOR_CYAN:
                        return QConst.ALARM_COLOR_LEVEL_3
                    case Enumerations.ALARM_COLOR_GRAY:
                        return QConst.ALARM_COLOR_LEVEL_4
                    default:
                        return "transparent"
                    }
                }
            }

        }



        ListView {
            model: dsAlarm.physiologicals
            spacing: 4
            clip: true
            delegate:Rectangle{
                width: ListView.view.width / 2
                height:50
                anchors.left: parent.left
                anchors.leftMargin: (ListView.view.width / 2) /2
                radius: 8
                color: getColor(modelData.level)
                Text  {
                    font.pixelSize: 22
                    anchors.centerIn: parent
                    text: modelData.text
                    font.bold: true
                    font.hintingPreference: Font.PreferFullHinting
                    color: (modelData.level === Enumerations.ALARM_COLOR_GRAY || modelData.level === Enumerations.ALARM_COLOR_RED) ? Colors.white : Colors.dark
                }
                // text: "Tech Alarm - ID: " + modelData.condition + " - text: " + modelData.text+ " - level: " + modelData.level+ " - color: " + modelData.color+ " - time: " + modelData.time+ " - ack: " + modelData.ack
                function getColor(LEVEL) {
                    switch (LEVEL) {
                    case Enumerations.ALARM_COLOR_RED:
                        return QConst.ALARM_COLOR_LEVEL_1
                    case Enumerations.ALARM_COLOR_YELLOW:
                        return QConst.ALARM_COLOR_LEVEL_2
                    case Enumerations.ALARM_COLOR_CYAN:
                        return QConst.ALARM_COLOR_LEVEL_3
                    case Enumerations.ALARM_COLOR_GRAY:
                        return QConst.ALARM_COLOR_LEVEL_4
                    default:
                        return "transparent"
                    }
                }
            }

        }



    }
    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
               // console.log("Alarm Initialize")
            }
        }
    }
}

