import QDateTime 1.0
import QtQuick 2.15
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

    property int parameterColumnWidth: 165
    property int yScaleWidth: 45  // عرض محور Y
    property int alarmAreaHeight: 10
    property int timeHeaderHeight: 40
    property int parameterRowHeight: 80
    property int signalChartWidth: 130
    property int signalChartHeight: parameterRowHeight
    property int signalLineWidth: 2
    property color signalGridColor: "#404050"
    property int signalGridLines: 5
    property int timelineAreaHeight: 70
    property int totalIntervalSeconds: zoom[zoomIndex] ? zoom[zoomIndex].seconds : 1800
    property int cellTimeSeconds: zoom[zoomIndex] ? zoom[zoomIndex].cellTime : 300
    property int dataIntervalSeconds: zoom[zoomIndex] ? zoom[zoomIndex].intervals : 5
    property int pointsPerCell: cellTimeSeconds / dataIntervalSeconds
    property real cellWidth: signalChartWidth
    property real pointWidth: cellWidth / pointsPerCell
    property real totalContentWidth: Math.max(modelData.length * pointWidth, numberOfCells * cellWidth)
    property int numberOfCells: modelData.length / pointsPerCell
    property var dataPackets: []
    property int maxPackets: 3
    property int centerPacketIndex: 0
    property var modelData: []
    property var timeData: modelData
    property int selectedIntervalIndex: zoomIndex
    property int currentTimeIndex: 0
    property int selectedTimeIndex: -1
    property string requestType: "center"
    property date currentTime: new Date()
    property date startTime: new Date(2025, 6, 28, 8, 0, 0)
    property date endTime: new Date(2025, 6, 28, 10, 30, 0)
    property bool isUpdatingFromTimeline: false
    property bool isFirstData: false
    property bool isProcessingUpdate: false
    property bool isLoading: false
    property bool isLoadingPrevious: false
    property bool isLoadingNext: false
    property bool canLoadPrevious: true
    property bool canLoadNext: true
    property int loadTriggerDistance: 16
    property bool isSeamlessUpdate: false
    property bool isAtLatestData: false
    property bool autoFollowLatest: false
    property int latestDataThreshold: 3
    property bool showSelectedLine: false
    property color background: Color.theme.foreground
    property color colorActive: "#4a6fa5"
    property color backgroundTitle: "#3a3a4a"
    property color colorTitle: "#ffffff"
    property color colorUnit: "#a0a0a0"
    property color colorBorder: "#404050"
    property color colorValue: "#ffffff"
    property color colorSelectedLine: "#FFD700"
    property color colorThresholdLine: colorBorder//"#FF6B6B"

    property var parametersData: [
        {name: "HR", unit: "bpm", key: "hr", color: QConst.ECG_COLOR, minValue: 50, maxValue: 130},
        {name: "SpO2", unit: "%", key: "spo2", color: QConst.SPO2_COLOR, minValue: 70, maxValue: 100},
        {name: "NIBP", unit: "mmHg", key: "nibp", color: QConst.NIBP_COLOR, minValue: 40, maxValue: 200},
        {name: "RR", unit: "rpm", key: "rr", color: QConst.RESP_COLOR, minValue: 5, maxValue: 40},
        {name: "PR", unit: "bpm", key: "pr", color: "#FF9800", minValue: 30, maxValue: 200},
        {name: "T1/T2", unit: "°C", key: "Temperature", color: QConst.TEMP_COLOR, minValue: 30, maxValue: 45},
        {name: "IBP", unit: "mmHg", key: "ibp", color: QConst.IBP1_COLOR, minValue: 40, maxValue: 200},
        {name: "Et/Fi", unit: "mmHg", key: "Co2", color: QConst.GAS_COLOR, minValue: 0, maxValue: 60},
        {name: "PPV", unit: "%", key: "ppv", color: "#009688", minValue: 0, maxValue: 30}
    ]


    onSelectedIntervalIndexChanged: {
        if (zoom[selectedIntervalIndex]) {
            totalIntervalSeconds = zoom[selectedIntervalIndex].seconds
            cellTimeSeconds = zoom[selectedIntervalIndex].cellTime
            dataIntervalSeconds = zoom[selectedIntervalIndex].intervals
            pointsPerCell = cellTimeSeconds / dataIntervalSeconds
            pointWidth = cellWidth / pointsPerCell
            totalContentWidth = Math.max(modelData.length * pointWidth, numberOfCells * cellWidth)
        }
    }

    onCellTimeSecondsChanged: { requestDataUpdate("center") }

    Timer { id: updateTimer; interval: 50; onTriggered: root.performDeferredUpdate() }
    Timer { id: loadMoreTimer; interval: 100; onTriggered: root.checkScrollPosition() }

    function getValue(ti, pi) {
        if (!showSelectedLine || selectedTimeIndex < 0) return "--"
        if (!modelData || selectedTimeIndex >= modelData.length || pi >= parametersData.length) return "N/A"
        var dp = modelData[selectedTimeIndex]
        return dp ? (dp[parametersData[pi].key] || "--") : "N/A"
    }

    function getMinuteString(ti) {
        if (!modelData || ti >= modelData.length) return "N/A"
        var dp = modelData[ti]
        if (dp.timestamp) {
            var ts = new Date(dp.timestamp)
            return Qt.formatDateTime(ts, cellTimeSeconds >= 3600 ? "hh:mm" : cellTimeSeconds >= 60 ? "hh:mm" : "hh:mm:ss")
        }
        return "N/A"
    }

    function requestDataUpdate(type) {
      //  if (isLoading) return
        isLoading = true
        if (type === "previous") isLoadingPrevious = true
        if (type === "next") isLoadingNext = true
        requestType = type || "center"
        dsDB.dbCom.target = type === "open" ? Enumerations.DBCOMTARGET_GRAPHICALTRENDS_OPEN : type === "close" ? Enumerations.DBCOMTARGET_GRAPHICALTRENDS_CLOSE : Enumerations.DBCOMTARGET_GRAPHICALTRENDS_NOACTION
        if (type === "close") isLoading = false
        dsDB.dbCom.interval = zoom[selectedIntervalIndex].intervals
        dsDB.dbCom.currentTime = currentTime
        dsDB.emit_dbCom()
    }

    function checkScrollPosition() {
        if (isLoading || isLoadingPrevious || isLoadingNext || modelData.length === 0) return
        if (currentTimeIndex < loadTriggerDistance && canLoadPrevious) {
            root.isSeamlessUpdate = true
            requestDataUpdate("previous")
        } else if ((modelData.length - currentTimeIndex) <= loadTriggerDistance && canLoadNext) {
            root.isSeamlessUpdate = true
            requestDataUpdate("next")
        }
    }

    function adjustScrollPositionSeamlessly(rt, ox, ol) {
        var tx = ox
        if (rt === "previous") {
            var ai = modelData.length - ol
            tx = ox + ai * pointWidth
            root.currentTimeIndex += ai
        }
        tx = Math.max(0, Math.min(tx, Math.max(root.totalContentWidth, mainFlickable.width) - mainFlickable.width))
        mainFlickable.contentX = tx
        alarmFlickable.contentX = tx
        timeFlickable.contentX = tx
        root.isSeamlessUpdate = false
    }

    function syncDataAreaToTime(tt) {
        if (!modelData || modelData.length === 0) {
            currentTime = tt
            requestDataUpdate("center")
            return
        }
        var ci = findClosestTimeIndex(tt)
        if (Math.abs(new Date(modelData[ci].timestamp).getTime() - tt.getTime()) > zoom[selectedIntervalIndex].seconds * 1000) {
            currentTime = tt
            requestDataUpdate("center")
            return
        }
        isUpdatingFromTimeline = true
        currentTimeIndex = ci
        currentTime = new Date(modelData[ci].timestamp)
        var tx = ci * pointWidth - mainFlickable.width/2
        tx = Math.max(0, Math.min(tx, mainFlickable.contentWidth - mainFlickable.width))
        mainFlickable.contentX = tx
        alarmFlickable.contentX = tx
        timeFlickable.contentX = tx
        isUpdatingFromTimeline = false
    }

    function findClosestTimeIndex(tt) {
        if (!modelData || modelData.length === 0) return 0
        var ttm = tt.getTime(), ci = 0, ctd = Math.abs(new Date(modelData[0].timestamp).getTime() - ttm)
        for (var i = 1; i < modelData.length; i++) {
            var td = Math.abs(new Date(modelData[i].timestamp).getTime() - ttm)
            if (td < ctd) { ctd = td; ci = i }
        }
        return ci
    }

    function syncTimelineToDataArea() {
        if (isUpdatingFromTimeline || !modelData || currentTimeIndex >= modelData.length) return
        var dp = modelData[currentTimeIndex]
        if (dp && dp.timestamp) currentTime = new Date(dp.timestamp)
    }

    function checkIfAtLatestData() {
        if (!modelData || modelData.length === 0) { isAtLatestData = false; return }
        var de = modelData.length - 1 - currentTimeIndex, wa = isAtLatestData
        isAtLatestData = de <= latestDataThreshold
        if (!wa && isAtLatestData) autoFollowLatest = true
        else if (wa && !isAtLatestData) autoFollowLatest = false
    }

    function handleModelUpdate(dbv) {
        root.isFirstData = true
        root.showSelectedLine = false
        if (isProcessingUpdate) { updateTimer.restart(); return }
        isProcessingUpdate = true
        var ox = mainFlickable.contentX, ol = modelData.length, crt = requestType, wa = isAtLatestData
        if (dbv && dbv.model && Array.isArray(dbv.model)) {
            var np = { data: dbv.model }
            if (requestType === "center") {
                dataPackets = [np]; centerPacketIndex = 0
            } else if (requestType === "previous") {
                dataPackets.unshift(np); centerPacketIndex++
                if (dataPackets.length > maxPackets) { dataPackets.pop(); centerPacketIndex--; canLoadNext = true }
            } else if (requestType === "next") {
                dataPackets.push(np)
                if (dataPackets.length > maxPackets) { dataPackets.shift(); canLoadPrevious = true }
                else centerPacketIndex = dataPackets.length - 1
            }
            var ad = []
            for (var i = 0; i < dataPackets.length; i++) {
                if (dataPackets[i] && dataPackets[i].data) {
                    for (var j = 0; j < dataPackets[i].data.length; j++) ad.push(dataPackets[i].data[j])
                }
            }
            ad.sort(function(a, b) { return new Date(a.timestamp).getTime() - new Date(b.timestamp).getTime() })
            var ud = []
            for (var i = 0; i < ad.length; i++) {
                if (i === 0 || new Date(ad[i].timestamp).getTime() !== new Date(ad[i-1].timestamp).getTime()) ud.push(ad[i])
            }
            var om = modelData.length
            modelData = ud
            timeData = modelData
            totalContentWidth = Math.max(modelData.length * pointWidth, numberOfCells * cellWidth)

            if (wa && autoFollowLatest && modelData.length > om) {
                currentTimeIndex = modelData.length - 1
                if (modelData[currentTimeIndex] && modelData[currentTimeIndex].timestamp)
                    currentTime = new Date(modelData[currentTimeIndex].timestamp)
                var tx = Math.min(Math.max(0, (modelData.length - 1) * pointWidth - mainFlickable.width/2), root.totalContentWidth - mainFlickable.width)
                mainFlickable.contentX = tx
                alarmFlickable.contentX = tx
                timeFlickable.contentX = tx
            } else if (root.isSeamlessUpdate && (requestType === "previous" || requestType === "next")) {
                adjustScrollPositionSeamlessly(crt, ox, ol)
            } else if (requestType === "center" && modelData.length > 0) {
                var ci = findClosestTimeIndex(currentTime)
                currentTimeIndex = ci
                if (modelData[ci] && modelData[ci].timestamp) {
                    currentTime = new Date(modelData[ci].timestamp)
                }
                isUpdatingFromTimeline = true
                var tx = ci * pointWidth - mainFlickable.width/2
                tx = Math.max(0, Math.min(tx, Math.max(root.totalContentWidth, mainFlickable.width) - mainFlickable.width))
                mainFlickable.contentX = tx
                alarmFlickable.contentX = tx
                timeFlickable.contentX = tx
                isUpdatingFromTimeline = false
            }
            if (dbv.startTimeLine) root.startTime = dbv.startTimeLine
            if (dbv.endTimeLine) root.endTime = dbv.endTimeLine
        } else {
            modelData = []
            timeData = []
        }

        isLoadingPrevious = false
        isLoadingNext = false
        updateTimer.restart()
    }

    function performDeferredUpdate() {
        if (timeData.length > 0 && requestType !== "center") {
            for (var i = 0; i < modelData.length; i++) {
                if (modelData[i].hr && modelData[i].hr !== "" && modelData[i].hr !== "9999") {
                    currentTimeIndex = i
                    if (modelData[i].timestamp) currentTime = new Date(modelData[i].timestamp)
                    break
                }
            }
        }
        isProcessingUpdate = false
    }

    Text { anchors.centerIn: parent; text: qsTr("No data available")+ mytrans.emptyString; color: "#ffffff"; font.pixelSize: 16; visible: !root.isFirstData }

    Rectangle {
        anchors.fill: parent
        color: root.background
        visible: root.isFirstData

        Rectangle {
            id: parameterColumn
            anchors.top: parent.top
            anchors.right: parent.right
            anchors.bottom: timelineArea.top
            width: root.parameterColumnWidth
            color: root.backgroundTitle
            border.color: root.colorBorder
            border.width: 1
            z: 2

            Column {
                anchors.fill: parent
                Rectangle { width: parent.width; height: root.alarmAreaHeight; color: root.background }
                Rectangle {
                    width: parent.width; height: root.timeHeaderHeight; color: root.background
                    Text {
                        anchors.centerIn: parent
                        text: SystemDateTime.dateStringToLocalString(Qt.formatDate(root.currentTime, "yyyy-MM-dd"),"yyyy-MM-dd","yyyy-MM-dd")
                        color: root.colorTitle; font.pixelSize: 14; font.bold: true
                    }
                }
                Rectangle {
                    id: fixedHR
                    width: parent.width; height: root.parameterRowHeight
                    border.color: root.colorBorder; border.width: 1; color: "transparent"
                    QParamLable {
                        id: param_name
                        minimumPixelSize: 10//root.lablePixelSize
                        backgroundColor: QConst.ECG_COLOR
                        width: parent.width * 0.25
                        height: parent.height * 0.20
                        largText: qsTr("ECG")+ mytrans.emptyString
                        smallText: ""
                        textScale: 0.7
                    }
                    AlarmText {
                        id: hr
                        anchors.centerIn: parent
                        minFontSize: 50
                        color: QConst.ECG_COLOR
                        leftPadding: 5
                        rightPadding: 8
                        heightPadding: 0.36
                        radius: 12
                        z: 1
                        text: root.getValue(root.selectedTimeIndex, 0);
                    }
                }
                Item {
                    width: parent.width
                    height: parent.height - root.alarmAreaHeight - root.timeHeaderHeight - fixedHR.height
                    clip: true
                    Column {
                        width: parent.width; y: -dataFlickable.contentY
                        Repeater {
                            model: root.parametersData.slice(1)
                            Rectangle {
                                width: root.parameterColumnWidth; height: root.parameterRowHeight
                                border.color: root.colorBorder; border.width: 1; color: "transparent"
                                property int paramIdx: index + 1
                                QParamLable {
                                    minimumPixelSize: 10//root.lablePixelSize
                                    backgroundColor: root.parametersData[parent.paramIdx].color
                                    width: parent.width * 0.25
                                    height: parent.height * 0.20
                                    largText: modelData.name;
                                    smallText: ""
                                    textScale: 0.7
                                }
                                AlarmText {
                                    anchors.centerIn: parent
                                    minFontSize: modelData.name === "IBP"?25:50
                                    color: root.parametersData[parent.paramIdx].color
                                    leftPadding: 5
                                    rightPadding: 8
                                    heightPadding: 0.36
                                    radius: 12
                                    z: 1
                                    text: root.getValue(root.selectedTimeIndex, index + 1);
                                }
                                //                                Column {
                                //                                    anchors.centerIn: parent; spacing: 2
                                //                                    Text { text: modelData.name; color: root.colorTitle; font.pixelSize: 14; font.bold: true; anchors.horizontalCenter: parent.horizontalCenter }
                                //                                    Text { text: modelData.unit; color: root.colorUnit; font.pixelSize: 9; anchors.horizontalCenter: parent.horizontalCenter }
                                //                                    Text { text: root.getValue(root.selectedTimeIndex, index + 1); color: root.colorValue; font.pixelSize: 12; font.bold: true; anchors.horizontalCenter: parent.horizontalCenter }
                                //                                }
                            }
                        }
                    }
                }
            }
        }

        // محور Y برای همه پارامترها
        Rectangle {
            id: yScaleColumn
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.bottom: timelineArea.top
            width: root.yScaleWidth
            color: root.backgroundTitle
            border.color: root.colorBorder
            border.width: 1
            z: 2

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    scalePopup.open(0, root.parametersData[0].name,
                                    root.parametersData[0].minValue,
                                    root.parametersData[0].maxValue,
                                    mouse.x + yScaleColumn.x,
                                    mouse.y + yScaleColumn.y + root.alarmAreaHeight + root.timeHeaderHeight)
                }
            }
            Column {
                anchors.fill: parent
                Rectangle { width: parent.width; height: root.alarmAreaHeight; color: root.background }
                Rectangle { width: parent.width; height: root.timeHeaderHeight; color: root.background }

                // محور Y برای HR (ثابت)
                Rectangle {
                    width: parent.width
                    height: root.parameterRowHeight
                    color: "transparent"
                    border.color: root.colorBorder
                    border.width: 1

                    Column {
                        anchors.fill: parent
                        anchors.margins: 2
                        spacing: 0
                        Repeater {
                            model: 3
                            Text {
                                width: parent.width
                                height: parent.height / 3
                                text: {
                                    var param = root.parametersData[0]
                                    if (index === 0) return param.maxValue
                                    if (index === 1) return Math.round((param.maxValue + param.minValue) / 2)
                                    return param.minValue
                                }
                                color: root.parametersData[0].color
                                font.pixelSize: 9
                                horizontalAlignment: Text.AlignRight
                                verticalAlignment: Text.AlignVCenter
                                rightPadding: 4
                            }
                        }
                    }
                }

                // محور Y برای بقیه پارامترها (اسکرول شونده)
                Item {
                    width: parent.width
                    height: parent.height - root.alarmAreaHeight - root.timeHeaderHeight - root.parameterRowHeight
                    clip: true

                    Column {
                        width: parent.width
                        y: -dataFlickable.contentY

                        Repeater {
                            model: root.parametersData.length - 1
                            Rectangle {
                                width: root.yScaleWidth
                                height: root.parameterRowHeight
                                color: "transparent"
                                border.color: root.colorBorder
                                border.width: 1
                                property int paramIdx: index + 1

                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: {

                                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                        scalePopup.open(parent.paramIdx,
                                                        root.parametersData[parent.paramIdx].name,
                                                        root.parametersData[parent.paramIdx].minValue,
                                                        root.parametersData[parent.paramIdx].maxValue,
                                                        mouse.x + yScaleColumn.x,
                                                        mouse.y + yScaleColumn.y + root.alarmAreaHeight + root.timeHeaderHeight + root.parameterRowHeight - dataFlickable.contentY)
                                    }
                                }

                                Column {
                                    anchors.fill: parent
                                    anchors.margins: 2
                                    spacing: 0
                                    Repeater {
                                        model: 3
                                        Text {
                                            width: parent.width
                                            height: parent.height / 3
                                            text: {
                                                var param = root.parametersData[parent.parent.paramIdx]
                                                if (index === 0) return param.maxValue
                                                if (index === 1) return Math.round((param.maxValue + param.minValue) / 2)
                                                return param.minValue
                                            }
                                            color: root.parametersData[parent.parent.paramIdx].color
                                            font.pixelSize: 9
                                            horizontalAlignment: Text.AlignRight
                                            verticalAlignment: Text.AlignVCenter
                                            rightPadding: 4
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        Rectangle {
            anchors.top: parent.top
            anchors.left: yScaleColumn.right
            anchors.right: parameterColumn.left
            anchors.bottom: timelineArea.top
            color: "transparent"
            clip: true

            Column {
                anchors.fill: parent
                Rectangle {
                    width: parent.width; height: root.alarmAreaHeight; color: root.background
                    Flickable { id: alarmFlickable; anchors.fill: parent; contentWidth: Math.max(root.totalContentWidth, parent.width); interactive: false; clip: true }
                }
                Rectangle {
                    width: parent.width; height: root.timeHeaderHeight; color: root.backgroundTitle; clip: true
                    Flickable {
                        id: timeFlickable
                        anchors.fill: parent
                        contentWidth: Math.max(root.totalContentWidth, parent.width)
                        interactive: false
                        clip: true
                        Row {
                            Repeater {
                                model: root.numberOfCells
                                Rectangle {
                                    width: root.cellWidth; height: root.timeHeaderHeight
                                    color: "transparent"
                                    Text {
                                        x: -width / 2
                                        anchors.verticalCenter: parent.verticalCenter
                                        text: {
                                            var dataIndex = index * root.pointsPerCell
                                            return dataIndex < root.modelData.length ? root.getMinuteString(dataIndex) : ""
                                        }
                                        color: root.colorTitle; font.pixelSize: 11; font.bold: true
                                    }
                                }
                            }
                        }
                    }
                }
                Rectangle {
                    width: parent.width
                    height: parent.height - root.alarmAreaHeight - root.timeHeaderHeight
                    color: "transparent"; clip: true
                    Flickable {
                        id: mainFlickable
                        anchors.fill: parent
                        contentWidth: Math.max(root.totalContentWidth, width)
                        contentHeight: height
                        clip: true
                        visible: root.modelData.length > 0
                        maximumFlickVelocity: 50
                        flickDeceleration: 10000
                        boundsBehavior: Flickable.StopAtBounds
                        property real lastContentX: 0

                        onContentXChanged: {
                            if (timelineArea.isReleasingDrag) return
                            if (!timelineArea.isDragging) { alarmFlickable.contentX = contentX; timeFlickable.contentX = contentX }
                            if (!root.isUpdatingFromTimeline && !timelineArea.isDragging && !timelineArea.isReleasingDrag && Math.abs(contentX - lastContentX) > 10) {
                                lastContentX = contentX
                                var ci = Math.max(0, Math.min(Math.round((contentX + width/2) / root.pointWidth), root.modelData.length - 1))
                                if (ci !== root.currentTimeIndex) {
                                    root.currentTimeIndex = ci
                                    root.syncTimelineToDataArea()
                                    root.checkIfAtLatestData()
                                    loadMoreTimer.restart()
                                }
                            }
                        }

                        onFlickEnded: {
                            lastContentX = contentX
                            var ci = Math.max(0, Math.min(Math.round((contentX + width/2) / root.pointWidth), root.modelData.length - 1))
                            if (ci !== root.currentTimeIndex) {
                                root.currentTimeIndex = ci
                                root.syncTimelineToDataArea()
                                root.checkIfAtLatestData()
                                loadMoreTimer.restart()
                            }
                        }

                        Column {
                            Item {
                                width: root.totalContentWidth; height: root.signalChartHeight
                                Rectangle { anchors.fill: parent; color: root.background; border.color: root.colorBorder; border.width: 1 }
                                Canvas {
                                    id: hrCanvas; anchors.fill: parent; anchors.margins: 2
                                    onPaint: {
                                        var ctx = getContext("2d")
                                        ctx.clearRect(0, 0, width, height)

                                        // رسم خطوط شبکه عمودی بدون dash
                                        ctx.setLineDash([])
                                        for (var m = 0; m <= root.numberOfCells; m++) {
                                            ctx.strokeStyle = root.colorBorder
                                            ctx.lineWidth = 1
                                            ctx.beginPath()
                                            var mx = m * root.cellWidth
                                            ctx.moveTo(mx, 0)
                                            ctx.lineTo(mx, height)
                                            ctx.stroke()
                                        }

                                        // رسم خطوط حد (بالا، وسط، پایین) با dash
                                        var p = root.parametersData[0]
                                        ctx.setLineDash([5, 3])
                                        ctx.strokeStyle = root.colorThresholdLine
                                        ctx.lineWidth = 0.5

                                        // خط بالا
                                        ctx.beginPath()
                                        ctx.moveTo(0, height * 0.1)
                                        ctx.lineTo(width, height * 0.1)
                                        ctx.stroke()

                                        // خط وسط
                                        ctx.beginPath()
                                        ctx.moveTo(0, height * 0.5)
                                        ctx.lineTo(width, height * 0.5)
                                        ctx.stroke()

                                        // خط پایین
                                        ctx.beginPath()
                                        ctx.moveTo(0, height * 0.9)
                                        ctx.lineTo(width, height * 0.9)
                                        ctx.stroke()

                                        // غیرفعال کردن dash برای داده‌ها
                                        ctx.setLineDash([])

                                        // رسم داده‌ها به صورت سیگنال (نقطه به نقطه)
                                        if (root.modelData.length > 0) {
                                            ctx.strokeStyle = p.color
                                            ctx.lineWidth = root.signalLineWidth
                                            ctx.lineCap = "round"
                                            ctx.lineJoin = "round"

                                            for (var j = 0; j < root.modelData.length - 1; j++) {
                                                var v1 = parseFloat(root.modelData[j][p.key] || 0)
                                                var v2 = parseFloat(root.modelData[j + 1][p.key] || 0)

                                                if (!isNaN(v1) && v1 > 0 && !isNaN(v2) && v2 > 0) {
                                                    var x1 = j * root.pointWidth + root.pointWidth/2
                                                    var x2 = (j + 1) * root.pointWidth + root.pointWidth/2

                                                    var n1 = Math.max(0, Math.min(1, (v1 - p.minValue) / (p.maxValue - p.minValue)))
                                                    var n2 = Math.max(0, Math.min(1, (v2 - p.minValue) / (p.maxValue - p.minValue)))

                                                    var y1 = height/2 - (n1 - 0.5) * height * 0.6
                                                    var y2 = height/2 - (n2 - 0.5) * height * 0.6

                                                    ctx.beginPath()
                                                    ctx.moveTo(x1, y1)
                                                    ctx.lineTo(x2, y2)
                                                    ctx.stroke()
                                                }
                                            }
                                        }

                                        // خط انتخابی به صورت خط مستقیم و صاف (اطمینان از غیرفعال بودن dash)
                                        if (root.showSelectedLine && root.selectedTimeIndex >= 0 && root.selectedTimeIndex < root.modelData.length) {
                                            ctx.setLineDash([])
                                            ctx.strokeStyle = root.colorSelectedLine
                                            ctx.lineWidth = 2
                                            ctx.beginPath()
                                            var sx = root.selectedTimeIndex * root.pointWidth + root.pointWidth/2
                                            ctx.moveTo(sx, 0)
                                            ctx.lineTo(sx, height)
                                            ctx.stroke()
                                        }
                                    }
                                    Connections {
                                        target: root
                                        function onModelDataChanged() { hrCanvas.requestPaint() }
                                        function onSelectedTimeIndexChanged() { hrCanvas.requestPaint() }
                                        function onShowSelectedLineChanged() { hrCanvas.requestPaint() }
                                    }
                                }
                                Row {
                                    Repeater {
                                        model: root.modelData.length
                                        Rectangle {
                                            width: root.pointWidth; height: root.signalChartHeight; color: "transparent"
                                            MouseArea {
                                                anchors.fill: parent
                                                onClicked: {

                                                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                                    root.isUpdatingFromTimeline = true
                                                    root.currentTimeIndex = index
                                                    root.selectedTimeIndex = index
                                                    root.showSelectedLine = true
                                                    root.syncTimelineToDataArea()
                                                    root.isUpdatingFromTimeline = false
                                                }
                                            }
                                        }
                                    }
                                }
                            }

                            Flickable {
                                id: dataFlickable
                                width: parent.width
                                height: mainFlickable.height - root.signalChartHeight
                                contentHeight: Math.max((root.parametersData.length - 1) * root.signalChartHeight, height)
                                clip: true
                                boundsBehavior: Flickable.StopAtBounds

                                Column {
                                    Repeater {
                                        model: root.parametersData.length - 1
                                        Item {
                                            width: root.totalContentWidth; height: root.signalChartHeight; property int pIdx: index + 1
                                            Rectangle { anchors.fill: parent; color: root.background; border.color: root.colorBorder; border.width: 1 }
                                            Canvas {
                                                id: canvas; anchors.fill: parent; anchors.margins: 2; property int paramIndex: parent.pIdx
                                                onPaint: {
                                                    var ctx = getContext("2d")
                                                    ctx.clearRect(0, 0, width, height)

                                                    // رسم خطوط شبکه عمودی بدون dash
                                                    ctx.setLineDash([])
                                                    for (var m = 0; m <= root.numberOfCells; m++) {
                                                        ctx.strokeStyle = root.colorBorder
                                                        ctx.lineWidth = 1
                                                        ctx.beginPath()
                                                        var mx = m * root.cellWidth
                                                        ctx.moveTo(mx, 0)
                                                        ctx.lineTo(mx, height)
                                                        ctx.stroke()
                                                    }

                                                    // رسم خطوط حد و داده‌ها
                                                    if (paramIndex < root.parametersData.length) {
                                                        var p = root.parametersData[paramIndex]

                                                        // رسم خطوط حد (بالا، وسط، پایین) با dash
                                                        ctx.setLineDash([5, 3])
                                                        ctx.strokeStyle = root.colorThresholdLine
                                                        ctx.lineWidth = 0.5

                                                        // خط بالا
                                                        ctx.beginPath()
                                                        ctx.moveTo(0, height * 0.1)
                                                        ctx.lineTo(width, height * 0.1)
                                                        ctx.stroke()

                                                        // خط وسط
                                                        ctx.beginPath()
                                                        ctx.moveTo(0, height * 0.5)
                                                        ctx.lineTo(width, height * 0.5)
                                                        ctx.stroke()

                                                        // خط پایین
                                                        ctx.beginPath()
                                                        ctx.moveTo(0, height * 0.9)
                                                        ctx.lineTo(width, height * 0.9)
                                                        ctx.stroke()

                                                        // غیرفعال کردن dash برای داده‌ها
                                                        ctx.setLineDash([])

                                                        // رسم داده‌ها به صورت سیگنال (نقطه به نقطه)
                                                        if (root.modelData.length > 0) {
                                                            ctx.strokeStyle = p.color
                                                            ctx.lineWidth = root.signalLineWidth
                                                            ctx.lineCap = "round"
                                                            ctx.lineJoin = "round"

                                                            for (var j = 0; j < root.modelData.length - 1; j++) {
                                                                var v1 = parseFloat(root.modelData[j][p.key] || 0)
                                                                var v2 = parseFloat(root.modelData[j + 1][p.key] || 0)

                                                                if (!isNaN(v1) && v1 > 0 && !isNaN(v2) && v2 > 0) {
                                                                    var x1 = j * root.pointWidth + root.pointWidth/2
                                                                    var x2 = (j + 1) * root.pointWidth + root.pointWidth/2

                                                                    var n1 = Math.max(0, Math.min(1, (v1 - p.minValue) / (p.maxValue - p.minValue)))
                                                                    var n2 = Math.max(0, Math.min(1, (v2 - p.minValue) / (p.maxValue - p.minValue)))

                                                                    var y1 = height/2 - (n1 - 0.5) * height * 0.6
                                                                    var y2 = height/2 - (n2 - 0.5) * height * 0.6

                                                                    ctx.beginPath()
                                                                    ctx.moveTo(x1, y1)
                                                                    ctx.lineTo(x2, y2)
                                                                    ctx.stroke()
                                                                }
                                                            }
                                                        }
                                                    }

                                                    // خط انتخابی به صورت خط مستقیم و صاف (اطمینان از غیرفعال بودن dash)
                                                    if (root.showSelectedLine && root.selectedTimeIndex >= 0 && root.selectedTimeIndex < root.modelData.length) {
                                                        ctx.setLineDash([])
                                                        ctx.strokeStyle = root.colorSelectedLine
                                                        ctx.lineWidth = 2
                                                        ctx.beginPath()
                                                        var sx = root.selectedTimeIndex * root.pointWidth + root.pointWidth/2
                                                        ctx.moveTo(sx, 0)
                                                        ctx.lineTo(sx, height)
                                                        ctx.stroke()
                                                    }
                                                }
                                                Connections {
                                                    target: root
                                                    function onModelDataChanged() { canvas.requestPaint() }
                                                    function onSelectedTimeIndexChanged() { canvas.requestPaint() }
                                                    function onShowSelectedLineChanged() { canvas.requestPaint() }
                                                }
                                            }
                                            Row {
                                                Repeater {
                                                    model: root.modelData.length
                                                    Rectangle {
                                                        width: root.pointWidth; height: root.signalChartHeight; color: "transparent"
                                                        MouseArea {
                                                            anchors.fill: parent
                                                            onClicked: {

                                                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                                                root.isUpdatingFromTimeline = true
                                                                root.currentTimeIndex = index
                                                                root.selectedTimeIndex = index
                                                                root.showSelectedLine = true
                                                                root.syncTimelineToDataArea()
                                                                root.isUpdatingFromTimeline = false
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        Rectangle {
            id: timelineArea
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: root.timelineAreaHeight
            color: root.background
            z: 3
            property date startTime: root.startTime
            property date endTime: root.endTime
            property int totalTimeRange: endTime.getTime() - startTime.getTime()
            property real timelineWidth: parent.width - 140
            property date selectedTime: root.currentTime
            property bool isDragging: false
            property bool isReleasingDrag: false

            function timeToPosition(time) {
                if (totalTimeRange <= 0) return 0
                return Math.max(0, Math.min((time.getTime() - startTime.getTime()) / totalTimeRange * timelineWidth, timelineWidth))
            }

            function positionToTime(position) {
                if (timelineWidth <= 0) return startTime
                return new Date(startTime.getTime() + (Math.max(0, Math.min(position / timelineWidth, 1)) * totalTimeRange))
            }

            Timer {
                id: releaseTimer
                interval: 100
                onTriggered: { timelineArea.isReleasingDrag = false }
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                property bool timelineDragging: false

                onPressed: {
                    var tsx = 100
                    if (mouse.x >= tsx && mouse.x <= tsx + timelineArea.timelineWidth) {
                        timelineDragging = true
                        timelineArea.isDragging = true
                        timelineArea.selectedTime = timelineArea.positionToTime(mouse.x - tsx)
                    }
                }

                onReleased: {
                    if (timelineDragging) {
                        timelineDragging = false
                        timelineArea.isDragging = false
                        timelineArea.isReleasingDrag = false
                        root.syncDataAreaToTime(timelineArea.selectedTime)
                    }
                }

                onPositionChanged: {
                    if (timelineDragging && pressed) {
                        var tsx = 100
                        timelineArea.selectedTime = timelineArea.positionToTime(Math.max(0, Math.min(mouse.x - tsx, timelineArea.timelineWidth)))
                    }
                }
            }

            Rectangle {
                id: timelineTrack
                anchors.left: parent.left
                anchors.leftMargin: 70
                anchors.verticalCenter: parent.verticalCenter
                width: timelineArea.timelineWidth
                height: 8
                color: root.colorBorder
                radius: 4
                property int totalHours: Math.ceil(timelineArea.totalTimeRange / 3600000)
                property int selectedIntervalSeconds: zoom[root.selectedIntervalIndex].seconds
                property int gridDivisions: {
                    if (selectedIntervalSeconds <= 30) return Math.min(totalHours * 12, 288)
                    if (selectedIntervalSeconds <= 300) return Math.min(totalHours * 4, 96)
                    if (selectedIntervalSeconds <= 1800) return Math.min(totalHours * 2, 48)
                    if (selectedIntervalSeconds <= 7200) return Math.min(totalHours, 24)
                    return Math.min(Math.ceil(totalHours / 2), 12)
                }

                Row {
                    anchors.fill: parent
                    Repeater {
                        model: timelineTrack.gridDivisions
                        Rectangle {
                            width: timelineArea.timelineWidth / timelineTrack.gridDivisions
                            height: timelineTrack.height
                            color: index % 2 === 0 ? root.colorBorder : "#505060"
                            radius: timelineTrack.radius
                            z: 2
                        }
                    }
                }

                Repeater {
                    model: root.modelData
                    Rectangle {
                        visible: modelData && modelData.timestamp
                        x: timelineArea.timeToPosition(new Date(modelData.timestamp || 0)) - 3
                        y: -4
                        width: 6
                        height: 16
                        radius: 3
                        z: -1
                        color: root.currentTimeIndex === index ? root.colorBorder : root.colorActive
                    }
                }

                Rectangle {
                    id: timeSlider
                    x: timelineArea.timeToPosition(timelineArea.isDragging ? timelineArea.selectedTime : root.currentTime) - 16
                    y: -12
                    z: 3
                    width: 32
                    height: 32
                    radius: 16
                    color: "#e0e0e0"
                    border.color: root.colorActive
                    border.width: 3

                    Rectangle {
                        anchors.centerIn: parent
                        width: 16
                        height: 16
                        radius: 8
                        color: root.colorActive
                    }

                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.top
                        anchors.bottomMargin: 2
                        width: Math.max(timeDisplayText.width + 12, 100)
                        height: 22
                        color: root.background
                        border.color: root.colorActive
                        border.width: 2
                        radius: 11
                        z: 3

                        Text {
                            id: timeDisplayText
                            anchors.centerIn: parent
                            text: SystemDateTime.dateStringToLocalString(Qt.formatDateTime(timelineArea.isDragging ? timelineArea.selectedTime : root.currentTime, "yyyy-MM-dd hh:mm:ss"),"yyyy-MM-dd hh:mm:ss","MM-dd hh:mm:ss")
                            color: root.colorTitle
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Connections {
                        target: root
                        function onCurrentTimeIndexChanged() {
                            if (!timelineArea.isDragging && root.modelData.length > 0 && root.currentTimeIndex < root.modelData.length) {
                                var dp = root.modelData[root.currentTimeIndex]
                                if (dp && dp.timestamp) root.currentTime = new Date(dp.timestamp)
                            }
                        }
                    }
                }
            }

            Item {
                anchors.top: timelineTrack.bottom
                anchors.topMargin: 2
                anchors.left: parent.left
                anchors.leftMargin: 70
                width: timelineArea.timelineWidth
                height: 25

                Repeater {
                    model: 5
                    Item {
                        x: (index * timelineArea.timelineWidth) / 4
                        width: 1
                        height: parent.height

                        Rectangle {
                            x: -0.5
                            y: 0
                            width: 1
                            height: 8
                            color: "#ffffff"
                        }

                        Rectangle {
                            anchors.top: parent.top
                            anchors.topMargin: 11
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: Math.max(labelText.width + 8, 65)
                            height: 20
                            color: "#3a3a4a"
                            border.color: "#606060"
                            border.width: 1
                            radius: 2

                            Text {
                                id: labelText
                                anchors.centerIn: parent
                                text: SystemDateTime.dateStringToLocalString(Qt.formatDateTime(new Date(timelineArea.startTime.getTime() + (index / 4.0 * timelineArea.totalTimeRange)), "yyyy-MM-dd hh:mm:ss"),"yyyy-MM-dd hh:mm:ss","MM-dd hh:mm:ss")
                                color: "#ffffff"
                                font.pixelSize: 12
                                font.bold: true
                            }
                        }
                    }
                }
            }
        }
    }

    // پاپ‌آپ تنظیم مقیاس
    Rectangle {
        id: scalePopup
        visible: false
        width: 280
        height: 200
        color: "#2a2a3a"
        border.color: "#4a6fa5"
        border.width: 2
        radius: 8
        z: 1000

        property int parameterIndex: 0
        property string parameterName: ""
        property real currentMin: 0
        property real currentMax: 100

        function open(paramIdx, paramName, minVal, maxVal, mouseX, mouseY) {
            parameterIndex = paramIdx
            parameterName = paramName
            currentMin = minVal
            currentMax = maxVal
            minInput.text = minVal.toString()
            maxInput.text = maxVal.toString()

            x = Math.min(mouseX + 10, root.width - width - 10)
            y = Math.min(mouseY - height/2, root.height - height - 10)
            y = Math.max(10, y)

            visible = true
            minInput.forceActiveFocus()
        }

        function close() {
            visible = false
        }

        Column {
            anchors.fill: parent
            anchors.margins: 15
            spacing: 12

            Text {
                width: parent.width
                text: qsTr("Scale Settings")+ mytrans.emptyString + ": " + scalePopup.parameterName
                color: "#ffffff"
                font.pixelSize: 14
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
            }

            Column {
                width: parent.width
                spacing: 4

                Text {
                    text: qsTr("Max Value")+ mytrans.emptyString + ":"
                    color: "#a0a0a0"
                    font.pixelSize: 11
                }

                Rectangle {
                    width: parent.width
                    height: 35
                    color: "#1a1a2a"
                    border.color: maxInput.activeFocus ? "#4a6fa5" : "#404050"
                    border.width: 1
                    radius: 4

                    TextInput {
                        id: maxInput
                        anchors.fill: parent
                        anchors.margins: 8
                        color: "#ffffff"
                        font.pixelSize: 13
                        verticalAlignment: TextInput.AlignVCenter
                        selectByMouse: true

                        Keys.onReturnPressed: minInput.forceActiveFocus()
                    }
                }
            }

            Column {
                width: parent.width
                spacing: 4

                Text {
                    text: qsTr("Min Value")+ mytrans.emptyString + ":"
                    color: "#a0a0a0"
                    font.pixelSize: 11
                }

                Rectangle {
                    width: parent.width
                    height: 35
                    color: "#1a1a2a"
                    border.color: minInput.activeFocus ? "#4a6fa5" : "#404050"
                    border.width: 1
                    radius: 4

                    TextInput {
                        id: minInput
                        anchors.fill: parent
                        anchors.margins: 8
                        color: "#ffffff"
                        font.pixelSize: 13
                        verticalAlignment: TextInput.AlignVCenter
                        selectByMouse: true

                        Keys.onReturnPressed: scalePopup.applyChanges()
                    }
                }
            }

            Row {
                width: parent.width
                spacing: 10

                Rectangle {
                    width: (parent.width - 10) / 2
                    height: 32
                    color: applyMouseArea.pressed ? "#5a7fb5" : "#4a6fa5"
                    radius: 4

                    Text {
                        anchors.centerIn: parent
                        text: qsTr("Apply")+ mytrans.emptyString
                        color: "#ffffff"
                        font.pixelSize: 12
                        font.bold: true
                    }

                    MouseArea {
                        id: applyMouseArea
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            scalePopup.applyChanges()
                        }
                    }
                }

                Rectangle {
                    width: (parent.width - 10) / 2
                    height: 32
                    color: cancelMouseArea.pressed ? "#5a3a3a" : "#4a3a3a"
                    radius: 4

                    Text {
                        anchors.centerIn: parent
                        text: qsTr("Cancel")+ mytrans.emptyString
                        color: "#ffffff"
                        font.pixelSize: 12
                        font.bold: true
                    }

                    MouseArea {
                        id: cancelMouseArea
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            scalePopup.close()
                        }
                    }
                }
            }
        }

        function applyChanges() {
            forceActiveFocus()
            //  console.log("=== Apply Changes Called ===")
            //  console.log("Max Input text:", maxInput.text)
            //  console.log("Min Input text:", minInput.text)

              // بررسی خالی بودن
              if (!maxInput.text || !minInput.text) {
                //  console.log("Empty input detected")
                  return
              }

              // تبدیل به عدد
              var maxVal = Number(maxInput.text)
              var minVal = Number(minInput.text)

            //  console.log("Converted - Max:", maxVal, "Min:", minVal)
            //  console.log("IsNaN Max:", isNaN(maxVal), "IsNaN Min:", isNaN(minVal))

              // بررسی معتبر بودن
              if (isNaN(maxVal) || isNaN(minVal)) {
               //   console.log("Invalid number detected")
                  return
              }

              // جابجایی در صورت نیاز
              if (maxVal <= minVal) {
               //   console.log("Swapping min/max")
                  var temp = maxVal
                  maxVal = minVal
                  minVal = temp
              }

            //  console.log("Final values - Index:", parameterIndex, "Min:", minVal, "Max:", maxVal)

              // ایجاد آرایه جدید
              var newData = []
              for (var i = 0; i < root.parametersData.length; i++) {
                  var param = root.parametersData[i]
                  if (i === parameterIndex) {
                   //   console.log("Updating parameter:", param.name)
                      newData.push({
                          name: param.name,
                          unit: param.unit,
                          key: param.key,
                          color: param.color,
                          minValue: minVal,
                          maxValue: maxVal
                      })
                  } else {
                      newData.push({
                          name: param.name,
                          unit: param.unit,
                          key: param.key,
                          color: param.color,
                          minValue: param.minValue,
                          maxValue: param.maxValue
                      })
                  }
              }

            //  console.log("Setting new parametersData array")
              root.parametersData = newData

            //  console.log("Requesting canvas repaint")
              // اجبار به ترسیم مجدد
              hrCanvas.requestPaint()

              // برای Canvas های دیگر
              if (dataFlickable.children.length > 0) {
                  var column = dataFlickable.children[0]
                  if (column.children.length > 0) {
                      var repeater = column.children[0]
                      for (var j = 0; j < repeater.count; j++) {
                          var item = repeater.itemAt(j)
                          if (item && item.children.length > 1) {
                              var canvas = item.children[1]
                              if (canvas && typeof canvas.requestPaint === "function") {
                                  canvas.requestPaint()
                              }
                          }
                      }
                  }
              }

           //   console.log("=== Apply Changes Completed ===")
              close()
          }
    }


    Connections {
        target: dsDB
        function onGraphicalTrendsChanged(value) {
            if(graphicalTrendsStatus){

                Qt.callLater(function() {
                    root.handleModelUpdate(value)
                     isLoading = false
                })
            }


        }
    }

    Component.onCompleted: {
       // requestDataUpdate("open")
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
