pragma Singleton

import QSetting 1.0
import QDateTime 1.0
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

QtObject {
    objectName: "Record"
    property string name: qsTr("Record Setup") + mytrans.emptyString
    property string icon: "record"
    property var tabs: [qsTr("Setup") + mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:0
    property ButtonGroup groupBtn
    property var buttons
    property var model
    property date currentTime: new Date()

    property int waveform1: SettingsManager.getValue("recorder/waveform1", Enumerations.REC_WAVEFORM_ECGI,   Enumerations.QSETTING_TYPE_INT, "Recorder")
    property int waveform2: SettingsManager.getValue("recorder/waveform2", Enumerations.REC_WAVEFORM_ECGII,  Enumerations.QSETTING_TYPE_INT, "Recorder")
    property int waveform3: SettingsManager.getValue("recorder/waveform3", Enumerations.REC_WAVEFORM_ECGIII, Enumerations.QSETTING_TYPE_INT, "Recorder")
    property int recTime:           SettingsManager.getValue("recorder/recTime",           Enumerations.REC_TIME_10s,                Enumerations.QSETTING_TYPE_INT, "Recorder")
    property int recDelay:          SettingsManager.getValue("recorder/recDelay",          Enumerations.REC_DELAY_Off,               Enumerations.QSETTING_TYPE_INT, "Recorder")
    property int recSweep:          SettingsManager.getValue("recorder/recSweep",          Enumerations.REC_SWEEP_25,                Enumerations.QSETTING_TYPE_INT, "Recorder")
    property int periodicInterval:  SettingsManager.getValue("recorder/periodicInterval",  Enumerations.REC_PERIODIC_INTERVAL_Off,   Enumerations.QSETTING_TYPE_INT, "Recorder")

    // ─── Waveform enum values (index = REC_WAVEFORM enum value) ───────────────
    // These are ALL possible waveform labels, indexed by their enum value.
    // OFF = index 16 (REC_WAVEFORM_OFF)
    readonly property var allWaveformLabels: [
        "ECG-I", "ECG-II", "ECG-III", "ECG-aVR", "ECG-aVL", "ECG-aVF",
        "ECG-V1", "ECG-V2", "ECG-V3", "ECG-V4", "ECG-V5", "ECG-V6",
        "IBP1", "IBP2", "SpO2", "RESP", "Gas", "OFF"
    ]

    // ─── REC_WAVEFORM enum indices for each lead ──────────────────────────────
    readonly property int oFF_INDEX:   17   // REC_WAVEFORM_OFF

    // ECG indices that are valid per wire type
    // wire=3  → I, II, III  (+non-ECG + OFF)
    // wire=5  → I, II, III, aVR, aVL, aVF, V(=V1 slot)  (+non-ECG + OFF)
    // wire=10 → all ECGs  (+non-ECG + OFF)
    readonly property var ecgIndices3:  [0, 1, 2]
    readonly property var ecgIndices5:  [0, 1, 2, 3, 4, 5, 6]   // V maps to REC_WAVEFORM_ECGV1 (index 6)
    readonly property var ecgIndices10: [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]

    readonly property var nonEcgIndices: [12, 13, 14, 15, 16]  // IBP1, IBP2, SpO2, RESP

    // ─── Build available waveform list for current wire ───────────────────────
    // Returns array of { label, enumIndex } objects
    property var availableWaveforms: {
        var wire = (typeof dsEcg !== "undefined") ? dsEcg.ecgSetting.wire : Enumerations.ECG_WIRE_3
        var ecgSet
        if (wire === Enumerations.ECG_WIRE_10) {
            ecgSet = ecgIndices10
        } else if (wire === Enumerations.ECG_WIRE_5) {
            ecgSet = ecgIndices5
        } else {
            ecgSet = ecgIndices3
        }

        var result = []
        for (var i = 0; i < ecgSet.length; i++) {
            result.push({ label: allWaveformLabels[ecgSet[i]], enumIndex: ecgSet[i] })
        }
        for (var j = 0; j < nonEcgIndices.length; j++) {
            result.push({ label: allWaveformLabels[nonEcgIndices[j]], enumIndex: nonEcgIndices[j] })
        }
        result.push({ label: "OFF", enumIndex: oFF_INDEX })
        return result
    }

    // ─── Helpers: convert between combobox position and enum index ────────────
    function enumToComboIndex(enumIdx) {
        for (var i = 0; i < availableWaveforms.length; i++) {
            if (availableWaveforms[i].enumIndex === enumIdx) return i
        }
        // Fallback: return OFF position
        return availableWaveforms.length - 1
    }

    function comboToEnumIndex(comboIdx) {
        if (comboIdx < 0 || comboIdx >= availableWaveforms.length) return oFF_INDEX
        return availableWaveforms[comboIdx].enumIndex
    }

    // ─── Waveform display labels for ComboBoxes ───────────────────────────────
    property var waveformDisplayLabels: {
        var arr = []
        for (var i = 0; i < availableWaveforms.length; i++) {
            arr.push(availableWaveforms[i].label)
        }
        return arr
    }

    // ─── Clamp waveform enum values when wire changes ─────────────────────────
    function clampWaveformsToWire() {
        var valid = availableWaveforms.map(function(w) { return w.enumIndex })
        if (valid.indexOf(waveform1) === -1) {
            waveform1 = valid[0]
            SettingsManager.setValue("recorder/waveform1", waveform1, "Recorder")
        }
        if (valid.indexOf(waveform2) === -1) {
            waveform2 = valid.length > 1 ? valid[1] : oFF_INDEX
            SettingsManager.setValue("recorder/waveform2", waveform2, "Recorder")
        }
        if (valid.indexOf(waveform3) === -1) {
            waveform3 = oFF_INDEX
            SettingsManager.setValue("recorder/waveform3", waveform3, "Recorder")
        }
        ensureUniqueWaveforms()
    }

    // ─── Unique waveform enforcement ──────────────────────────────────────────
    // OFF (16) is allowed on multiple channels — only real signals must be unique.
    function ensureUniqueWaveforms() {
        // waveform1 vs waveform2
        if (waveform1 !== oFF_INDEX && waveform1 === waveform2) {
            waveform2 = _findUnused([waveform1, waveform3])
            SettingsManager.setValue("recorder/waveform2", waveform2, "Recorder")
        }
        // waveform1 vs waveform3
        if (waveform1 !== oFF_INDEX && waveform1 === waveform3) {
            waveform3 = _findUnused([waveform1, waveform2])
            SettingsManager.setValue("recorder/waveform3", waveform3, "Recorder")
        }
        // waveform2 vs waveform3
        if (waveform2 !== oFF_INDEX && waveform2 === waveform3) {
            waveform3 = _findUnused([waveform1, waveform2])
            SettingsManager.setValue("recorder/waveform3", waveform3, "Recorder")
        }
    }

    // Returns first available enum index not already in 'used', preferring OFF
    function _findUnused(used) {
        // First try OFF — always safe
        if (used.indexOf(oFF_INDEX) === -1) return oFF_INDEX
        // Otherwise find first available signal not in use
        for (var i = 0; i < availableWaveforms.length; i++) {
            var idx = availableWaveforms[i].enumIndex
            if (used.indexOf(idx) === -1) return idx
        }
        return oFF_INDEX
    }

    // ─── Delay/Time validation ────────────────────────────────────────────────
    property var recDelayValues:   ["5 sec", "10 sec", "15 sec", "Off"]
    property var recDelaySeconds:  [5, 10, 15, 0]

    property var recTimeValues:    ["10 sec", "20 sec", "30 sec", "Continuous"]
    property var recTimeSeconds:   [10, 20, 30, Infinity]

    property var disabledDelayTexts: {
        var timeSec = recTimeSeconds[recTime]
        var arr = []
        for (var i = 0; i < recDelayValues.length; i++) {
            if (recDelaySeconds[i] >= timeSec) {
                arr.push(recDelayValues[i])
            }
        }
        return arr
    }

    function validateDelayTime() {
        var timeSec  = recTimeSeconds[recTime]
        var delaySec = recDelaySeconds[recDelay]
        if (delaySec >= timeSec) {
            for (var i = recDelayValues.length - 1; i >= 0; i--) {
                if (recDelaySeconds[i] < timeSec) {
                    recDelay = i
                    break
                }
            }
            SettingsManager.setValue("recorder/recDelay", recDelay, "Recorder")
        }
    }

    // ─── Start/Stop recorder ──────────────────────────────────────────────────
    function startStopRecorder(checked) {
        dsRecorder.recorderSetting.start = checked
        dsRecorder.recorderSetting.date  = SystemDateTime.dateStringToLocalString(
                    Qt.formatDate(currentTime, "yyyy-MM-dd"), "yyyy-MM-dd", "yyyy-MM-dd")
        dsRecorder.recorderSetting.time  = Qt.formatTime(currentTime, "hh:mm:ss")

        dsRecorder.recorderSetting.waveform1        = waveform1
        dsRecorder.recorderSetting.waveform2        = waveform2
        dsRecorder.recorderSetting.waveform3        = waveform3
        dsRecorder.recorderSetting.recTime          = recTime
        dsRecorder.recorderSetting.recDelay         = recDelay
        dsRecorder.recorderSetting.recSweep         = recSweep
        dsRecorder.recorderSetting.periodicInterval = periodicInterval

        dsRecorder.emit_recorderSetting()
    }

    // ─── Quick key (dock) Record: same as Record / Record Stop button below ───
    readonly property bool recording: start.checked
    function setRecording(on) {
        start.checked = on      // start.onCheckedChanged -> startStopRecorder() with current setup
    }

    // ─── Buttons ──────────────────────────────────────────────────────────────
    groupBtn: ButtonGroup {
        id: actionBtnsID
        checkState: Qt.Unchecked
    }

    buttons: VisualItemModel {
        Button {
            id: start
            width:  BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            checkable: true
            checked: false
            opacity: enabled ? 1 : 0.8
            enabled: true

            text: checked ? qsTr("Record Stop") + mytrans.emptyString
                          : qsTr("Record")       + mytrans.emptyString

            onCheckedChanged: {
                startStopRecorder(checked)
            }

            Connections {
                target: dsRecorder
                function onRecorderSettingChanged(){
                    //  console.log("onRecorderSettingChanged")
                    // console.log(dsRecorder.recorderSetting.stop)
                    if (!dsRecorder.recorderSetting.start) {
                        start.checked = false
                    }
                }
            }
        }


        QWaitButton {
            id: clearAllTasksBtn
            width:  BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            checkable: false
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            defaultText: qsTr("Clear All Tasks") + mytrans.emptyString
            opacity: enabled ? 1 : 0.8

            onClicked: {
                var dialog = confirmDialogComponent.createObject(Overlay.overlay)
                dialog.open()
                dialog.closed.connect(function() { dialog.destroy() })
            }
        }
    }

    // ─── Setup UI ─────────────────────────────────────────────────────────────
    property var setup: ObjectModel {
        id: setupModel

        // Row 1 — Waveform 1  |  Recording Delay
        RowLayout {
            width: parent.width
            height: 40
            Layout.alignment: Qt.AlignHCenter

            Item { width: 210; height: parent.height
                QText { anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Waveform 1") + mytrans.emptyString } }

            Item { width: 210; height: parent.height
                ComboBox {
                    id: _waveform1
                    anchors.verticalCenter: parent.verticalCenter
                    model: waveformDisplayLabels
                    currentIndex: enumToComboIndex(waveform1)

                    // Disable items that are chosen by the other channels
                    // (but NOT OFF — two channels may both be OFF)
                    disabledValues: {
                        var arr = []
                        if (waveform2 !== oFF_INDEX) arr.push(allWaveformLabels[waveform2])
                        if (waveform3 !== oFF_INDEX) arr.push(allWaveformLabels[waveform3])
                        return arr
                    }

                    onActivated: {
                        waveform1 = comboToEnumIndex(currentIndex)
                        ensureUniqueWaveforms()
                        dsDevice.playeSound(3)
                        SettingsManager.setValue("recorder/waveform1", waveform1, "Recorder")
                    }
                    // Keep combo in sync when waveform1 changes externally
                    Binding { target: _waveform1; property: "currentIndex"; value: enumToComboIndex(waveform1) }
                }
            }

            Item { width: 210; height: parent.height
                QText { anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Recording Delay") + mytrans.emptyString } }

            Item { width: 210; height: parent.height
                ComboBox {
                    id: _recDelay
                    anchors.verticalCenter: parent.verticalCenter
                    model: recDelayValues
                    currentIndex: recDelay
                    disabledValues: disabledDelayTexts
                    onActivated: {
                        recDelay = currentIndex
                        validateDelayTime()
                        dsDevice.playeSound(3)
                        SettingsManager.setValue("recorder/recDelay", recDelay, "Recorder")
                    }
                }
            }
        }

        // Row 2 — Waveform 2  |  Recording Time
        RowLayout {
            width: parent.width
            height: 40
            Layout.alignment: Qt.AlignHCenter

            Item { width: 210; height: parent.height
                QText { anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Waveform 2") + mytrans.emptyString } }

            Item { width: 210; height: parent.height
                ComboBox {
                    id: _waveform2
                    anchors.verticalCenter: parent.verticalCenter
                    model: waveformDisplayLabels
                    currentIndex: enumToComboIndex(waveform2)

                    disabledValues: {
                        var arr = []
                        if (waveform1 !== oFF_INDEX) arr.push(allWaveformLabels[waveform1])
                        if (waveform3 !== oFF_INDEX) arr.push(allWaveformLabels[waveform3])
                        return arr
                    }

                    onActivated: {
                        waveform2 = comboToEnumIndex(currentIndex)
                        ensureUniqueWaveforms()
                        dsDevice.playeSound(3)
                        SettingsManager.setValue("recorder/waveform2", waveform2, "Recorder")
                    }
                    Binding { target: _waveform2; property: "currentIndex"; value: enumToComboIndex(waveform2) }
                }
            }

            Item { width: 210; height: parent.height
                QText { anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Recording Time") + mytrans.emptyString } }

            Item { width: 210; height: parent.height
                ComboBox {
                    id: _recTime
                    anchors.verticalCenter: parent.verticalCenter
                    model: recTimeValues
                    currentIndex: recTime
                    onActivated: {
                        recTime = currentIndex
                        validateDelayTime()
                        dsDevice.playeSound(3)
                        SettingsManager.setValue("recorder/recTime", recTime, "Recorder")
                    }
                }
            }
        }

        // Row 3 — Waveform 3  |  Recording Sweep
        RowLayout {
            width: parent.width
            height: 40
            Layout.alignment: Qt.AlignHCenter

            Item { width: 210; height: parent.height
                QText { anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Waveform 3") + mytrans.emptyString } }

            Item { width: 210; height: parent.height
                ComboBox {
                    id: _waveform3
                    anchors.verticalCenter: parent.verticalCenter
                    model: waveformDisplayLabels
                    currentIndex: enumToComboIndex(waveform3)

                    disabledValues: {
                        var arr = []
                        if (waveform1 !== oFF_INDEX) arr.push(allWaveformLabels[waveform1])
                        if (waveform2 !== oFF_INDEX) arr.push(allWaveformLabels[waveform2])
                        return arr
                    }

                    onActivated: {
                        waveform3 = comboToEnumIndex(currentIndex)
                        ensureUniqueWaveforms()
                        dsDevice.playeSound(3)
                        SettingsManager.setValue("recorder/waveform3", waveform3, "Recorder")
                    }
                    Binding { target: _waveform3; property: "currentIndex"; value: enumToComboIndex(waveform3) }
                }
            }

            Item { width: 210; height: parent.height
                QText { anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Recording Sweep") + mytrans.emptyString } }

            Item { width: 210; height: parent.height
                ComboBox {
                    id: _recSweep
                    unit: qsTr("mm/s")
                    anchors.verticalCenter: parent.verticalCenter
                    model: ["6", "12.5", "25"]
                    currentIndex: recSweep
                    onActivated: {
                        recSweep = currentIndex
                        dsDevice.playeSound(3)
                        SettingsManager.setValue("recorder/recSweep", recSweep, "Recorder")
                    }
                }
            }
        }

        // Row 4 — Periodic Interval
        RowLayout {
            width: parent.width
            height: 40
            Layout.alignment: Qt.AlignHCenter

            Item { width: 210; height: parent.height
                QText { anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Periodic Interval") + mytrans.emptyString } }

            Item { width: 210; height: parent.height
                ComboBox {
                    id: _periodicInterval
                    anchors.verticalCenter: parent.verticalCenter
                    model: ["15 min", "30 min", "1 hour", "2 hour", "4 hour", "8 hour", "12 hour", "24 hour", "Off"]
                    currentIndex: periodicInterval
                    onActivated: {
                        periodicInterval = currentIndex
                        dsDevice.playeSound(3)
                        SettingsManager.setValue("recorder/periodicInterval", periodicInterval, "Recorder")
                    }
                }
            }

            Item { width: 210; height: parent.height }
            Item { width: 210; height: parent.height }
        }

        // Recording status indicator
        Item {
            width: parent.width
            height: 70

            Row {
                anchors.centerIn: parent
                spacing: 15

                Rectangle {
                    id: recIndicator
                    visible: start.checked
                    width: 16; height: 16; radius: 8
                    anchors.verticalCenter: parent.verticalCenter
                    color: "#E74C3C"

                    SequentialAnimation on scale {
                        running: start.checked; loops: Animation.Infinite
                        NumberAnimation { from: 1.0; to: 1.3; duration: 800; easing.type: Easing.InOutQuad }
                        NumberAnimation { from: 1.3; to: 1.0; duration: 800; easing.type: Easing.InOutQuad }
                    }
                    SequentialAnimation on opacity {
                        running: start.checked; loops: Animation.Infinite
                        NumberAnimation { from: 1.0; to: 0.6; duration: 800; easing.type: Easing.InOutQuad }
                        NumberAnimation { from: 0.6; to: 1.0; duration: 800; easing.type: Easing.InOutQuad }
                    }
                    Behavior on color { ColorAnimation { duration: 200 } }
                }

                QText {
                    text: qsTr("Recording in progress...") + mytrans.emptyString
                    visible: start.checked
                    font.pixelSize: 18
                    font.bold: start.checked
                    color: start.checked ? "#E74C3C" : "#7F8C8D"
                    anchors.verticalCenter: parent.verticalCenter
                    Behavior on color { ColorAnimation { duration: 200 } }
                }
            }
        }
    }

    // ─── Confirm clear-all dialog ─────────────────────────────────────────────
    property Component confirmDialogComponent: Dialog {
        id: confirmDialog
        title: qsTr("Confirm Clear All Tasks") + mytrans.emptyString
        modal: true
        standardButtons: Dialog.NoButton
        anchors.centerIn: Overlay.overlay
        width: 450; height: 220

        header: RShape {
            color: Colors.theme.primary
            height: 50; width: parent.width
            tlRadius: 10; trRadius: 10; brRadius: 0; blRadius: 0

            QText {
                text: qsTr("Confirm Clear All Tasks") + mytrans.emptyString
                font.pixelSize: 20
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left; anchors.leftMargin: 15
                color: "white"
            }
        }

        background: Rectangle {
            width: parent.width; height: parent.height
            radius: 10; color: Colors.theme.foreground
        }

        contentItem: Column {
            spacing: 20; padding: 20; width: parent.width
            QText {
                text: qsTr("Are you sure you want to cancel all manual and automatic recordings?")
                      + mytrans.emptyString
                font.pixelSize: 16
                wrapMode: Text.WordWrap
                width: parent.width - 30
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }

        footer: RShape {
            color: Colors.theme.foreground
            implicitHeight: 60; width: parent.width
            tlRadius: 0; trRadius: 0; brRadius: 10; blRadius: 10

            Row {
                spacing: 15; anchors.centerIn: parent
                Button {
                    text: qsTr("Cancel") + mytrans.emptyString
                    onClicked: { dsDevice.playeSound(3); confirmDialog.close() }
                }
                Button {
                    text: qsTr("Yes") + mytrans.emptyString
                    onClicked: {
                        start.checked = false

                        // ── Clear All: force periodicInterval=Off before emitting ──
                        dsRecorder.recorderSetting.start            = false
                        dsRecorder.recorderSetting.periodicInterval = Enumerations.REC_PERIODIC_INTERVAL_Off
                        dsRecorder.recorderSetting.waveform1        = waveform1
                        dsRecorder.recorderSetting.waveform2        = waveform2
                        dsRecorder.recorderSetting.waveform3        = waveform3
                        dsRecorder.recorderSetting.recTime          = recTime
                        dsRecorder.recorderSetting.recDelay         = recDelay
                        dsRecorder.recorderSetting.recSweep         = recSweep
                        dsRecorder.emit_recorderSetting()

                        if (typeof quickRecordBtn !== "undefined")
                        quickRecordBtn.checked = false
                        confirmDialog.close()
                        periodicInterval = Enumerations.REC_PERIODIC_INTERVAL_Off
                        SettingsManager.setValue("recorder/periodicInterval", periodicInterval, "Recorder")
                    }
                }
            }
        }
    }

    // ─── Connections: react to wire changes ───────────────────────────────────
    property var _wireWatcher: Connections {
        target: (typeof dsEcg !== "undefined") ? dsEcg : null
        function onEcgSettingChanged() {
            // availableWaveforms is a computed property — re-evaluate and clamp
            clampWaveformsToWire()
        }
    }

    // ─── Model ────────────────────────────────────────────────────────────────
    model: VisualItemModel {
        TableModel {
            model: setup
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }
    }

    Component.onCompleted: {
        clampWaveformsToWire()
        validateDelayTime()
    }
}
