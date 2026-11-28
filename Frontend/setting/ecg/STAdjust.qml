import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import QtQuick.Shapes 1.7
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"

Item{
    id: stAdjustRoot

    // ISO / J adjust ranges [mSec relative to R-peak], ST point = J + ST Point offset (algorithm)
    readonly property int isoMin: -400
    readonly property int isoMax: -5
    readonly property int jMin: 0
    readonly property int jMax: 320     // J + 80 (max ST Point offset) stays inside 400 mSec template
    readonly property int shiftStep: 5

    // Applied points from algorithm (RepEcgParamResult), marks are drawn based on these values
    readonly property int isoValue: dsEcg.stIsoShift
    readonly property int jValue: dsEcg.stJShift
    readonly property int stValue: dsEcg.stStShift

    function update(){
        dsEcg.stCurrentLead = dsEcg.ecgSetting.lead     // st_lead combo is bound to stCurrentLead
        if (visible)
            dsEcg.requestStData()
    }

    // StackLayout shows and sizes this page after tab index changed, request template again when page is really shown
    onVisibleChanged: {
        if (visible)
            Qt.callLater(function() { dsEcg.requestStData() })
    }

    function clampShift(value, min, max) {
        return Math.max(min, Math.min(max, value))
    }

    // Switching Auto Adjust off continues manual adjust from the points applied by algorithm
    function beginManualAdjust() {
        if (!stAutoAdjust)
            return

        isoShift = clampShift(Math.round(isoValue / shiftStep) * shiftStep, isoMin, isoMax)
        jShift = clampShift(Math.round(jValue / shiftStep) * shiftStep, jMin, jMax)
        stAutoAdjust = false

        dsEcg.ecgSetting.isoShift = isoShift
        dsEcg.ecgSetting.jShift = jShift
        dsEcg.ecgSetting.stAdjust = stAutoAdjust

        SettingsManager.setValue("ecg/st/isoShift", isoShift, "Ecg")
        SettingsManager.setValue("ecg/st/jShift", jShift, "Ecg")
        SettingsManager.setValue("ecg/st/stAdjust", stAutoAdjust, "Ecg")
    }

    function changeIso(delta) {
        if (stAutoAdjust)
            return  // ISO is calculated by algorithm in Auto Adjust
        var value = clampShift(isoShift + delta, isoMin, isoMax)
        if (value === isoShift)
            return  // limit reached, nothing changed
        isoShift = value
        dsEcg.ecgSetting.isoShift = isoShift
        dsEcg.emit_ecgSetting()
        SettingsManager.setValue("ecg/st/isoShift", isoShift, "Ecg")
    }

    function changeJ(delta) {
        if (stAutoAdjust)
            return  // J is calculated by algorithm in Auto Adjust
        var value = clampShift(jShift + delta, jMin, jMax)
        if (value === jShift)
            return  // limit reached, nothing changed
        jShift = value
        dsEcg.ecgSetting.jShift = jShift
        dsEcg.emit_ecgSetting()
        SettingsManager.setValue("ecg/st/jShift", jShift, "Ecg")
    }

    Rectangle {
        id: content
        width: parent.width * 0.985
        height: parent.height * 0.985
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 3
        anchors.rightMargin: 3

        radius: 20
        color: "transparent"

        property real blockHeight: Math.min(70, (height * 0.34 - 30) / 2)

        Rectangle {
            id: chart
            radius: 10
            color: Qt.darker(Colors.theme.surface, 1.2)
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: separator.top
            anchors.leftMargin: 20
            anchors.rightMargin: 20
            anchors.topMargin: 15
            anchors.bottomMargin: 10

            QText {
                anchors.right: parent.right
                anchors.rightMargin: 20
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 15
                text: qsTr("msec") + mytrans.emptyString
                color: Colors.light
                font.pixelSize: 25
                font.bold: true
            }
            // Lead of ST template, at left of trace (only 5/10 wire, 3 wire has just one analyzed lead)
            ComboBox {
                id: st_lead
                model: QConverter.ecgLeadTypeToList(wire)
                enabled: wire === Enumerations.ECG_WIRE_3 ? false:true
                currentIndex: dsEcg.stCurrentLead
                onModelChanged: currentIndex = Qt.binding(function() { return dsEcg.stCurrentLead })
                color: QConst.ECG_COLOR
                backgroundColor: enabled ? Qt.lighter(chart.color, 1.5) : "transparent"
                font.pixelSize: 25
                width: 100
                height: 44
                anchors.left: parent.left
                anchors.leftMargin: 10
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
                }
            }

            // ST beat template + ISO/J/ST marks, drawn by Shape/QML items (vector, scene graph):
            // Canvas kept old texture/tile size when page is resized by StackLayout (thin stroke, no refresh on lead change)
            Item {
                id: chartArea
                anchors.left: st_lead.right
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.leftMargin: 10
                anchors.rightMargin: 70

                property var points: [] // ST beat template of stCurrentLead (normalized -100~100)

                // Template is 800 mSec with R-peak in the middle
                readonly property real msMin: -400
                readonly property real msMax: 400

                property real sidePadding: 20
                property real textBand: 40     // space for ISO/J/ST names (top) and values (bottom)
                property real lineWidth: 3
                property color lineColor: Colors.light

                property int isoMark: isoValue
                property int jMark: jValue
                property int stMark: stValue

                function msToX(ms) {
                    var x = sidePadding + (ms - msMin) / (msMax - msMin) * (width - 2 * sidePadding)
                    return Math.max(sidePadding, Math.min(x, width - sidePadding))
                }

                // Polyline of template, recalculated on new data or size change
                property var tracePath: {
                    var path = []
                    var count = points ? points.length : 0
                    if (count < 2 || width <= 0 || height <= 2 * textBand)
                        return path

                    // Fixed Y range of normalized template (-100 ~ 100)
                    var fixedRangeY = 200
                    var yScale = (height - 2 * textBand) / fixedRangeY
                    var zeroY = height / 2
                    var sampleMs = (msMax - msMin) / count

                    for (var i = 0; i < count; i++) {
                        path.push(Qt.point(msToX((i - count / 2) * sampleMs), zeroY - points[i] * yScale))
                    }
                    return path
                }

                function refreshData(newData) {
                    var data = []
                    for (var i = 0; i < newData.length; i++)
                        data.push(newData[i])
                    points = data       // new JS array: always notifies tracePath binding
                }

                Shape {
                    anchors.fill: parent
                    vendorExtensionsEnabled: true
                    smooth: true
                    visible: chartArea.tracePath.length > 1

                    ShapePath {
                        strokeColor: QConst.ECG_COLOR
                        strokeWidth: 3
                        fillColor: "transparent"
                        joinStyle: ShapePath.RoundJoin
                        capStyle: ShapePath.RoundCap

                        PathPolyline {
                            path: chartArea.tracePath
                        }
                    }
                }

                // ISO / J / ST marks
                Repeater {
                    model: 3
                    delegate: Item {
                        readonly property int markMs: [chartArea.isoMark, chartArea.jMark, chartArea.stMark][index]
                        readonly property string markName: ["ISO", "J", "ST"][index]

                        x: chartArea.msToX(markMs)
                        width: 0
                        height: chartArea.height

                        Rectangle {
                            x: -chartArea.lineWidth / 2
                            y: chartArea.textBand
                            width: chartArea.lineWidth
                            height: parent.height - 2 * chartArea.textBand
                            color: chartArea.lineColor
                        }
                        QText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            y: chartArea.textBand - height - 5
                            text: markName
                            color: Colors.white
                            font.family: QConst.T_FONT_ANTON
                            font.pixelSize: 20
                        }
                        QText {
                            anchors.horizontalCenter: parent.horizontalCenter
                            y: parent.height - chartArea.textBand + 5
                            text: markMs
                            color: Colors.white
                            font.family: QConst.T_FONT_ANTON
                            font.pixelSize: 20
                        }
                    }
                }

                // enabled by page visibility (StackLayout), not stCurrentIndex:
                // tab click breaks stTab.currentIndex binding, so stCurrentIndex may differ from shown tab
                Connections {
                    id: stconnection
                    enabled: stAdjustRoot.visible
                    target: dsEcg
                    function onStDataUpdated(newData) {
                        chartArea.refreshData(newData)
                    }
                }
            }
        }

        Rectangle {
            id: separator
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: 20
            anchors.rightMargin: 20
            anchors.bottom: controls.top
            anchors.bottomMargin: 10
            color: Colors.theme.mute
            radius: 10
            height: 5
        }

        // [ST Point | ISO] / [Auto Adjust | J], column widths relative to page width
        Grid {
            id: controls
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.leftMargin: 20
            anchors.rightMargin: 20
            anchors.bottomMargin: 20
            columns: 2
            rowSpacing: 10
            columnSpacing: 20

            property real availableWidth: width - columnSpacing
            property real settingWidth: availableWidth * 0.5
            property real adjustWidth: availableWidth * 0.5

            // ROW 1 - ST Point
            Rectangle {
                width: controls.settingWidth
                height: content.blockHeight
                radius: 15
                color: Colors.theme.action

                QText {
                    text: qsTr("ST Point")+ mytrans.emptyString
                    width: st_point.x - anchors.leftMargin - 10
                    font.pixelSize: 24
                    fontSizeMode: Text.HorizontalFit
                    minimumPixelSize: 14
                    color: Colors.white
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 15
                    z: 1
                }

                ComboBox {
                    id: st_point
                    model: QConverter.ecgStPointToList()
                    currentIndex: stOffset
                    position:ComboBox.Top
                    font.pixelSize: 22
                    anchors.right: parent.right
                    anchors.rightMargin: 10
                    width: parent.width * 0.55
                    height: Math.min(implicitHeight, parent.height - 10)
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

                        dsEcg.ecgSetting.stOffset = stOffset = currentIndex
                        dsEcg.emit_ecgSetting()

                        SettingsManager.setValue("ecg/st/stOffset", stOffset, "Ecg")
                    }
                }
            }

            // ROW 1 - ISO
            Rectangle {
                width: controls.adjustWidth
                height: content.blockHeight
                radius: 15
                color: Colors.theme.action

                QText {
                    text: qsTr("ISO")+ mytrans.emptyString
                    opacity: stAutoAdjust ? 0.5 : 1     // ISO/J not adjustable in Auto Adjust
                    width: parent.width * 0.3 - anchors.leftMargin
                    font.pixelSize: 36
                    fontSizeMode: Text.HorizontalFit
                    minimumPixelSize: 14
                    color: Colors.white
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 10
                    z: 1
                }

                Row {
                    padding: 5
                    spacing: 5
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width * 0.7
                    QIconButton {
                        id: iso_decrease
                        width: parent.width * 0.455
                        icon.name: "small-left"
                        enabled: !stAutoAdjust && isoValue > isoMin
                        opacity: enabled ? 1 : 0.5
                        defaultColor: Colors.theme.mute
                        pressedColor: Colors.theme.secondary
                        icon.color: down ? Colors.theme.mute : pressedColor
                        anchors.verticalCenter: parent.verticalCenter
                        onClicked: {
                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                            changeIso(-shiftStep)
                        }
                        Timer {
                            interval: 200 // Adjust the interval for speed (milliseconds)
                            repeat: true
                            running: iso_decrease.pressed
                            onTriggered: changeIso(-shiftStep)
                        }
                    }
                    QIconButton {
                        id: iso_increase
                        width: parent.width * 0.455
                        icon.name: "small-right"
                        enabled: !stAutoAdjust && isoValue < isoMax
                        opacity: enabled ? 1 : 0.5
                        defaultColor: Colors.theme.mute
                        pressedColor: Colors.theme.secondary
                        icon.color: down ? Colors.theme.mute : pressedColor
                        anchors.verticalCenter: parent.verticalCenter
                        onClicked: {
                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                            changeIso(shiftStep)
                        }
                        Timer {
                            interval: 200 // Adjust the interval for speed (milliseconds)
                            repeat: true
                            running: iso_increase.pressed
                            onTriggered: changeIso(shiftStep)
                        }
                    }
                }
            }

            // ROW 2 - Auto Adjust
            Rectangle {
                width: controls.settingWidth
                height: content.blockHeight
                radius: 15
                color: Colors.theme.action

                QText {
                    text: qsTr("Auto Adjust")+ mytrans.emptyString
                    width: st_auto_adjust.x - anchors.leftMargin - 10
                    font.pixelSize: 24
                    fontSizeMode: Text.HorizontalFit
                    minimumPixelSize: 14
                    color: Colors.white
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 15
                    z: 1
                }

                Switch {
                    id: st_auto_adjust
                    checked: stAutoAdjust
                    anchors.right: parent.right
                    anchors.rightMargin: 20
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        if (!checked) {
                            // keep current points (applied by algorithm) as manual points
                            beginManualAdjust()
                        } else {
                            stAutoAdjust = true
                            dsEcg.ecgSetting.stAdjust = stAutoAdjust
                            SettingsManager.setValue("ecg/st/stAdjust", stAutoAdjust, "Ecg")
                        }
                        dsEcg.emit_ecgSetting()

                        // keep binding, stAutoAdjust is also updated from ecgSetting
                        checked = Qt.binding(function() { return stAutoAdjust })
                    }
                }
            }

            // ROW 2 - J
            Rectangle {
                width: controls.adjustWidth
                height: content.blockHeight
                radius: 15
                color: Colors.theme.action

                QText {
                    text: qsTr("J")+ mytrans.emptyString
                    opacity: stAutoAdjust ? 0.5 : 1     // ISO/J not adjustable in Auto Adjust
                    width: parent.width * 0.3 - anchors.leftMargin
                    font.pixelSize: 36
                    fontSizeMode: Text.HorizontalFit
                    minimumPixelSize: 14
                    color: Colors.white
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    z: 1
                }

                Row {
                    padding: 5
                    spacing: 5
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width * 0.7
                    QIconButton {
                        id: j_decrease
                        width: parent.width * 0.455
                        icon.name: "small-left"
                        enabled: !stAutoAdjust && jValue > jMin
                        opacity: enabled ? 1 : 0.5
                        defaultColor: Colors.theme.mute
                        pressedColor: Colors.theme.secondary
                        icon.color: down ? Colors.theme.mute : pressedColor
                        anchors.verticalCenter: parent.verticalCenter
                        onClicked: {
                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                            changeJ(-shiftStep)
                        }
                        Timer {
                            interval: 200 // Adjust the interval for speed (milliseconds)
                            repeat: true
                            running: j_decrease.pressed
                            onTriggered: changeJ(-shiftStep)
                        }
                    }
                    QIconButton {
                        id: j_increase
                        width: parent.width * 0.455
                        icon.name: "small-right"
                        enabled: !stAutoAdjust && jValue < jMax
                        opacity: enabled ? 1 : 0.5
                        defaultColor: Colors.theme.mute
                        pressedColor: Colors.theme.secondary
                        icon.color: down ? Colors.theme.mute : pressedColor
                        anchors.verticalCenter: parent.verticalCenter
                        onClicked: {
                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                            changeJ(shiftStep)
                        }
                        Timer {
                            interval: 200 // Adjust the interval for speed (milliseconds)
                            repeat: true
                            running: j_increase.pressed
                            onTriggered: changeJ(shiftStep)
                        }
                    }
                }
            }
        }

        Component.onCompleted: stAdjustRoot.update()
    }
}
