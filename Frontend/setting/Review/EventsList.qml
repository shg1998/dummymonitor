import QDateTime 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/qml/models/alarm"

Item {
    id: root
    anchors.fill: parent
    width: 800
    height: 450

    property var trendEventSignals: []
    property bool isLoading: false



    Connections {
        target: dsDB
        function onEventTrendsChanged(value) {
          //  console.log("onEventTrendsChanged");
            isLoading = false
            Qt.callLater(function() { root.handleModelUpdate(value.trendEventSignal) })
        }
    }

    function handleModelUpdate(value) {
       // console.log("Received data count:", value ? value.length : 0)
        if (value && value.length > 0) {
          //  console.log("First item - pId:", value[0].pId)
          //  console.log("First item - mainSignal:", value[0].mainSignal)
          //  console.log("First item - alarmMsg:", value[0].alarmMsg)
          //  console.log("First item - timestamp:", value[0].timestamp)
        }
        trendEventSignals = value
    }

    function requestDataUpdate() {
        isLoading = true
        dsDB.dbCom.target = Enumerations.DBCOMTARGET_TrendEventSignal_OPEN
        dsDB.emit_dbCom()
    }

    ListView {
        id: listView
        anchors.fill: parent
        spacing: 5
        clip: true
        cacheBuffer: 400
        reuseItems: true

        model: trendEventSignals.length

        delegate: Item {
            width: listView.width
            height: 55

            property var eventData: (index >= 0 && index < root.trendEventSignals.length) ? root.trendEventSignals[index] : null

            Rectangle {
                anchors.fill: parent
                color: "#2c3e50"
                radius: 8
                //                border.color: "#34495e"
                //                border.width: 1

                Row {
                    anchors.fill: parent
                    anchors.margins: 2
                    spacing: 5

                    // 20% - Alarm Message Area
                    Rectangle {
                        width: parent.width * 0.20 - 5
                        height: parent.height
                        color: "#34495e"
                        radius: 4

                        Column {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 5

                            Text {
                                width: parent.width
                                text: (eventData && eventData.alarmMsg) ? eventData.alarmMsg : "No alarm message"
                                color: "#e74c3c"
                                font.pixelSize: 14
                                font.bold: true
                                wrapMode: Text.WordWrap
                                elide: Text.ElideRight
                                //  maximumLineCount: 4
                            }

                            Text {
                                width: parent.width
                                text: {
                                    if (eventData && eventData.timestamp) {
                                        var date = new Date(eventData.timestamp)
                                        return Qt.formatDateTime(date, "yyyy-MM-dd hh:mm:ss")
                                    }
                                    return qsTr("No timestamp")+ mytrans.emptyString
                                }
                                color: "#ecf0f1"
                                font.pixelSize: 10
                            }

                        }
                    }


                    // 80% - Signal Chart Area
                    Rectangle {
                        width: parent.width * 0.80 - 15
                        height: parent.height
                        color: "#1a1a1a"
                        radius: 4

                        Canvas {
                            id: signalCanvas
                            anchors.fill: parent
                            anchors.margins: 5
                            renderStrategy: Canvas.Threaded

                            property var signalData: []
                            property real yMin: -100
                            property real yMax: 200
                            property color signalColor: "#3498db"
                            property int mainSignalType: 0
                            property var currentEventData: null

                            onSignalDataChanged: {
                                requestPaint()
                            }

                            onCurrentEventDataChanged: {
                                updateSignalData()
                            }

                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.clearRect(0, 0, width, height)

                                if (signalData.length === 0) {
                                    ctx.fillStyle = "#95a5a6"
                                    ctx.font = "12px sans-serif"
                                    var text = qsTr("No signal data")+ mytrans.emptyString
                                    var textWidth = ctx.measureText(text).width

                                    ctx.fillText(text, (width - textWidth) / 2, height / 2)
                                    return
                                }

                                // drawGrid(ctx)
                                drawSignal(ctx)
                            }

                            function drawGrid(ctx) {
                                ctx.strokeStyle = "#34495e"
                                ctx.lineWidth = 0.5

                                // خطوط عمودی (زمان)
                                for (var i = 0; i <= 3; i += 5) {
                                    var x = (i / 30) * width
                                    ctx.beginPath()
                                    ctx.moveTo(x, 0)
                                    ctx.lineTo(x, height)
                                    ctx.stroke()
                                }

                                // خطوط افقی
                                //                                for (var j = 0; j <= 10; j++) {
                                //                                    var y = (j / 10) * height
                                //                                    ctx.beginPath()
                                //                                    ctx.moveTo(0, y)
                                //                                    ctx.lineTo(width, y)
                                //                                    ctx.stroke()
                                //                                }
                            }

                            function drawSignal(ctx) {
                                if (signalData.length === 0) return

                                ctx.strokeStyle = signalColor
                                ctx.lineWidth = 2
                                ctx.lineCap = "round"
                                ctx.lineJoin = "round"
                                ctx.beginPath()

                                var dataMin = Infinity
                                var dataMax = -Infinity

                                for (var i = 0; i < signalData.length; i++) {
                                    var value = signalData[i]
                                    if (Array.isArray(value) && value.length > 0) {
                                        value = value[0]
                                    }
                                    if (value < dataMin) dataMin = value
                                    if (value > dataMax) dataMax = value
                                }

                                var range = dataMax - dataMin
                                if (range === 0) range = 1

                                // همه دیتا را در عرض موجود نمایش می‌دهیم
                                for (var i = 0; i < signalData.length; i++) {
                                    var x = (i / signalData.length) * width

                                    var value = signalData[i]
                                    if (Array.isArray(value) && value.length > 0) {
                                        value = value[0]
                                    }

                                    var normalizedValue = (value - dataMin) / range
                                    var y = height - (normalizedValue * height)

                                    if (i === 0) {
                                        ctx.moveTo(x, y)
                                    } else {
                                        ctx.lineTo(x, y)
                                    }
                                }

                                ctx.stroke()
                            }

                            function updateSignalData() {
                                if (!currentEventData) {
                                    signalData = []
                                    return
                                }

                                mainSignalType = currentEventData.mainSignal || 0

                                var data = null

                                switch(mainSignalType) {
                                case 0: // ECG
                                    data = currentEventData.ecgData
                                    yMin = -2
                                    yMax = 2
                                    signalColor = QConst.ECG_COLOR
                                    break
                                case 1: // SPO2
                                    data = currentEventData.signalData
                                    yMin = 0
                                    yMax = 100
                                    signalColor = QConst.SPO2_COLOR
                                    break
                                case 2: // RESP
                                    data = currentEventData.respData
                                    yMin = -50
                                    yMax = 50
                                    signalColor = QConst.RESP_COLOR
                                    break
                                case 3: // IBP
                                    data = currentEventData.ibpData
                                    yMin = 0
                                    yMax = 50
                                    signalColor = QConst.IBP1_COLOR
                                    break
                                case 4: // GAS
                                    data = currentEventData.gasData
                                    yMin = 0
                                    yMax = 200
                                    signalColor = QConst.GAS_COLOR
                                    break
                                }

                                // تبدیل داده به array ساده
                                if (data) {
                                    if (Array.isArray(data)) {
                                        signalData = data
                                    } else if (data.length !== undefined) {
                                        // تبدیل QVector به Array
                                        var tempArray = []
                                        for (var i = 0; i < data.length; i++) {
                                            tempArray.push(data[i])
                                        }
                                        signalData = tempArray
                                    } else {
                                        signalData = []
                                    }
                                } else {
                                    signalData = []
                                }
                            }

                            Component.onCompleted: {
                                currentEventData = eventData
                                updateSignalData()
                            }

                            Connections {
                                target: root
                                function onTrendEventSignalsChanged() {
                                    signalCanvas.currentEventData = eventData
                                }
                            }
                        }

                        // Signal Type Label
                        Rectangle {
                            anchors.top: parent.top
                            anchors.left: parent.left
                            anchors.margins: 8
                            width: 60
                            height: 25
                            color: "transparent"
                            radius: 3
                            z: 10

                            Text {
                                anchors.centerIn: parent
                                text: {
                                    if (eventData) {
                                        var mainSig = eventData.mainSignal || 0
                                        switch(mainSig) {
                                        case 0: return "ECG"
                                        case 1: return "SPO2"
                                        case 2: return "RESP"
                                        case 3: return "IBP"
                                        case 4: return "GAS"
                                        default: return "N/A"
                                        }
                                    }
                                    return qsTr("N/A")
                                }
                                color: "#ecf0f1"
                                font.pixelSize: 12
                                font.bold: true
                            }
                        }

                        // Scale Labels
                        Column {
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.rightMargin: 5
                            spacing: 0
                            z: 10

                            Repeater {
                                model: 3
                                Text {
                                    text: {
                                        if (eventData) {
                                            var mainSig = eventData.mainSignal || 0
                                            var max = 100, min = -100

                                            switch(mainSig) {
                                            case 0: max = 2; min = -2; break
                                            case 1: max = 100; min = 0; break
                                            case 2: max = 50; min = -50; break
                                            case 3: max = 50; min = 0; break
                                            case 4: max = 200; min = 0; break
                                            }

                                            if (modelData === 0) return max.toFixed(0)
                                            if (modelData === 1) return ((max + min) / 2).toFixed(0)
                                            return min.toFixed(0)
                                        }
                                        return ""
                                    }
                                    color: "#95a5a6"
                                    font.pixelSize: 9
                                }
                            }
                        }
                    }


                }
            }
        }


    }

    // Empty State
    Text {
        anchors.centerIn: parent
        visible: trendEventSignals.length === 0
        text: qsTr("No event trends available")+ mytrans.emptyString
        color: "#95a5a6"
        font.pixelSize: 16
    }
    // Loading Indicator
    Rectangle {
        id: loadingOverlay
        anchors.centerIn: parent
        width: 200
        height: 120
        visible: root.isLoading
        z: 10

        Rectangle {
            anchors.centerIn: parent
            width: parent.width + 100
            height: parent.height + 100
            color: "#2c3e50"
            radius: 20
        }

        Column {
            anchors.centerIn: parent
            spacing: 20
            Rectangle {
                id: spinner
                width: 50; height: 50
                anchors.horizontalCenter: parent.horizontalCenter
                radius: 25
                color: "transparent"; border.width: 3; border.color: "#3498db"
                Rectangle {
                    width: 3; height: 15; color: "#3498db"
                    anchors.top: parent.top; anchors.topMargin: 3
                    anchors.horizontalCenter: parent.horizontalCenter
                }
                RotationAnimation on rotation {
                    from: 0; to: 360; duration: 1000; loops: Animation.Infinite
                    running: root.isLoading
                }
            }
            Text {
                text: qsTr("Loading")+ mytrans.emptyString + "... "
                anchors.horizontalCenter: parent.horizontalCenter
                color: "#ecf0f1"; font.pixelSize: 14; font.bold: true
            }
        }
    }

}
