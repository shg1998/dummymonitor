import QtQuick 2.15
import Bedside.Io.Extra 1.15

import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15


import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"

import "qrc:/src/js/utilitis.js" as JSUtils

Item {
    id: root
    enabled: false
    anchors.fill: parent
    property bool bigMode: false
    property int minimumPixelSize: bigMode ? 120 : 70
    property int lableheight: 27//parent.height * 0.20
    property int lableWidth: parent.width * 0.20
    property int lablePixelSize: minimumPixelSize * 0.20
    property bool longPressed: false
    property int alarmMinPixelSize: bigMode ? minimumPixelSize / 4 : minimumPixelSize / 5.5
    property int labelSize: bigMode ? minimumPixelSize * 0.3 : minimumPixelSize * 0.35
    property alias label: param_name
    property color color: QConst.TEMP_COLOR



    property bool isRunning: false

    property int targetHours
    property int targetMinutes
    property int targetSeconds

    property int hours: targetHours
    property int minutes: targetMinutes
    property int seconds: targetSeconds
    property int direction
    property int timerType

    property int counter:0

    property string formattedTime:
    {
        return hours.toString().padStart(2, "0") + ":" +
                minutes.toString().padStart(2, "0") + ":" +
                seconds.toString().padStart(2, "0")
    }




    QMouseArea {
        id: timepieceMousearea
        pressAndHoldInterval: Constants.interval.pressAndHold
        OpenMenu {
            longPressedMode: true
            setting: TimepieceSetting
        }
        onLongPressedChanged: root.longPressed = longPressed
    }
    QParamLable {
        id: param_name
        font.pixelSize: root.lablePixelSize
        radius: 5
        width: root.lableWidth
        height: root.lableheight
        largText: qsTr("Timer")+ mytrans.emptyString
        smallText: "1"//"\u00B0C"
        backgroundColor: root.color
        textScale: 0.95
    }
  //  Row {
   //     anchors.centerIn: parent
   //     spacing: 60

        Column {
            anchors.centerIn: parent
                spacing: 16
                width: 300


            Text {
                id: timerText
                text: qsTr(formattedTime)
                font.pixelSize: 55
                font.bold: true
                color: "white"
                horizontalAlignment: Text.AlignHCenter
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width
            }

            Row {
                spacing: 15
                width: parent.width
                anchors.topMargin: 20

                Button {
                    id: startPausebtn
                    text: root.isRunning ? qsTr("Pause")+ mytrans.emptyString : qsTr("Start")+ mytrans.emptyString
                    Layout.fillWidth: true
                    width: (parent.width - 20) / 2
                    height: /*parent.height*/ 40
                    font.pixelSize: 20
                    onClicked: {
                        if (root.isRunning) {
                            counterTimer.stop()
                            root.isRunning = false
                        } else {
                            counterTimer.start()
                            root.isRunning = true
                        }

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                    }
                }

                Button {
                    text: qsTr("Reset")+ mytrans.emptyString
                    Layout.fillWidth: true
                    width: (parent.width - 20) / 2
                    height: /*parent.height*/40
                    font.pixelSize: 20
                    onClicked:
                    {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        doReset()
                    }
                }
            }
        }
   // }



    Connections {
        target: dsDevice
      //  enabled: root.enabled
        function onTimepieceSettingChanged(value)
        {
            direction = value.direction

            root.targetHours = value.hours
            root.targetMinutes = value.minutes
            root.targetSeconds = value.seconds
            root.timerType = value.timerType

            doReset()
        }
    }


    Timer {
        id: counterTimer
        interval: 1000
        repeat: true
        running: false
        onTriggered:
        {


            //dsDevice.soundNotifier.target = 2
            dsDevice.playeSound(2); // SOUND_TARGET_TIMER
          //  dsDevice.emit_soundNotifier()

            //console.log("UI soundNotifier.target")


            if (root.direction === 1) // 1: down
            {
                if (root.seconds > 0) {
                    root.seconds--
                } else if (root.minutes > 0) {
                    root.minutes--
                    root.seconds = 59
                } else if (root.hours > 0) {
                    root.hours--
                    root.minutes = 59
                    root.seconds = 59
                } else {
                   // console.log("counting down finished")
                    doReset()
                    // TODO: Handle modes: normal. advanced, ...
                }
            }
            else
            {
                root.seconds++
                if (root.seconds >= 60) {
                    root.seconds = 0
                    root.minutes++
                    if (root.minutes >= 60) {
                        root.minutes = 0
                        root.hours++
                    }
                }
                if (root.hours === root.targetHours &&
                        root.minutes === root.targetMinutes &&
                        root.seconds === root.targetSeconds) {
                   // console.log("counting up finished")
                    doReset()
                    // TODO: Handle modes: normal. advanced, ...
                }
            }
        }
    }

    function doReset()
    {
        counterTimer.stop()
        root.isRunning = false
        root.hours = (root.direction === 1) ? root.targetHours : 0
        root.minutes = (root.direction === 1) ? root.targetMinutes : 0
        root.seconds = (root.direction === 1) ? root.targetSeconds : 0
    }

}
