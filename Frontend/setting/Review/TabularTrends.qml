import QDateTime 1.0
import QtQuick 2.15
import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15

import "qrc:/qml/style"

//TabularTrends
Item {
    id:  root
    anchors.fill: parent
    width: 800
    height: 450


    // === DATA AREA SIZE PROPERTIES ===
    // Parameter column properties
    property int parameterColumnWidth: 120
    property int alarmAreaHeight: 10
    property int timeHeaderHeight: 40
    property int parameterRowHeight: 60
    property int parameterNameFontSize: 14
    property int parameterUnitFontSize: 9

    // Data cell properties
    property int dataCellWidth: 120
    property int dataCellHeight: parameterRowHeight
    property int dataFontSize: 14
    property int dataCellBorderWidth: 1

    // Timeline properties
    property int timelineAreaHeight: 70
    property int timelineTrackHeight: 8
    property int timelineSliderSize: 32
    property int timelineSliderInnerSize: 16
    property int timeLabelHeight: 25
    property int timeLabelFontSize: 12
    property int timeDisplayFontSize: 10
    property int timeDisplayMinWidth: 100
    property int timeDisplayPadding: 12
    property int timeDisplayHeight: 22

    // Header and time display properties
    property int timeHeaderFontSize: 14
    property int timeColumnFontSize: 14
    property int dateDisplayFontSize: 14

    // Spacing and margins
    property int columnSpacing: 0
    property int timelineLeftMargin: 70
    property int timelineLabelTopMargin: 2
    property int timelineLabelBottomMargin: 11
    property int sliderTimeDisplayBottomMargin: 2

    // Loading overlay properties
    property int loadingOverlayWidth: 120
    property int loadingOverlayHeight: 80
    property int loadingSpinnerSize: 32
    property int loadingSpinnerDotSize: 8
    property int loadingTextFontSize: 14
    property int loadingSpacing: 10
    // === END SIZE PROPERTIES ===

    property var dataPackets: []
    property int maxPackets: 3    // حداکثر 3 پکت در حافظه
    property int centerPacketIndex: 0  // اندیس پکت مرکزی
    property var modelData: []
    property var timeData: modelData
    property int selectedIntervalIndex: _intervals.currentIndex
    property int currentTimeIndex: 0
    property string requestType: "center"
    property date currentTime: new Date()
    property date startTime: new Date(2025, 6, 28, 8, 0, 0)
    property date endTime: new Date(2025, 6, 28, 10, 30, 0)
    property bool isUpdatingFromTimeline: false
    property bool isFirstData: false

    // برای بهینه‌سازی محاسبات
    property bool isProcessingUpdate: false
    property int deferredUpdateTimer: 0

    property bool isAtLatestData: false
    property bool autoFollowLatest: false  // تنظیم خودکار دنبال کردن آخرین داده
    property int latestDataThreshold: 3   // آستانه برای تشخیص نزدیک بودن به آخرین داده

    property real savedScrollPosition: 0
    property bool isSeamlessUpdate: false
    property int previousDataLength: 0
    property real scrollVelocity: 0
    property bool isUserScrolling: false

    // Loading states
    property bool isLoading: false
    property bool isLoadingPrevious: false
    property bool isLoadingNext: false

    // Scroll management
    property bool canLoadPrevious: true
    property bool canLoadNext: true
    property int loadTriggerDistance: 16  // وقتی 16 آیتم تا انتها مانده، لود کن

    property color alarmFlag: "#ff4444"
    property color background: Color.theme.foreground
    property color colorActive: "#4a6fa5"
    property color backgroundTitle: "#3a3a4a"
    property color colorTitle: "#ffffff"
    property color colorUnit: "#a0a0a0"
    property color colorBorder: "#404050"
    property color colorValue: "#ffffff"
    property color colorEmptyValue: "#606060"
    property color colorSpecificValue: "#808080"
    property color colorGridLine1: colorBorder
    property color colorGridLine2: "#505060"

    // Updated parameters data based on C++ code - Updated display format
    property var parametersData: [
        {name: "HR", unit: "bpm", key: "hr", type: "vital", displayType: "single"},
        {name: "SpO2", unit: "%", key: "spo2", type: "vital", displayType: "single"},
        {name: "NIBP", unit: "mmHg", key: "nibp", type: "pressure", displayType: "single"},
        {name: "RR", unit: "rpm", key: "rr", sourceKey: "rrSource", type: "vital", displayType: "single"},
        {name: "PR", unit: "bpm", key: "pr", sourceKey: "prSource", type: "vital", displayType: "single"},
        {name: "T1/T2", unit: "°C", key: "Temperature", type: "temperature", displayType: "single"},
        {name: "IBP", unit: "mmHg", key: "ibp", labelKey: "ibpLabel", type: "pressure", displayType: "single"},
        {name: "Et/Fi", unit: "mmHg", key: "Co2", type: "gas", displayType: "single"},
        {name: "PPV", unit: "%", key: "ppv", type: "pressure", displayType: "single"}

    ]

    onCurrentTimeChanged: {
        // شروع تایمر برای بررسی نیاز به لود بیشتر
        loadMoreTimer.restart()
    }

    // Timer برای defer کردن محاسبات سنگین
    Timer {
        id: updateTimer
        interval: 50
        repeat: false
        onTriggered: {
            root.performDeferredUpdate()
        }
    }
    Timer {
        id: loadMoreTimer
        interval: 100
        repeat: false
        onTriggered: {
            root.checkScrollPosition()
        }
    }
    Timer {
        id: scrollEndTimer
        interval: 200
        repeat: false
        onTriggered: {
            root.isUserScrolling = false
           // console.log("User scrolling ended")
        }
    }

    function adjustScrollPositionSeamlessly(requestType, oldContentX, oldDataLength) {
     //   console.log("=== Adjusting Scroll Position Seamlessly ===")
     //   console.log("RequestType:", requestType, "OldContentX:", oldContentX, "OldDataLength:", oldDataLength, "NewDataLength:", modelData.length)

        var newContentWidth = Math.max(modelData.length * dataCellWidth, mainFlickable.width)
        var targetX = oldContentX

        if (requestType === "previous") {
            var addedItems = modelData.length - oldDataLength
            var offsetX = addedItems * dataCellWidth

            targetX = oldContentX + offsetX

         //   console.log("Previous: Added items:", addedItems, "Offset:", offsetX, "Target:", targetX)
            root.currentTimeIndex = root.currentTimeIndex + addedItems

        } else if (requestType === "next") {
            targetX = oldContentX
         //   console.log("Next: Keeping position at:", targetX)
        }

        targetX = Math.max(0, Math.min(targetX, newContentWidth - mainFlickable.width))

        // همزمان همه را sync کن
        mainFlickable.contentX = targetX
        alarmFlickable.contentX = targetX
        timeFlickable.contentX = targetX

       // console.log("Final scroll position set to:", targetX)
        syncTimelineToDataArea()
        root.isSeamlessUpdate = false
    }
    function checkScrollPosition() {
        if (isLoading || isLoadingPrevious || isLoadingNext) return

        var totalItems = modelData.length
        if (totalItems === 0) return

      //  console.log("Checking scroll position - currentIndex:", currentTimeIndex, "totalItems:", totalItems)

        // بررسی نیاز به لود previous
        if (currentTimeIndex < loadTriggerDistance && canLoadPrevious) {
         //   console.log("Near start, loading previous data")
            loadPreviousData()
        }
        // بررسی نیاز به لود next
        else if ((totalItems - currentTimeIndex) <= loadTriggerDistance && canLoadNext) {
          //  console.log("Near end, loading next data")
            loadNextData()
        }
    }

    function loadPreviousData() {
        if (isLoadingPrevious || !canLoadPrevious) return

     //   console.log("Loading previous data...")
        root.isSeamlessUpdate = true
        requestDataUpdate("previous")
    }

    function loadNextData() {
        if (isLoadingNext || !canLoadNext) return

     //   console.log("Loading next data...")
        root.isSeamlessUpdate = true
        requestDataUpdate("next")
    }

    function requestDataUpdate(requestType) {
        if (isLoading) return
     //   console.log("Requesting data with interval:", intervals[selectedIntervalIndex].seconds)
        isLoading = true

        if (requestType === "previous") isLoadingPrevious = true
        if (requestType === "next") isLoadingNext = true

        dsDB.dbCom.target = Enumerations.DBCOMTARGET_TABULARTRENDS_NOACTION
        if (requestType === "open") dsDB.dbCom.target = Enumerations.DBCOMTARGET_TABULARTRENDS_OPEN
        if (requestType === "close"){
            isLoading = false
            dsDB.dbCom.target = Enumerations.DBCOMTARGET_TABULARTRENDS_CLOSE
        }

        dsDB.dbCom.interval = intervals[selectedIntervalIndex].seconds
        dsDB.dbCom.currentTime = currentTime
        dsDB.emit_dbCom()
    }

    function syncDataAreaToTime(targetTime) {
        if (!modelData || modelData.length === 0) {
          //  console.log("No model data available for sync")
            currentTime = targetTime
            requestDataUpdate()
            return
        }

     //   console.log("Syncing data area to time:", targetTime)

        var closestIndex = findClosestTimeIndex(targetTime)

        // اگر داده‌ای برای زمان انتخابی وجود ندارد، درخواست داده جدید
        var timeDiff = Math.abs(new Date(modelData[closestIndex].timestamp).getTime() - targetTime.getTime())
        if (timeDiff > intervals[selectedIntervalIndex].seconds * 1000) {
       //     console.log("Data not available for selected time, requesting new data")
            currentTime = targetTime
            requestDataUpdate()
            return
        }

        // به‌روزرسانی currentTimeIndex و اسکرول data area
        isUpdatingFromTimeline = true
        currentTimeIndex = closestIndex
        currentTime = new Date(modelData[closestIndex].timestamp)

        // محاسبه موقعیت target
        var targetX = closestIndex * dataCellWidth - (mainFlickable.width / 2)
        targetX = Math.max(0, Math.min(targetX, mainFlickable.contentWidth - mainFlickable.width))

        // اصلاح: sync کردن همه flickable ها به صورت همزمان
        mainFlickable.contentX = targetX
        alarmFlickable.contentX = targetX
        timeFlickable.contentX = targetX

        // انیمیشن نرم حذف شد چون باعث عدم sync می‌شد
        isUpdatingFromTimeline = false
    }
    // تابع بهینه برای پیدا کردن نزدیک‌ترین زمان
    function findClosestTimeIndex(targetTime) {
        if (!modelData || modelData.length === 0) return 0

        var targetTimeMs = targetTime.getTime()
        var closestIndex = 0
        var closestTimeDiff = Math.abs(new Date(modelData[0].timestamp).getTime() - targetTimeMs)

        for (var i = 1; i < modelData.length; i++) {
            var timeDiff = Math.abs(new Date(modelData[i].timestamp).getTime() - targetTimeMs)
            if (timeDiff < closestTimeDiff) {
                closestTimeDiff = timeDiff
                closestIndex = i
            }
        }
        return closestIndex
    }

    function syncTimelineToDataArea() {
        if (isUpdatingFromTimeline || !modelData || currentTimeIndex >= modelData.length) {
            return
        }

        var dataPoint = modelData[currentTimeIndex]
        if (dataPoint && dataPoint.timestamp) {
            currentTime = new Date(dataPoint.timestamp)
        }
    }

    function checkIfAtLatestData() {
        if (!modelData || modelData.length === 0) {
            isAtLatestData = false
            return
        }

        var distanceFromEnd = modelData.length - 1 - currentTimeIndex
        var wasAtLatest = isAtLatestData
        isAtLatestData = distanceFromEnd <= latestDataThreshold

     //   console.log("Distance from end:", distanceFromEnd, "Is at latest:", isAtLatestData)

        // اگر قبلاً در انتها نبود ولی الان در انتهاست، autoFollow را فعال کن
        if (!wasAtLatest && isAtLatestData) {
            autoFollowLatest = true
     //       console.log("Auto-follow latest data enabled")
        }
        // اگر کاربر از انتها دور شد، autoFollow را غیرفعال کن
        else if (wasAtLatest && !isAtLatestData) {
            autoFollowLatest = false
     //       console.log("Auto-follow latest data disabled - user moved away")
        }
    }

    // بهینه‌سازی handleModelUpdate با defer
    function handleModelUpdate(dbComValue) {
        root.isFirstData = true
     //   console.log("=== Model Update Started ===")

        if (isProcessingUpdate) {
          //  console.log("Update already in progress, deferring...")
            updateTimer.restart()
            return
        }

        isProcessingUpdate = true

        var oldContentX = mainFlickable.contentX
        var oldDataLength = modelData.length
        var currentRequestType = requestType
        var wasAtLatest = isAtLatestData  // ذخیره وضعیت قبلی

        // ذخیره حالت قبلی
        var previousTime = currentTime
        var wasDataAvailable = modelData.length > 0

        // بروزرسانی اولیه سریع
        if (dbComValue && dbComValue.model && Array.isArray(dbComValue.model)) {
            var newPacket = {
                data: dbComValue.model,
                startTime: dbComValue.startPacket,
                endTime: dbComValue.endPacket,
                requestType: requestType,
                centerTime: dbComValue.currentTime
            }

            if (requestType === "center") {
                // اولین پکت یا ریست
                dataPackets = [newPacket]
                centerPacketIndex = 0
            }
            else if (requestType === "previous") {
                // اضافه کردن پکت قبلی
                dataPackets.unshift(newPacket)
                centerPacketIndex++

                if (dataPackets.length > maxPackets) {
                    dataPackets.pop()
                    centerPacketIndex--
                    canLoadNext = true
                }
            }
            else if (requestType === "next") {
                // اضافه کردن پکت بعدی
                dataPackets.push(newPacket)

                if (dataPackets.length > maxPackets) {
                    dataPackets.shift()
                    canLoadPrevious = true
                }
                else {
                    centerPacketIndex = dataPackets.length - 1
                }
            }

            // ترکیب داده‌ها
            var allData = []

            // جمع‌آوری داده از همه پکت‌ها
            for (var i = 0; i < dataPackets.length; i++) {
                var packet = dataPackets[i]
                if (packet && packet.data) {
                    for (var j = 0; j < packet.data.length; j++) {
                        allData.push(packet.data[j])
                    }
                }
            }

            // مرتب‌سازی بر اساس timestamp
            allData.sort(function(a, b) {
                var timeA = new Date(a.timestamp).getTime()
                var timeB = new Date(b.timestamp).getTime()
                return timeA - timeB
            })

            // حذف تکراری‌ها
            var uniqueData = []
            for (var i = 0; i < allData.length; i++) {
                if (i === 0 || new Date(allData[i].timestamp).getTime() !== new Date(allData[i-1].timestamp).getTime()) {
                    uniqueData.push(allData[i])
                }
            }

            var oldModelLength = modelData.length
            modelData = uniqueData
            timeData = modelData
         //   console.log("Model updated with", modelData.length, "points")

            // اگر داده جدید اضافه شده و قبلاً در انتها بودیم
            if (wasAtLatest && autoFollowLatest && modelData.length > oldModelLength) {
             //   console.log("New data added and auto-follow is active - moving to latest")

                // به آخرین داده برو
                currentTimeIndex = modelData.length - 1
                if (modelData[currentTimeIndex] && modelData[currentTimeIndex].timestamp) {
                    currentTime = new Date(modelData[currentTimeIndex].timestamp)
                }

                // محاسبه موقعیت اسکرول برای نمایش آخرین داده در وسط صفحه
                var targetX = Math.max(0, (modelData.length - 1) * dataCellWidth - (mainFlickable.width / 2))
                targetX = Math.min(targetX, (modelData.length * dataCellWidth) - mainFlickable.width)

                // اسکرول همه flickable ها به موقعیت جدید
                mainFlickable.contentX = targetX
                alarmFlickable.contentX = targetX
                timeFlickable.contentX = targetX

             //   console.log("Auto-follow: Scrolled to position", targetX, "for index", currentTimeIndex)
            }
            // در غیر این صورت رفتار عادی
            else if (root.isSeamlessUpdate && (requestType === "previous" || requestType === "next")) {
                adjustScrollPositionSeamlessly(currentRequestType, oldContentX, oldDataLength)
            }

        } else {
            modelData = []
            timeData = []
        }

        isLoading = false
        isLoadingPrevious = false
        isLoadingNext = false

        // defer کردن محاسبات سنگین
        updateTimer.restart()
    }

    function performDeferredUpdate() {
     //   console.log("Performing deferred update calculations...")

        var previousTime = currentTime
        var wasDataAvailable = timeData.length > 0

        if (timeData.length > 0) {
            // اگر قبلاً داده داشتیم، سعی کن همان زمان را حفظ کن
            if (wasDataAvailable && previousTime) {
                Qt.callLater(function() {
                    syncDataAreaToTime(previousTime)
                })
            } else {
                // پیدا کردن اولین داده معتبر
                findFirstValidData()
            }
        }

        isProcessingUpdate = false
     //   console.log("=== Model Update Completed ===")
    }

    function findFirstValidData() {
        for (var i = 0; i < modelData.length; i++) {
            var point = modelData[i]
            if (point.hr && point.hr !== "" && point.hr !== "9999") {
             //   console.log("Valid data at index", i, "HR:", point.hr)
                currentTimeIndex = i
                if (point.timestamp) {
                    currentTime = new Date(point.timestamp)
                }
                break
            }
        }
    }

    // Updated getValue function to handle new display formats
    function getValue(timeIndex, paramIndex) {
        if (!modelData || timeIndex >= modelData.length || paramIndex >= parametersData.length) {
            return "N/A"
        }

        var dataPoint = modelData[timeIndex]
        if (!dataPoint) return "N/A"

        var paramData = parametersData[paramIndex]

        var value = dataPoint[paramData.key]
        return value.toString()

    }

    function getTimeString(timeIndex) {
        if (!modelData || timeIndex >= modelData.length) return "N/A"

        var dataPoint = modelData[timeIndex]
        if (dataPoint.timestamp) {
            var timestamp = new Date(dataPoint.timestamp)

            // بررسی interval انتخابی برای تعیین فرمت نمایش
            var selectedInterval = intervals[selectedIntervalIndex]
            var intervalSeconds = selectedInterval.seconds

            // فقط برای 5 ثانیه و 30 ثانیه، ثانیه نمایش داده شود
            if (intervalSeconds === 5 || intervalSeconds === 30) {
                return Qt.formatDateTime(timestamp, "hh:mm:ss")
            } else {
                // برای سایر interval ها، ثانیه نمایش داده نشود
                return Qt.formatDateTime(timestamp, "hh:mm")
            }
        }
        return "N/A"
    }

    // انیمیشن نرم برای اسکرول
    NumberAnimation {
        id: scrollAnimation
        target: mainFlickable
        property: "contentX"
        duration: 0
        easing.type: Easing.OutCubic
    }

    Text {
        anchors.centerIn: parent
        text: qsTr("No data available")+ mytrans.emptyString
        color: "#ffffff"
        font.pixelSize: 16
        horizontalAlignment: Text.AlignHCenter
        visible: !root.isFirstData
    }

    // Main container
    Rectangle {
        anchors.fill: parent
        color: root.background
        visible: root.isFirstData

        // Loading overlay
        //                    Rectangle {
        //                        anchors.fill: parent
        //                        color: "#80000000"
        //                        visible: root.isLoading
        //                        z: 200

        //                        Rectangle {
        //                            anchors.centerIn: parent
        //                            width: root.loadingOverlayWidth
        //                            height: root.loadingOverlayHeight
        //                            radius: 8
        //                            color: root.backgroundTitle
        //                            border.color: root.colorBorder
        //                            border.width: 2

        //                            Column {
        //                                anchors.centerIn: parent
        //                                spacing: root.loadingSpacing

        //                                Rectangle {
        //                                    id: loadingSpinner
        //                                    width: root.loadingSpinnerSize
        //                                    height: root.loadingSpinnerSize
        //                                    radius: root.loadingSpinnerSize / 2
        //                                    color: "transparent"
        //                                    border.color: root.colorActive
        //                                    border.width: 3
        //                                    anchors.horizontalCenter: parent.horizontalCenter

        //                                    Rectangle {
        //                                        width: root.loadingSpinnerDotSize
        //                                        height: root.loadingSpinnerDotSize
        //                                        radius: root.loadingSpinnerDotSize / 2
        //                                        color: root.colorActive
        //                                        x: (root.loadingSpinnerSize - root.loadingSpinnerDotSize) / 2
        //                                        y: 2
        //                                    }

        //                                    RotationAnimation {
        //                                        target: loadingSpinner
        //                                        property: "rotation"
        //                                        from: 0
        //                                        to: 360
        //                                        duration: 1000
        //                                        loops: Animation.Infinite
        //                                        running: root.isLoading
        //                                    }
        //                                }

        //                                Text {
        //                                    text: "Loading..."
        //                                    color: root.colorTitle
        //                                    font.pixelSize: root.loadingTextFontSize
        //                                    anchors.horizontalCenter: parent.horizontalCenter
        //                                }
        //                            }
        //                        }
        //                    }

        // Fixed Parameter column with HR fixed at top
        Rectangle {
            id: parameterColumn
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.bottom: timelineArea.top
            width: root.parameterColumnWidth
            color: root.backgroundTitle
            border.color: root.colorBorder
            border.width: 1
            z: 2

            Column {
                anchors.fill: parent
                spacing: root.columnSpacing

                // Fixed alarm space
                Rectangle {
                    id: paramAlarmSpace
                    width: parent.width
                    height: root.alarmAreaHeight
                    color: root.background
                }

                // Fixed header cell
                Rectangle {
                    id: paramHeaderCell
                    width: parent.width
                    height: root.timeHeaderHeight
                    color: root.background

                    Text {
                        anchors.centerIn: parent
                        text: SystemDateTime.dateStringToLocalString(Qt.formatDate(root.currentTime, "yyyy-MM-dd"),"yyyy-MM-dd","yyyy-MM-dd")
                        color: root.colorTitle
                        font.pixelSize: root.dateDisplayFontSize
                        font.bold: true
                    }
                }

                // Fixed HR parameter (always at top)
                Rectangle {
                    id: fixedHRParameter
                    width: parent.width
                    height: root.parameterRowHeight
                    color: "transparent"
                    border.color: root.colorBorder
                    border.width: root.dataCellBorderWidth

                    Column {
                        anchors.centerIn: parent
                        spacing: 2
                        Text {
                            text: qsTr("HR")+ mytrans.emptyString
                            color: root.colorTitle
                            font.pixelSize: root.parameterNameFontSize
                            font.bold: true
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                        Text {
                            text: qsTr("bpm")+ mytrans.emptyString
                            color: root.colorUnit
                            font.pixelSize: root.parameterUnitFontSize
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }
                }

                // Scrollable parameters area (excluding HR)
                Item {
                    width: parent.width
                    height: parent.height - paramAlarmSpace.height - paramHeaderCell.height - fixedHRParameter.height
                    clip: true

                    Column {
                        id: scrollableParameterColumn
                        width: parent.width
                        y: -dataFlickable.contentY  // Synchronize with data area scroll

                        Repeater {
                            id: parameterRepeater
                            model: root.parametersData.slice(1) // Skip HR (first element)

                            Rectangle {
                                width: root.parameterColumnWidth
                                height: root.parameterRowHeight
                                color: "transparent"

                                border.color: root.colorBorder
                                border.width: root.dataCellBorderWidth

                                Column {
                                    anchors.centerIn: parent
                                    spacing: 2
                                    Text {
                                        text: modelData.name
                                        color: root.colorTitle
                                        font.pixelSize: root.parameterNameFontSize
                                        font.bold: true
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                    Text {
                                        text: modelData.unit
                                        color: root.colorUnit
                                        font.pixelSize: root.parameterUnitFontSize
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // Data area with fixed header
        Rectangle {
            anchors.top: parent.top
            anchors.left: parameterColumn.right
            anchors.right: parent.right
            anchors.bottom: timelineArea.top
            color: "transparent"
            clip: true

            Text {
                anchors.centerIn: parent
                text: qsTr("No data available")+ mytrans.emptyString + "\n"+ qsTr("Model items")+ mytrans.emptyString + ": " + root.modelData.length
                color: "#ffffff"
                font.pixelSize: 16
                horizontalAlignment: Text.AlignHCenter
                visible: root.modelData.length === 0 && !root.isLoading
            }

            Column {
                anchors.fill: parent
                spacing: root.columnSpacing

                // Fixed alarm indicator row
                Rectangle {
                    id: fixedAlarmRow
                    width: parent.width
                    height: root.alarmAreaHeight
                    color: root.background
                    clip: true

                    Flickable {
                        id: alarmFlickable
                        anchors.fill: parent
                        contentWidth: Math.max(root.modelData.length * root.dataCellWidth, parent.width)
                        contentHeight: parent.height
                        interactive: false
                        clip: true

                        Row {
                            anchors.fill: parent
                            Repeater {
                                model: root.modelData.length
                                Rectangle {
                                    width: root.dataCellWidth
                                    height: root.alarmAreaHeight
                                    color: {
                                        if (root.alarmGrid && index < root.alarmGrid.length && root.alarmGrid[index]) {
                                            return root.alarmFlag
                                        }
                                        return "transparent"
                                    }
                                }
                            }
                        }
                    }
                }

                // Fixed time row
                Rectangle {
                    id: fixedTimeRow
                    width: parent.width
                    height: root.timeHeaderHeight
                    color: root.backgroundTitle
                    clip: true

                    Flickable {
                        id: timeFlickable
                        anchors.fill: parent
                        contentWidth: Math.max(root.modelData.length * root.dataCellWidth, parent.width)
                        contentHeight: parent.height
                        interactive: false
                        clip: true

                        Row {
                            Repeater {
                                model: root.modelData.length
                                Rectangle {
                                    width: root.dataCellWidth
                                    height: root.timeHeaderHeight
                                    color: root.currentTimeIndex === index ? root.colorActive : "transparent"
                                    border.color: root.colorBorder
                                    border.width: root.dataCellBorderWidth

                                    Text {
                                        anchors.centerIn: parent
                                        text: root.getTimeString(index)
                                        color: root.colorTitle
                                        font.pixelSize: root.timeColumnFontSize
                                        font.bold: root.currentTimeIndex === index
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        onClicked: {

                                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                            root.isUpdatingFromTimeline = true
                                            root.currentTimeIndex = index
                                            root.syncTimelineToDataArea()
                                            root.isUpdatingFromTimeline = false
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                // Scrollable data area
                Rectangle {
                    width: parent.width
                    height: parent.height - fixedAlarmRow.height - fixedTimeRow.height
                    color: "transparent"
                    clip: true

                    Flickable {//X
                        id: mainFlickable
                        anchors.fill: parent
                        contentWidth: Math.max(root.modelData.length * root.dataCellWidth, width)
                        contentHeight: height
                        clip: true
                        visible: root.modelData.length > 0
                        maximumFlickVelocity: 50
                        flickDeceleration: 10000
                        boundsBehavior: Flickable.StopAtBounds

                        // Synchronize horizontal scroll with fixed rows
                        onContentXChanged: {
                            // همیشه sync کن، مگر اینکه timeline در حال drag باشد
                            if (!timelineArea.isDragging) {
                                alarmFlickable.contentX = contentX
                                timeFlickable.contentX = contentX
                            }

                            // بقیه logic برای به‌روزرسانی currentTimeIndex
                            if (!root.isUpdatingFromTimeline && !timelineArea.isDragging) {
                                if (Math.abs(contentX - lastContentX) > updateThreshold) {
                                    lastContentX = contentX

                                    var centerX = contentX + width / 2
                                    var centerIndex = Math.round(centerX / root.dataCellWidth)
                                    centerIndex = Math.max(0, Math.min(centerIndex, root.modelData.length - 1))

                                    if (centerIndex !== root.currentTimeIndex) {
                                        root.currentTimeIndex = centerIndex
                                        root.syncTimelineToDataArea()
                                        root.checkIfAtLatestData()
                                        loadMoreTimer.restart()
                                    }
                                }
                            }
                        }

                        onMovementStarted: {
                            root.isUserScrolling = true
                            root.scrollVelocity = horizontalVelocity
                          //  console.log("User started scrolling with velocity:", horizontalVelocity)
                        }

                        onMovementEnded: {
                            scrollEndTimer.restart()
                          //  console.log("User scroll movement ended")
                        }

                        onFlickStarted: {
                            root.isUserScrolling = true
                          //  console.log("User flick started")
                        }

                        onFlickEnded: {
                            scrollEndTimer.restart()
                          //  console.log("User flick ended")

                            lastContentX = contentX

                            var centerX = contentX + width / 2
                            var centerIndex = Math.round(centerX / root.dataCellWidth)
                            centerIndex = Math.max(0, Math.min(centerIndex, root.modelData.length - 1))

                            if (centerIndex !== root.currentTimeIndex) {
                                root.currentTimeIndex = centerIndex
                                root.syncTimelineToDataArea()
                                root.checkIfAtLatestData()
                                loadMoreTimer.restart()
                            }
                        }

                        rebound: Transition {
                            NumberAnimation {
                                properties: "contentX, contentY"
                                duration: 0
                                easing.type: Easing.OutCubic
                            }
                        }

                        // بهینه‌سازی onContentXChanged
                        property real lastContentX: 0
                        property int updateThreshold: 10

                        Column {
                            anchors.top: parent.top
                            anchors.left: parent.left
                            spacing: root.columnSpacing

                            // Fixed HR data row (always at top)
                            Rectangle {
                                width: root.modelData.length * root.dataCellWidth
                                height: root.dataCellHeight
                                color: "transparent"

                                Row {
                                    Repeater {
                                        model: root.modelData.length

                                        Rectangle {
                                            width: root.dataCellWidth
                                            height: root.dataCellHeight
                                            color: root.currentTimeIndex === index ? root.colorActive : root.background
                                            border.color: root.colorBorder
                                            border.width: root.dataCellBorderWidth

                                            property string cellValue: root.getValue(index, 0) // HR is always index 0

                                            Text {
                                                anchors.centerIn: parent
                                                text: parent.cellValue
                                                color: parent.cellValue === "--" ? root.colorEmptyValue : root.colorValue
                                                font.pixelSize: root.dataFontSize
                                                font.bold: parent.cellValue !== "--"
                                                wrapMode: Text.WordWrap
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }

                                            MouseArea {
                                                anchors.fill: parent
                                                cursorShape: Qt.PointingHandCursor
                                                onClicked: {

                                                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                                    root.isUpdatingFromTimeline = true
                                                    root.currentTimeIndex = index
                                                    root.syncTimelineToDataArea()
                                                    root.isUpdatingFromTimeline = false
                                                }
                                            }
                                        }
                                    }
                                }
                            }

                            // Scrollable data grid (excluding HR)
                            Flickable {//Y
                                id: dataFlickable
                                width: parent.width
                                height: mainFlickable.height - root.dataCellHeight // Subtract HR row height
                                contentHeight: Math.max((root.parametersData.length - 1) * root.dataCellHeight, height) // -1 because HR is fixed
                                contentWidth: parent.width
                                clip: true
                                boundsBehavior: Flickable.StopAtBounds

                                Column {
                                    anchors.top: parent.top
                                    anchors.left: parent.left

                                    // Data rows (excluding HR which is index 0)
                                    Repeater {
                                        model: root.parametersData.length - 1 // Exclude HR

                                        Rectangle {
                                            width: root.modelData.length * root.dataCellWidth
                                            height: root.dataCellHeight
                                            color: "transparent"

                                            property int paramIndex: index + 1 // +1 because we skip HR (index 0)

                                            Row {
                                                Repeater {
                                                    model: root.modelData.length

                                                    Rectangle {
                                                        width: root.dataCellWidth
                                                        height: root.dataCellHeight
                                                        color: root.currentTimeIndex === index ? root.colorActive : root.background
                                                        border.color: root.colorBorder
                                                        border.width: root.dataCellBorderWidth

                                                        property string cellValue: root.getValue(index, parent.parent.paramIndex)

                                                        Text {
                                                            anchors.centerIn: parent
                                                            text: parent.cellValue
                                                            color: parent.cellValue === "--" ? root.colorEmptyValue : root.colorValue
                                                            font.pixelSize: root.dataFontSize
                                                            font.bold: parent.cellValue !== "--"
                                                            wrapMode: Text.WordWrap
                                                            horizontalAlignment: Text.AlignHCenter
                                                            verticalAlignment: Text.AlignVCenter
                                                        }

                                                        MouseArea {
                                                            anchors.fill: parent
                                                            cursorShape: Qt.PointingHandCursor
                                                            onClicked: {

                                                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                                                root.isUpdatingFromTimeline = true
                                                                root.currentTimeIndex = index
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

        // Timeline area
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

            function timeToPosition(time) {
                if (totalTimeRange <= 0) return 0
                var ratio = (time.getTime() - startTime.getTime()) / totalTimeRange
                return Math.max(0, Math.min(ratio * timelineWidth, timelineWidth))
            }

            function positionToTime(position) {
                if (timelineWidth <= 0) return startTime
                var ratio = Math.max(0, Math.min(position / timelineWidth, 1))
                return new Date(startTime.getTime() + (ratio * totalTimeRange))
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                property bool timelineDragging: false

                onPressed: {
                    var timelineStartX = root.timelineLeftMargin + 30 // 100 original, adjusted with property
                    if (mouse.x >= timelineStartX && mouse.x <= timelineStartX + timelineArea.timelineWidth) {
                        timelineDragging = true
                        timelineArea.isDragging = true
                        var relativeX = mouse.x - timelineStartX
                        var newTime = timelineArea.positionToTime(relativeX)
                        timelineArea.selectedTime = newTime

                        // فوری sync کن تا لرزش نداشته باشد
                        // root.syncDataAreaToTime(newTime)
                    }
                }

                onReleased: {
                    if (timelineDragging) {
                        timelineDragging = false
                        timelineArea.isDragging = false
                        // دوباره sync کن برای اطمینان
                        root.syncDataAreaToTime(timelineArea.selectedTime)
                    }
                }

                onPositionChanged: {
                    if (timelineDragging && pressed) {
                        var timelineStartX = root.timelineLeftMargin + 30
                        var relativeX = Math.max(0, Math.min(mouse.x - timelineStartX, timelineArea.timelineWidth))
                        var newTime = timelineArea.positionToTime(relativeX)
                        timelineArea.selectedTime = newTime

                        // در حین drag هم sync کن
                        //  root.syncDataAreaToTime(newTime)
                    }
                }
            }

            // Timeline track
            Rectangle {
                id: timelineTrack
                anchors.left: parent.left
                anchors.leftMargin: root.timelineLeftMargin
                anchors.verticalCenter: parent.verticalCenter
                width: timelineArea.timelineWidth
                height: root.timelineTrackHeight
                color: root.colorBorder
                radius: root.timelineTrackHeight / 2

                property int totalHours: Math.ceil(timelineArea.totalTimeRange / (1000 * 60 * 60))
                property int selectedIntervalSeconds: intervals[root.selectedIntervalIndex].seconds
                property int gridDivisions: {
                    if (selectedIntervalSeconds <= 30) {
                        return Math.min(totalHours * 12, 288)
                    } else if (selectedIntervalSeconds <= 300) {
                        return Math.min(totalHours * 4, 96)
                    } else if (selectedIntervalSeconds <= 1800) {
                        return Math.min(totalHours * 2, 48)
                    } else if (selectedIntervalSeconds <= 7200) {
                        return Math.min(totalHours, 24)
                    } else {
                        return Math.min(Math.ceil(totalHours / 2), 12)
                    }
                }

                Row {
                    anchors.fill: parent
                    spacing: 0
                    Repeater {
                        model: timelineTrack.gridDivisions
                        Rectangle {
                            width: timelineArea.timelineWidth / timelineTrack.gridDivisions
                            height: timelineTrack.height
                            color: index % 2 === 0 ? root.colorGridLine1 : root.colorGridLine2
                            radius: timelineTrack.radius
                            z: 2
                        }
                    }
                }

                // Data points on timeline
                Repeater {
                    model: root.modelData
                    Rectangle {
                        visible: modelData && modelData.timestamp
                        x: timelineArea.timeToPosition(new Date(modelData.timestamp || 0)) - width/2
                        y: -4
                        width: 6
                        height: 16
                        radius: 3
                        z: -1
                        color: root.currentTimeIndex === index ? root.colorBorder : root.colorActive
                    }
                }

                // Time slider
                Rectangle {
                    id: timeSlider
                    x: {
                        var timeToUse = timelineArea.isDragging ? timelineArea.selectedTime : root.currentTime
                        var pos = timelineArea.timeToPosition(timeToUse) - width/2
                        return pos
                    }
                    y: -(root.timelineSliderSize - root.timelineTrackHeight) / 2
                    z: 3
                    width: root.timelineSliderSize
                    height: root.timelineSliderSize
                    radius: root.timelineSliderSize / 2
                    color: "#e0e0e0"
                    border.color: root.colorActive
                    border.width: 3

                    Rectangle {
                        anchors.centerIn: parent
                        width: root.timelineSliderInnerSize
                        height: root.timelineSliderInnerSize
                        radius: root.timelineSliderInnerSize / 2
                        color: root.colorActive
                    }

                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.top
                        anchors.bottomMargin: root.sliderTimeDisplayBottomMargin
                        width: Math.max(timeDisplayText.width + root.timeDisplayPadding, root.timeDisplayMinWidth)
                        height: root.timeDisplayHeight
                        color: root.background
                        border.color: root.colorActive
                        border.width: 2
                        radius: root.timeDisplayHeight / 2
                        z: 3

                        Text {
                            id: timeDisplayText
                            anchors.centerIn: parent
                            text: {
                                var displayTime = timelineArea.isDragging ? timelineArea.selectedTime : root.currentTime
                                return SystemDateTime.dateStringToLocalString(Qt.formatDateTime(displayTime, "yyyy-MM-dd hh:mm:ss"),"yyyy-MM-dd hh:mm:ss","MM-dd hh:mm:ss")
                            }
                            color: root.colorTitle
                            font.pixelSize: root.timeDisplayFontSize
                            font.bold: true
                        }
                    }

                    Connections {
                        target: root
                        function onCurrentTimeIndexChanged() {
                            if (!timelineArea.isDragging && root.modelData.length > 0 && root.currentTimeIndex < root.modelData.length) {
                                var dataPoint = root.modelData[root.currentTimeIndex]
                                if (dataPoint && dataPoint.timestamp) {
                                    root.currentTime = new Date(dataPoint.timestamp)
                                }
                            }
                        }
                    }
                }
            }

            // Time labels with tick marks
            Item {
                anchors.top: timelineTrack.bottom
                anchors.topMargin: root.timelineLabelTopMargin
                anchors.left: parent.left
                anchors.leftMargin: root.timelineLeftMargin
                width: timelineArea.timelineWidth
                height: root.timeLabelHeight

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
                            anchors.topMargin: root.timelineLabelBottomMargin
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
                                text: {
                                    var timeRatio = index / 4.0
                                    var labelTime = new Date(timelineArea.startTime.getTime() +
                                                             (timeRatio * timelineArea.totalTimeRange))
                                    return SystemDateTime.dateStringToLocalString(Qt.formatDateTime(labelTime, "yyyy-MM-dd hh:mm:ss"),"yyyy-MM-dd hh:mm:ss","MM-dd hh:mm:ss")
                                }
                                color: "#ffffff"
                                font.pixelSize: root.timeLabelFontSize
                                font.bold: true
                            }
                        }
                    }
                }
            }
        }
    }

    // Data connection
    Connections {
        target: dsDB
        function onTabularTrendsChanged(value) {
          //  console.log("=== QML Data Received ===")
          //  console.log("Value exists:", !!value)

            if(tabularTrendsStatus){
                if (value) {
                    if (value.model) {
                      //  console.log("Model exists with length:", value.model.length)
                    }
                    if (value.startTimeLine) {
                        root.startTime = value.startTimeLine
                    }
                    if (value.endTimeLine) {
                        root.endTime = value.endTimeLine
                    }
                }

                Qt.callLater(function() {
                    root.handleModelUpdate(value)
                })
            }


        }
    }

    Component.onCompleted: {
        // Component initialization
    }
}

