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

Item{



    function update(){
        st_lead.currentIndex=dsEcg.ecgSetting.lead
    }

    Rectangle {
        width: parent.width * 0.985
        height: parent.height * 0.985
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 3
        anchors.rightMargin: 3

        radius: 20
        color: "transparent"

        Rectangle {
            id: chart
            radius: 10
            color: Qt.darker(Colors.theme.surface, 1.2)
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.leftMargin: 20
            anchors.topMargin: 15
            //antialiasing: true
            height: parent.height / 1.5
            width: parent.width * 0.5
            QText {
                anchors.right: parent.right
                anchors.rightMargin: 20
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 20
                text: qsTr("msec")
                color: Colors.light
                font.pixelSize: 25
                font.bold: true
            }
            QText {
                anchors.right: chartCanvas.left
                anchors.rightMargin: 5
                text: st_lead.currentText
                color: QConst.ECG_COLOR
                font.pixelSize: 25
                font.bold: true
                anchors.verticalCenter: chartCanvas.verticalCenter
            }
            Canvas {
                id: chartCanvas
                // Set the width to 50% of the parent's width and anchor it in the center
                width: parent.width * 0.8 // 80% of the parent's width
                height: parent.height * 1.2
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenter: parent.verticalCenter

                renderTarget: Canvas.FramebufferObject // Enable OpenGL rendering

                property var rep_points: [// Second part: values from -400 to -5
                    -400, -395, -390, -385, -380, -375, -370, -365, -360, -355, -350, -345, -340, -335, -330, -325, -320, -315, -310, -305, -300, -295, -290, -285, -280, -275, -270, -265, -260, -255, -250, -245, -240, -235, -230, -225, -220, -215, -210, -205, -200, -195, -190, -185, -180, -175, -170, -165, -160, -155, -150, -145, -140, -135, -130, -125, -120, -115, -110, -105, -100, -95, -90, -85, -80, -75, -70, -65, -60, -55, -50, -45, -40, -35, -30, -25, -20, -15, -10, -5, 0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150, 155, 160, 165, 170, 175, 180, 185, 190, 195, 200, 205, 210, 215, 220, 225, 230, 235, 240, 245, 250, 255, 260, 265, 270, 275, 280, 285, 290, 295, 300, 305, 310, 315, 320, 325, 330, 335, 340, 345, 350, 355, 360, 365, 370, 375, 380, 385, 390, 395, 400]
                property var points: [] // Store your dataset here
                property real qrsHeight: 0.0 // Ensure qrsHeight is defined
                property real isoValue: -80// ISO starts at -5, ranges from -80 to -5
                property real stValue: 110 // ST starts at 5, ranges from 5 to 80
                property int indexof_st: rep_points.indexOf(110)
                property int indexof_iso: rep_points.indexOf(-80)
                property real lineWidth: 3
                property color lineColor: Colors.light

                // Set a reduced top margin and add left/right padding
                property real topMargin: (height/1.2) / 3
                property real sidePadding: 40 // Padding on both left and right for text to show properly

                // Line height reduced to 50% of parent height, centered in the middle of the chart
                property real lineHeight: 0.5 * parent.height
                property real lineYOffset: topMargin // Move the lines lower based on the top margin


                // Size of draggable handler at the top of the lines
                property real handlerSize: 35

                function increaseIso() {
                    if (indexof_iso < 79) {
                        indexof_iso += 1
                        isoValue = rep_points[indexof_iso] // Update isoValue based on index
                        isoShift=Number(isoValue)
                    }
                    requestPaint() // Trigger immediate repaint
                }

                function decreaseIso() {
                    if (indexof_iso > 0) {
                        indexof_iso -= 1
                        isoValue = rep_points[indexof_iso] // Update isoValue based on index
                        isoShift=Number(isoValue)
                    }
                    requestPaint() // Trigger immediate repaint
                }

                function increaseSt() {
                    if (indexof_st < 160) {
                        indexof_st += 1
                        stValue = rep_points[indexof_st] // Update stValue based on index
                        stShift=Number(stValue)
                    }
                    requestPaint() // Trigger immediate repaint
                }

                function decreaseSt() {
                    if (indexof_st > 81) {
                        indexof_st -= 1
                        stValue = rep_points[indexof_st] // Update stValue based on index
                        stShift=Number(stValue)
                    }
                    requestPaint() // Trigger immediate repaint
                }

                onPaint: {
                    var ctx = getContext("2d")
                    ctx.clearRect(0, 0, width, height)

                    // Set styles for the ECG line
                    ctx.strokeStyle = QConst.ECG_COLOR
                    ctx.lineWidth = 3

                    // Define the X-axis range as -80 to +80
                    var xMin = -80
                    var xMax = 80
                    var xRange = xMax - xMin

                    // Calculate scaling factors for X-axis (-80 to +80 mapped to 0 to width, considering side padding)
                    var xScale = (width - 2 * sidePadding) / xRange

                    if (points.length > 0) {
                        // Calculate minimum and maximum of the dataset for Y-axis
                        var minY = -100//Math.min.apply(Math, points)
                        var maxY = 100//Math.max.apply(Math, points)
                        var fixedRangeY = 200
                        //  var absMax = Math.max(Math.abs(minY), Math.abs(maxY))
                        //  var fixedRangeY = absMax * 2 * 1.2  // یه ضریب اضافی برای فضای بالا و پایین

                        //  console.log("points: "+points)
                        // Calculate the maximum drawable area, leaving some margin
                        var margin = 50
                        var drawableHeight = height - 2 * margin

                        // Calculate scaling factors to fit the data within the drawable area
                        var yScale = (drawableHeight / fixedRangeY)

                        var zeroY = height / 2

                        // Calculate the offset to center the drawing vertically
                        var yOffset = height / 2 - ((maxY + minY) * yScale) / 2

                        // Start drawing the ECG line
                        ctx.beginPath()
                        for (var i = 0; i < points.length; i++) {
                            // Map the x value from -80 to +80 to the canvas width
                            var x = sidePadding + (i / (points.length - 1))
                                    * xRange * xScale
                            var y = zeroY - points[i] * yScale

                            if (i === 0) {
                                ctx.moveTo(x, y)
                            } else {
                                ctx.lineTo(x, y)
                            }
                        }
                        ctx.stroke()
                    }

                    // Draw the vertical lines at the specified x positions
                    var line1X = sidePadding + (Math.min(
                                                    -1,
                                                    isoValue / 5) - xMin) * xScale
                    var line2X = sidePadding + (Math.max(
                                                    1,
                                                    stValue / 5) - xMin) * xScale

                    // Clamp the x positions to ensure they are within canvas bounds
                    line1X = Math.max(sidePadding,
                                      Math.min(line1X,
                                               width - sidePadding))
                    line2X = Math.max(sidePadding,
                                      Math.min(line2X,
                                               width - sidePadding))

                    // Draw Line 1 (ISO)
                    ctx.strokeStyle = lineColor
                    ctx.lineWidth = lineWidth
                    ctx.beginPath()
                    ctx.moveTo(line1X, lineYOffset)
                    ctx.lineTo(line1X, lineYOffset + lineHeight)
                    ctx.stroke()

                    // Draw Line 2 (ST)
                    ctx.beginPath()
                    ctx.moveTo(line2X, lineYOffset)
                    ctx.lineTo(line2X, lineYOffset + lineHeight)
                    ctx.stroke()

                    //                                // Draw handlers at the top of the lines for dragging
                    //                                ctx.fillStyle = lineColor

                    //                                // Handler for Line 1 (ISO)
                    //                                ctx.fillRect(line1X - handlerSize / 2,
                    //                                             lineYOffset - handlerSize / 2,
                    //                                             handlerSize, handlerSize - 5)

                    //                                // Handler for Line 2 (ST)
                    //                                ctx.fillRect(line2X - handlerSize / 2,
                    //                                             lineYOffset - handlerSize / 2,
                    //                                             handlerSize, handlerSize - 5)

                    // Set font size and style for the text inside the handlers
                    ctx.fillStyle = Colors.white
                    ctx.font = "20px " + QConst.T_FONT_ANTON
                    ctx.textAlign = "center"
                    ctx.textBaseline = "middle"

                    // Draw "ISO" inside the first handler
                    ctx.fillText("ISO", line1X-20, lineYOffset+10)

                    // Draw "ST" inside the second handler
                    ctx.fillText("ST", line2X+20, lineYOffset+10)

                    // Draw the values for ISO and ST below the lines
                    ctx.fillStyle = Colors.white
                    ctx.font = "20px " + QConst.T_FONT_ANTON
                    ctx.textAlign = "center"
                    ctx.textBaseline = "bottom"

                    // Draw the ISO value (-80 to -5)
                    ctx.fillText(isoValue, line1X-20, height - 40)

                    // Draw the ST value (5 to 80)
                    ctx.fillText(stValue, line2X+20, height - 40)
                }

                function refreshData(newData) {
                    points = newData
                }
//                Timer {
//                    running: true
//                    interval: 5000
//                    repeat: true
//                    triggeredOnStart: true
//                    onTriggered: stconnection.enabled = true
//                }
                Connections {
                    id: stconnection
                    enabled: stCurrentIndex === 2 ? true:false
                    target: dsEcg
                    function onStDataUpdated(newData) {
                        chartCanvas.refreshData(newData)
                        chartCanvas.requestPaint()
                       // stconnection.enabled = false

                    }
                }
            }
        }

        Rectangle {
            anchors.left: parent.left
            anchors.leftMargin: 20
            anchors.top: chart.bottom
            anchors.topMargin: 10
            color: Colors.theme.mute
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width * 0.8
            radius: 10
            height: 5
        }

        Rectangle {
            width: 240
            height: 70
            radius: 15
            color: Colors.theme.action
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            anchors.rightMargin: 20

            QText {
                text: qsTr("ST")+ mytrans.emptyString
                font.bold: true
                font.pixelSize: 40
                color: Colors.white
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 20
                z: 1

            }

            Row {
                padding: 5
                spacing: 5
                topPadding: 10
                anchors.right: parent.right
                width: parent.width * 0.7
                QIconButton {
                    id: st_decrease
                    width: parent.width * 0.455
                    icon.name: "small-left"
                    opacity: enabled ? 1 : 0.5
                    defaultColor: Colors.theme.mute
                    pressedColor: Colors.theme.secondary
                    icon.color: down ? Colors.theme.mute : pressedColor
                    anchors.verticalCenter: parent.verticalCenter
                    onPressed: st_de_timer.start()
                    onReleased: {
                        st_de_timer.stop()
                        //saveCallback()
                    }
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        chartCanvas.decreaseSt()
                        dsEcg.ecgSetting.stShift = stShift
                        dsEcg.emit_ecgSetting()

                        //saveCallback()
                        SettingsManager.getValue("ecg/st/stShift",stShift,"Ecg")
                    }

                    Timer {
                        id: st_de_timer
                        interval: 200 // Adjust the interval for speed (milliseconds)
                        repeat: true
                        onTriggered: {
                            chartCanvas.decreaseSt() // Call the increase function on each trigger

                        }
                    }

                }
                QIconButton {
                    id: st_increase
                    width: parent.width * 0.455
                    icon.name: "small-right"
                    opacity: enabled ? 1 : 0.5
                    defaultColor: Colors.theme.mute
                    icon.color: down ? Colors.theme.mute : pressedColor
                    pressedColor: Colors.theme.secondary
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        chartCanvas.increaseSt()
                        dsEcg.ecgSetting.stShift = stShift
                        dsEcg.emit_ecgSetting()

                        SettingsManager.getValue("ecg/st/stShift",stShift,"Ecg")

                        //  saveCallback()
                    }
                    onPressed: st_in_timer.start()
                    onReleased:{ st_in_timer.stop()
                        //  saveCallback()
                    }
                    Timer {
                        id: st_in_timer
                        interval: 200 // Adjust the interval for speed (milliseconds)
                        repeat: true
                        onTriggered: {
                            chartCanvas.increaseSt(
                                        ) // Call the increase function on each trigger

                        }
                    }
                }
            }
        }

        Rectangle {
            width: 240
            height: 70
            radius: 15
            color: Colors.theme.action
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            anchors.rightMargin: 290

            QText {
                text: qsTr("ISO")+ mytrans.emptyString
                font.bold: true
                font.pixelSize: 40
                color: Colors.white
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 10
                z: 1
            }

            Row {
                padding: 5
                spacing: 5
                topPadding: 10
                anchors.right: parent.right
                width: parent.width * 0.7
                QIconButton {
                    id: iso_increase
                    width: parent.width * 0.455
                    icon.name: "small-left"
                    opacity: enabled ? 1 : 0.5
                    defaultColor: Colors.theme.mute
                    icon.color: down ? Colors.theme.mute : pressedColor
                    pressedColor: Colors.theme.secondary
                    anchors.verticalCenter: parent.verticalCenter
                    onPressed: iso_de_timer.start()
                    onReleased:{
                        iso_de_timer.stop()
                        //  saveCallback()

                    }
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        chartCanvas.decreaseIso()
                        dsEcg.ecgSetting.isoShift  = isoShift
                        dsEcg.emit_ecgSetting()
                        // saveCallback()
                        SettingsManager.setValue("ecg/st/isoShift", isoShift,"Ecg")
                    }
                    Timer {
                        id: iso_de_timer
                        interval: 200 // Adjust the interval for speed (milliseconds)
                        repeat: true
                        onTriggered: {
                            chartCanvas.decreaseIso(
                                        ) // Call the increase function on each trigger

                        }
                    }
                }
                QIconButton {
                    id: iso_decrease
                    width: parent.width * 0.455
                    icon.name: "small-right"
                    opacity: enabled ? 1 : 0.
                    defaultColor: Colors.theme.mute
                    pressedColor: Colors.theme.secondary
                    icon.color: down ? Colors.theme.mute : pressedColor
                    anchors.verticalCenter: parent.verticalCenter


                    onPressed: iso_in_timer.start()
                    onReleased: {iso_in_timer.stop()
                        //  saveCallback()
                    }
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        chartCanvas.increaseIso()
                        dsEcg.ecgSetting.isoShift  = isoShift
                        dsEcg.emit_ecgSetting()

                        SettingsManager.setValue("ecg/st/isoShift", isoShift,"Ecg")

                        // saveCallback()
                    }
                    Timer {
                        id: iso_in_timer
                        interval: 200 // Adjust the interval for speed (milliseconds)
                        repeat: true
                        onTriggered: {
                            chartCanvas.increaseIso(
                                        ) // Call the increase function on each trigger

                        }
                    }
                }
            }
        }

        Rectangle {
            width: 240
            height: 70
            radius: 15
            color: Colors.theme.action
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            anchors.leftMargin: 20

            QText {
                text: qsTr("Lead")+ mytrans.emptyString
                font.bold: true
                font.pixelSize: 30
                color: Colors.white
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 20
                z: 1
            }

            ComboBox {
                id: st_lead
                model: QConverter.ecgLeadTypeToList(wire)
                enabled: wire === Enumerations.ECG_WIRE_3 ? false:true
                currentIndex: dsEcg.ecgSetting.lead
                onModelChanged: currentIndex = dsEcg.ecgSetting.lead
                opacity: enabled ? 1:0.5
              //  color: Color.theme.mute
                position:ComboBox.Top
                font.pixelSize: 35
                anchors.right: parent.right
                width: parent.width * 0.5
              //  backgroundColor: Color.theme.mute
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

                    dsEcg.stCurrentLead = currentIndex
                    dsEcg.emit_ecgSetting()
                    stconnection.enabled = true
                }
                Component.onCompleted: currentIndex = dsEcg.ecgSetting.lead
            }
        }


        Component.onCompleted: {


            if (wire===Enumerations.ECG_WIRE_3)
                st_lead.currentIndex=0
            else
                st_lead.currentIndex=dsEcg.ecgSetting.lead

        }

    }



}



