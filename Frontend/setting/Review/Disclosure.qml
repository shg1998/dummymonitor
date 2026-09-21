import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15

Item {
    id: root
    anchors.fill: parent
    width: 800
    height: 450

    // Properties
    property int rowHeight: 80
    property int leadColumnWidth: 60
    property color signalColor: "#00FF00"
    property color gridColor: "#404050"
    property color backgroundColor: "#1a1a2a"
    property color borderColor: "#404050"
    property color activeColor: "#4a6fa5"

    // ECG Lead selection
    property int selectedLead: 1
    property var leadNames: ["I", "II", "III", "aVR", "aVL", "aVF", "V1", "V2", "V3", "V4", "V5", "V6"]

    // Data management - OPTIMIZED
    property var modelData: []
    property int maxCacheSize: 120 // حداکثر 120 دقیقه در مموری
    property int loadChunkSize: 60 // بارگذاری 60 دقیقه یکجا

    // Time management
    property date currentTime: new Date()
    property date startTime: new Date(2025, 6, 28, 8, 0, 0)
    property date endTime: new Date(2025, 6, 28, 10, 30, 0)
    property bool isUpdatingFromTimeline: false
    property date selectedTime: currentTime
    property bool isDragging: false
    property int selectedSignalIndex: -1
    property int selectedSecondIndex: -1 // کدام ثانیه از 60 ثانیه انتخاب شده

    // Loading state
    property bool isLoadingData: false
    property date lastRequestTime: new Date(0)
    property int requestThrottleMs: 500

    // Timeline calculations
    readonly property int totalTimeRange: endTime.getTime() - startTime.getTime()
    readonly property int timelineWidth: root.width - 140
    readonly property int timelineHeight: 70

    // ==================== DATA MANAGEMENT ====================

    function requestDataUpdate(time) {
        if (isLoadingData) {
          //  console.log("Already loading data")
            return
        }

        var now = new Date()
        if (now.getTime() - lastRequestTime.getTime() < requestThrottleMs) {
            return
        }

        if (!time) time = currentTime

        isLoadingData = true
        lastRequestTime = now

        // محاسبه بازه زمانی
        var startChunk = new Date(time.getTime() - 15 * 60000) // 15 دقیقه قبل
        var endChunk = new Date(time.getTime() + loadChunkSize * 60000)

      //  console.log("Requesting data from", startChunk, "to", endChunk, "Lead:", selectedLead)

        dsDB.dbCom.selectedEcgLead = selectedLead
        dsDB.dbCom.target = Enumerations.DBCOMTARGET_Disclosure_OPEN
        dsDB.dbCom.currentTime = time
        dsDB.emit_dbCom()
    }

    function mergeNewData(newData, startPacket, endPacket) {
        if (!newData || newData.length === 0) {
          //  console.log("No new data received")
            return
        }

       // console.log("Merging", newData.length, "records")

        // تبدیل timestamp از milliseconds به Date object
        for (var i = 0; i < newData.length; i++) {
            if (typeof newData[i].timestamp === 'number') {
                newData[i].timestamp = new Date(newData[i].timestamp)
            }
            // Debug اولین رکورد
            if (i === 0) {
              //  console.log("First record timestamp:", newData[i].timestamp)
              //  console.log("Samples count:", newData[i].ecgSamples ? newData[i].ecgSamples.length : 0)
            }
        }

        // ادغام هوشمند با حذف دوباره‌کاری
        var merged = {}

        for (var i = 0; i < modelData.length; i++) {
            var key = modelData[i].timestamp.getTime()
            merged[key] = modelData[i]
        }

        for (var i = 0; i < newData.length; i++) {
            var key = newData[i].timestamp.getTime()
            merged[key] = newData[i]
        }

        var result = []
        for (var key in merged) {
            result.push(merged[key])
        }

        result.sort(function(a, b) {
            return a.timestamp.getTime() - b.timestamp.getTime()
        })

        modelData = result

        // پاکسازی کش قدیمی
        cleanOldCache()

      //  console.log("Total data in model:", modelData.length)

        // به‌روزرسانی موقعیت
        Qt.callLater(updateScrollPosition)
    }

    function cleanOldCache() {
        if (modelData.length <= maxCacheSize) return

        var targetTime = currentTime.getTime()
        var halfCache = maxCacheSize / 2

        modelData = modelData.filter(function(item) {
            var diff = Math.abs(item.timestamp.getTime() - targetTime)
            return diff < (halfCache * 60000)
        })

       // console.log("Cache cleaned. New size:", modelData.length)
    }

    function findIndexForTime(time) {
        var targetTime = typeof time === 'number' ? time : time.getTime()

        for (var i = 0; i < modelData.length; i++) {
            var itemTime = typeof modelData[i].timestamp === 'number'
                    ? modelData[i].timestamp
                    : modelData[i].timestamp.getTime()

            if (itemTime >= targetTime) {
                return i
            }
        }
        return Math.max(0, modelData.length - 1)
    }

    function updateScrollPosition() {
        var targetIndex = findIndexForTime(currentTime)
        if (targetIndex >= 0) {
            signalList.positionViewAtIndex(targetIndex, ListView.Center)
        }
    }

    function checkAndLoadMore() {
        if (isLoadingData) return
        if (modelData.length === 0) return

        var firstVisible = signalList.indexAt(signalList.contentX, signalList.contentY + 10)
        var lastVisible = signalList.indexAt(signalList.contentX, signalList.contentY + signalList.height - 10)

        // اگر به انتها نزدیک شدیم
        if (lastVisible >= modelData.length - 5 && lastVisible >= 0) {
            var lastItem = modelData[modelData.length - 1]
            var lastTime = typeof lastItem.timestamp === 'number'
                    ? new Date(lastItem.timestamp)
                    : lastItem.timestamp
            requestDataUpdate(new Date(lastTime.getTime() + 30 * 60000))
        }
        // اگر به ابتدا نزدیک شدیم
        else if (firstVisible <= 5 && firstVisible >= 0) {
            var firstItem = modelData[0]
            var firstTime = typeof firstItem.timestamp === 'number'
                    ? new Date(firstItem.timestamp)
                    : firstItem.timestamp
            requestDataUpdate(new Date(firstTime.getTime() - 30 * 60000))
        }
    }

    // ==================== TIMELINE FUNCTIONS ====================

    function timeToPosition(time) {
        if (totalTimeRange <= 0) return 0
        return Math.max(0, Math.min((time.getTime() - startTime.getTime()) / totalTimeRange * timelineWidth, timelineWidth))
    }

    function positionToTime(position) {
        if (timelineWidth <= 0) return startTime
        return new Date(startTime.getTime() + (Math.max(0, Math.min(position / timelineWidth, 1)) * totalTimeRange))
    }

    function syncScrollToTime(time) {
        isUpdatingFromTimeline = true
        currentTime = time

       // console.log("Syncing scroll to time:", Qt.formatDateTime(time, "yyyy-MM-dd hh:mm:ss"))

        // بررسی نیاز به بارگذاری داده
        var hasData = false
        var closestIndex = -1
        var minDiff = Number.MAX_VALUE

        for (var i = 0; i < modelData.length; i++) {
            var itemTime = typeof modelData[i].timestamp === 'number'
                    ? modelData[i].timestamp
                    : modelData[i].timestamp.getTime()
            var diff = Math.abs(itemTime - time.getTime())

            if (diff < minDiff) {
                minDiff = diff
                closestIndex = i
            }

            if (diff < 60000) { // 1 دقیقه
                hasData = true
            }
        }

        if (!hasData || modelData.length === 0) {
          //  console.log("No data found for this time, requesting...")
            requestDataUpdate(time)
        } else {
          //  console.log("Found data at index:", closestIndex, "with diff:", minDiff/1000, "seconds")
            if (closestIndex >= 0) {
                signalList.positionViewAtIndex(closestIndex, ListView.Center)
                selectedSignalIndex = closestIndex
            }
        }

        Qt.callLater(function() { isUpdatingFromTimeline = false })
    }

    function syncTimeToScroll() {
        if (isUpdatingFromTimeline) return

        var centerY = signalList.contentY + signalList.height / 2
        var centerIndex = signalList.indexAt(signalList.contentX, centerY)

        if (centerIndex >= 0 && centerIndex < modelData.length) {
            var ts = modelData[centerIndex].timestamp
            currentTime = typeof ts === 'number' ? new Date(ts) : ts
        }

        checkAndLoadMore()
    }

    // ==================== ECG DRAWING ====================

    function drawECGSignal(ctx, samples, width, height) {
        if (!samples || samples.length === 0) return

        ctx.clearRect(0, 0, width, height)

        // Grid
        //        ctx.strokeStyle = gridColor
        //        ctx.lineWidth = 0.5

        //        var verticalSpacing = width / 60
        //        for (var i = 0; i <= 60; i++) {
        //            ctx.beginPath()
        //            ctx.moveTo(i * verticalSpacing, 0)
        //            ctx.lineTo(i * verticalSpacing, height)
        //            ctx.stroke()
        //        }

        //        var horizontalSpacing = height / 5
        //        for (var i = 0; i <= 5; i++) {
        //            ctx.beginPath()
        //            ctx.moveTo(0, i * horizontalSpacing)
        //            ctx.lineTo(width, i * horizontalSpacing)
        //            ctx.stroke()
        //        }

        // ECG signal
        ctx.strokeStyle = signalColor
        ctx.lineWidth = 1.5
        ctx.lineCap = "round"
        ctx.lineJoin = "round"

        ctx.beginPath()

        for (var i = 0; i < samples.length; i++) {
            var x = (i / (samples.length - 1)) * width
            var normalizedValue = samples[i] / 128.0
            var y = height - (normalizedValue * (height * 0.5))

            if (i === 0) {
                ctx.moveTo(x, y)
            } else {
                ctx.lineTo(x, y)
            }
        }

        ctx.stroke()
    }

    // ==================== UI ====================

    Rectangle {
        anchors.fill: parent
        color: backgroundColor

        // Header با تاریخ و زمان
        Rectangle {
            id: headerBar
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 50
            color: "#2a2a3a"
            border.color: borderColor
            border.width: 1
            z: 5

            Row {
                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.verticalCenter: parent.verticalCenter
                spacing: 20

                Text {
                    text: qsTr("Current Time")+ mytrans.emptyString + ":"
                    color: "#cccccc"
                    font.pixelSize: 14
                    anchors.verticalCenter: parent.verticalCenter
                }

                Rectangle {
                    width: 200
                    height: 35
                    color: "#1a1a2a"
                    border.color: activeColor
                    border.width: 2
                    radius: 5
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        anchors.centerIn: parent
                        text: c
                        color: signalColor
                        font.pixelSize: 16
                        font.bold: true
                    }
                }
            }

            // Selected signal info
            Rectangle {
                anchors.right: parent.right
                anchors.rightMargin: 20
                anchors.verticalCenter: parent.verticalCenter
                width: 280
                height: 35
                visible: selectedSignalIndex >= 0 && selectedSecondIndex >= 0
                color: "#1a1a2a"
                border.color: signalColor
                border.width: 2
                radius: 5

                Row {
                    anchors.centerIn: parent
                    spacing: 10

                    Text {
                        text: qsTr("Selected")+ mytrans.emptyString + ":"
                        color: "#cccccc"
                        font.pixelSize: 12
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        text: {
                            if (selectedSignalIndex >= 0 && selectedSignalIndex < root.modelData.length && selectedSecondIndex >= 0) {
                                var baseTime = typeof root.modelData[selectedSignalIndex].timestamp === 'number'
                                        ? new Date(root.modelData[selectedSignalIndex].timestamp)
                                        : root.modelData[selectedSignalIndex].timestamp
                                var selectedTime = new Date(baseTime.getTime() + selectedSecondIndex * 1000)
                                return Qt.formatDateTime(selectedTime, "MM-dd hh:mm:ss")
                            }
                            return ""
                        }
                        color: signalColor
                        font.pixelSize: 14
                        font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }
            }
        }

        // Loading indicator
        Rectangle {
            id: loadingOverlay
            anchors.centerIn: parent
            width: 200
            height: 120
            visible: root.isLoadingData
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
                        running: root.isLoadingData
                    }
                }
                Text {
                    text: qsTr("Loading")+ mytrans.emptyString + "... "
                    anchors.horizontalCenter: parent.horizontalCenter
                    color: "#ecf0f1"; font.pixelSize: 14; font.bold: true
                }
            }
        }

        // Main Content
        Rectangle {
            anchors.top: headerBar.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: timelineArea.top
            color: "transparent"

            Row {
                anchors.fill: parent

                // Lead Column - FIXED (با Repeater)
                Rectangle {
                    width: leadColumnWidth
                    height: parent.height
                    color: "#2a2a3a"
                    border.color: borderColor
                    border.width: 1

                    ListView {
                        id: leadList
                        anchors.fill: parent
                        model: signalList.count
                        interactive: false
                        contentY: signalList.contentY

                        delegate: Rectangle {
                            width: leadColumnWidth
                            height: rowHeight
                            color: "transparent"
                            border.color: borderColor
                            border.width: 1

                            Text {
                                anchors.centerIn: parent
                                text: qsTr("ECG")+ mytrans.emptyString + " " + leadNames[selectedLead]
                                color: signalColor
                                font.pixelSize: 14
                                font.bold: true
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: {
                                    selectedLead = (selectedLead + 1) % leadNames.length
                                    requestDataUpdate(currentTime)
                                }
                            }
                        }
                    }
                }

                // Signal Column - OPTIMIZED با ListView
                ListView {
                    id: signalList
                    width: parent.width - leadColumnWidth - 20
                    height: parent.height
                    clip: true

                    model: root.modelData.length

                    cacheBuffer: rowHeight * 10 // کش 10 ردیف بالا و پایین

                    onContentYChanged: root.syncTimeToScroll()

                    delegate: Rectangle {
                        id: rowDelegate
                        width: signalList.width
                        height: rowHeight
                        color: backgroundColor
                        border.color: borderColor
                        border.width: 1

                        property int rowIndex: index

                        // Canvas برای رسم سیگنال ECG
                        Canvas {
                            id: signalCanvas
                            anchors.fill: parent
                            //antialiasing: true
                            renderStrategy: Canvas.Threaded
                            renderTarget: Canvas.FramebufferObject

                            property var ecgData: (rowDelegate.rowIndex >= 0 && rowDelegate.rowIndex < root.modelData.length) ? root.modelData[rowDelegate.rowIndex] : null

                            onEcgDataChanged: {
                                requestPaint()
                            }

                            onPaint: {
                                var ctx = getContext("2d")
                                if (ecgData && ecgData.ecgSamples && ecgData.ecgSamples.length > 0) {
                                    root.drawECGSignal(ctx, ecgData.ecgSamples, width, height)
                                } else {
                                    // رسم پس‌زمینه خالی
                                    ctx.fillStyle = root.backgroundColor
                                    ctx.fillRect(0, 0, width, height)

                                    // متن "No Data"
                                    ctx.fillStyle = "#ffffff"
                                    ctx.font = "12px Arial"
                                    ctx.textAlign = "center"
                                    ctx.fillText("No ECG Data", width/2, height/2)
                                }
                            }
                        }

                        // 60 قسمت شفاف برای انتخاب (روی Canvas)
                        Row {
                            anchors.fill: parent
                            spacing: 0

                            Repeater {
                                model: 60

                                Item {
                                    id: secondItem
                                    width: signalList.width / 60
                                    height: rowHeight

                                    property int secondIndex: index

                                    // Selection highlight
                                    Rectangle {
                                        anchors.fill: parent
                                        color: (selectedSignalIndex === rowDelegate.rowIndex && selectedSecondIndex === secondItem.secondIndex)
                                               ? "#4a6fa555"
                                               : "transparent"
                                        border.color: (selectedSignalIndex === rowDelegate.rowIndex && selectedSecondIndex === secondItem.secondIndex)
                                                      ? signalColor
                                                      : "transparent"
                                        border.width: 2
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        onClicked: {
                                            selectedSignalIndex = rowDelegate.rowIndex
                                            selectedSecondIndex = secondItem.secondIndex

                                            if (rowDelegate.rowIndex >= 0 && rowDelegate.rowIndex < root.modelData.length) {
                                                var baseTime = typeof root.modelData[rowDelegate.rowIndex].timestamp === 'number'
                                                        ? new Date(root.modelData[rowDelegate.rowIndex].timestamp)
                                                        : root.modelData[rowDelegate.rowIndex].timestamp

                                                currentTime = new Date(baseTime.getTime() + secondItem.secondIndex * 1000)

                                              //  console.log("Selected ROW:", rowDelegate.rowIndex, "SECOND:", secondItem.secondIndex, "at:", Qt.formatDateTime(currentTime, "yyyy-MM-dd hh:mm:ss"))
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

        // Timeline
        Rectangle {
            id: timelineArea
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: timelineHeight
            color: backgroundColor

            MouseArea {
                anchors.fill: parent
                property bool dragging: false

                onPressed: {
                    var x = mouse.x - 70
                    if (x >= 0 && x <= timelineWidth) {
                        dragging = true
                        isDragging = true
                        selectedTime = positionToTime(x)
                    }
                }

                onReleased: {
                    if (dragging) {
                        dragging = false
                        isDragging = false
                        syncScrollToTime(selectedTime)
                    }
                }

                onPositionChanged: {
                    if (dragging && pressed) {
                        var x = Math.max(0, Math.min(mouse.x - 70, timelineWidth))
                        selectedTime = positionToTime(x)
                    }
                }
            }

            Rectangle {
                id: track
                anchors.left: parent.left
                anchors.leftMargin: 70
                anchors.verticalCenter: parent.verticalCenter
                width: timelineWidth
                height: 8
                color: borderColor
                radius: 4

                Row {
                    anchors.fill: parent
                    Repeater {
                        model: 48
                        Rectangle {
                            width: timelineWidth / 48
                            height: track.height
                            color: index % 2 === 0 ? borderColor : "#505060"
                            radius: track.radius
                        }
                    }
                }

                // Timeline cursor
                Rectangle {
                    x: timeToPosition(isDragging ? selectedTime : currentTime) - 16
                    y: -12
                    width: 32
                    height: 32
                    radius: 16
                    color: "#e0e0e0"
                    border.color: activeColor
                    border.width: 3

                    Rectangle {
                        anchors.centerIn: parent
                        width: 16
                        height: 16
                        radius: 8
                        color: activeColor
                    }

                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.top
                        anchors.bottomMargin: 2
                        width: Math.max(timeText.width + 12, 100)
                        height: 22
                        color: backgroundColor
                        border.color: activeColor
                        border.width: 2
                        radius: 11

                        Text {
                            id: timeText
                            anchors.centerIn: parent
                            text: Qt.formatDateTime(isDragging ? selectedTime : currentTime, "MM-dd hh:mm:ss")
                            color: "#ffffff"
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }
                }
            }

            // Timeline labels
            Item {
                anchors.top: track.bottom
                anchors.topMargin: 2
                anchors.left: parent.left
                anchors.leftMargin: 70
                width: timelineWidth
                height: 25

                Repeater {
                    model: 5
                    Item {
                        x: (index * timelineWidth) / 4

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
                            width: Math.max(label.width + 8, 65)
                            height: 20
                            color: "#3a3a4a"
                            border.color: "#606060"
                            border.width: 1
                            radius: 2

                            Text {
                                id: label
                                anchors.centerIn: parent
                                text: Qt.formatDateTime(new Date(startTime.getTime() + (index / 4.0 * totalTimeRange)), "MM-dd hh:mm:ss")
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

    // ==================== CONNECTIONS ====================

    Connections {
        target: dsDB
        function onDisclosureDataChanged(data) {
          //  console.log("Data received:", data.model.length, "records")
            mergeNewData(data.model, data.startPacket, data.endPacket)
            startTime = data.startTimeLine
            endTime = data.endTimeLine
            isLoadingData = false
        }
    }

    Component.onCompleted: {
      //  console.log("ECG Viewer initialized - Optimized version")
        // درخواست اولیه برای زمان فعلی
        // requestDataUpdate(currentTime)
    }

}
