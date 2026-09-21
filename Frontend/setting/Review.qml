pragma Singleton

import QSetting 1.0
import QtQml.Models 2.1
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/setting/Review"

QtObject {
    objectName: "Review"
    property string name: qsTr("Review")+ mytrans.emptyString
    property string icon: "minitrends"
    property var tabs: [qsTr("Tab Trends")+ mytrans.emptyString,qsTr("Graph Trends")+ mytrans.emptyString
        ,qsTr("Events")+ mytrans.emptyString,qsTr("NIBP List")+ mytrans.emptyString,qsTr("Disclosure")+ mytrans.emptyString]
    property bool isOnInit: false
    property bool isRoleAdmin: false
    property int count: tabs.length
    property int currentTabIndex:2
    property var buttons
    property var model
    property bool _asynchronous: true

    property bool tabularTrendsStatus: false
    property bool graphicalTrendsStatus: false
    property bool eventListTrendsStatus: false

    property var initialize
    property var tabularTrends
    property var graphicalTrends
    property var eventsList
    property var disclosure
    property var nibpListTrends

    property int zoomIndex: 7

    // Cache strategy
    property var loaderCache: ({
        "tabular": false,
        "graphical": false,
        "events": false,
        "disclosure": false,
        "nibplist": false
    })

    // Tab switching management
    property int pendingTabIndex: -1
    property int currentActiveTab: -1
    property bool isTabSwitching: false
    property int lastTabSwitchTime: 0

    function init() {
      //  console.log("********* Review init - Smart Loading with Anti-Spam")
    }

    property var intervals: [
        {name: "3h", seconds: 10800},
        {name: "2h", seconds: 7200},
        {name: "1h", seconds: 3600},
        {name: "30min", seconds: 1800},
        {name: "15min", seconds: 900},
        {name: "10min", seconds: 600},
        {name: "5min", seconds: 300},
        {name: "1min", seconds: 60},
        {name: "30sec", seconds: 30},
        {name: "5sec", seconds: 5}
    ]

    property var zoom: [
        {name: "48h", seconds: 172800, cellTime: 28800, intervals: 360, display: "8h"},
        {name: "24h", seconds: 86400, cellTime: 14400, intervals: 180, display: "4h"},
        {name: "12h", seconds: 43200, cellTime: 7200, intervals: 120, display: "2h"},
        {name: "8h", seconds: 28800, cellTime: 3600, intervals: 60, display: "1h"},
        {name: "4h", seconds: 14400, cellTime: 1800, intervals: 30, display: "30min"},
        {name: "2h", seconds: 7200, cellTime: 1200, intervals: 20, display: "20min"},
        {name: "1h", seconds: 3600, cellTime: 600, intervals: 10, display: "10min"},
        {name: "30min", seconds: 1800, cellTime: 300, intervals: 5, display: "5min"},
    ]

    // Timer برای debounce کردن تغییرات سریع
    property Timer tabSwitchDebouncer: Timer {
        id: tabSwitchDebouncer
        interval: 200 // 200ms تاخیر
        repeat: false
        onTriggered: {
            if (pendingTabIndex !== -1) {
             //   console.log("⏱ Debounce completed, activating tab:", pendingTabIndex)
                performTabSwitch(pendingTabIndex)
            }
        }
    }

    buttons: VisualItemModel {
        Item {
            width: 400
            height: 70

            RowLayout {
                anchors.fill: parent
                spacing: 5

                QText {
                    id: _intervalsTxt
                    text: qsTr("interval")+ mytrans.emptyString
                    font.pixelSize: 24
                    Layout.alignment: Qt.AlignVCenter
                }

                ComboBox {
                    id: _intervals
                    Layout.alignment: Qt.AlignVCenter
                    Layout.preferredHeight: 40
                    position: ComboBox.Top
                    font.pixelSize: 30
                    model: intervals
                    textRole: "name"
                    currentIndex: 6

                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                        if (popup.visible) {
                            dsDevice.playeSound(3)
                        } else {
                            if (!selectionHappened) {
                                dsDevice.playeSound(3)
                            }
                            selectionHappened = false
                        }
                    }
                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3)
                      //  console.log("Interval changed to:", intervals[currentIndex].seconds, "seconds")

                        if (tabularTrendsLoader.status === Loader.Ready && tabularTrendsLoader.item) {
                            tabularTrendsLoader.item.requestDataUpdate("open")
                        }
                    }
                }

                QText {
                    id: _zoomTxt
                    text: qsTr("Zoom")+ mytrans.emptyString
                    font.pixelSize: 24
                    Layout.alignment: Qt.AlignVCenter
                }

                ComboBox {
                    id: _zoom
                    Layout.alignment: Qt.AlignVCenter
                    Layout.preferredHeight: 40
                    position: ComboBox.Top
                    font.pixelSize: 30
                    model: zoom
                    textRole: "name"
                    currentIndex: zoomIndex

                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                        if (popup.visible) {
                            dsDevice.playeSound(3)
                        } else {
                            if (!selectionHappened) {
                                dsDevice.playeSound(3)
                            }
                            selectionHappened = false
                        }
                    }
                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3)
                        zoomIndex = _zoom.currentIndex
                    }
                }

                Button {
                    id: previous
                    text: "<"
                    Layout.alignment: Qt.AlignVCenter
                    width: BaseSize.menu.footer.buttonWidth
                    height: BaseSize.menu.footer.buttonHeight
                    font.pixelSize: 23
                    opacity: visible ? 1 : 0
                    scale: visible ? 1 : 0

                    onClicked: {
                        dsDevice.playeSound(3)

                        if (graphicalTrendsLoader.status === Loader.Ready &&
                            graphicalTrendsLoader.item &&
                            graphicalTrendsLoader.item.selectedTimeIndex > 0) {

                            graphicalTrendsLoader.item.selectedTimeIndex--
                            graphicalTrendsLoader.item.currentTimeIndex = graphicalTrendsLoader.item.selectedTimeIndex
                            graphicalTrendsLoader.item.showSelectedLine = true
                            graphicalTrendsLoader.item.syncTimelineToDataArea()
                        }
                    }
                }

                Button {
                    id: next
                    text: ">"
                    Layout.alignment: Qt.AlignVCenter
                    width: BaseSize.menu.footer.buttonWidth
                    height: BaseSize.menu.footer.buttonHeight
                    font.pixelSize: 23
                    opacity: visible ? 1 : 0
                    scale: visible ? 1 : 0

                    onClicked: {
                        dsDevice.playeSound(3)

                        if (graphicalTrendsLoader.status === Loader.Ready &&
                            graphicalTrendsLoader.item &&
                            graphicalTrendsLoader.item.selectedTimeIndex < graphicalTrendsLoader.item.modelData.length - 1) {

                            graphicalTrendsLoader.item.selectedTimeIndex++
                            graphicalTrendsLoader.item.currentTimeIndex = graphicalTrendsLoader.item.selectedTimeIndex
                            graphicalTrendsLoader.item.showSelectedLine = true
                            graphicalTrendsLoader.item.syncTimelineToDataArea()
                        }
                    }
                }
            }
        }

        QWaitButton {
            id: nibpListRecordBtn
            width: Math.max(implicitWidth, BaseSize.menu.footer.buttonWidth * 1.5)
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            anchors.right: parent == null ? undefined : parent.right
            anchors.rightMargin: 30
            visible: false
            opacity: enabled ? 1 : 0.8
            defaultText: qsTr("NIBP List Record") + mytrans.emptyString

           
            onCheckedChanged: {
                if (checked) {
                    dsDevice.playeSound(3)
                    dsRecorder.emit_nibpListSetting()
                    printTimeout.restart()
                } else {
                    printTimeout.stop()
                }
            }

           
            Timer {
                id: printTimeout
                interval: 4000
                repeat: false
                onTriggered: nibpListRecordBtn.checked = false
            }
        }

    }

    tabularTrends: ObjectModel {
        Loader {
            id: tabularTrendsLoader
            active: false
            asynchronous: true
            width: ListView.view ? ListView.view.width : 0
            height: ListView.view ? ListView.view.height : 0
            sourceComponent: TabularTrends{}

            onStatusChanged: {
                if (status === Loader.Ready && item) {
                   // console.log("✓ TabularTrends loaded")
                    loaderCache.tabular = true
                    if (tabularTrendsStatus && currentActiveTab === 0) {
                        Qt.callLater(function() {
                            if (item) item.requestDataUpdate("open")
                        })
                    }
                } else if (status === Loader.Error) {
                    console.error("✗ TabularTrends failed to load")
                }
            }
        }
    }

    graphicalTrends: ObjectModel {
        Loader {
            id: graphicalTrendsLoader
            active: false
            asynchronous: true
            width: ListView.view ? ListView.view.width : 0
            height: ListView.view ? ListView.view.height : 0
            sourceComponent: GraphicalTrends{}

            onStatusChanged: {
                if (status === Loader.Ready && item) {
                 //   console.log("✓ GraphicalTrends loaded")
                    loaderCache.graphical = true
                    if (graphicalTrendsStatus && currentActiveTab === 1) {
                        Qt.callLater(function() {
                            if (item) item.requestDataUpdate("open")
                        })
                    }
                } else if (status === Loader.Error) {
                    console.error("✗ GraphicalTrends failed to load")
                }
            }
        }
    }

    eventsList: ObjectModel {
        Loader {
            id: eventsListLoader
            active: false
            asynchronous: true
            width: ListView.view ? ListView.view.width : 0
            height: ListView.view ? ListView.view.height : 0
            sourceComponent: EventsList{}

            onStatusChanged: {
                if (status === Loader.Ready && item) {
                  //  console.log("✓ EventsList loaded")
                    loaderCache.events = true
                    if (eventListTrendsStatus && currentActiveTab === 2) {
                        Qt.callLater(function() {
                            if (item) item.requestDataUpdate()
                        })
                    }
                } else if (status === Loader.Error) {
                    console.error("✗ EventsList failed to load")
                }
            }
        }
    }

    disclosure: ObjectModel {
        Loader {
            id: disclosureLoader
            active: false
            asynchronous: true
            width: ListView.view ? ListView.view.width : 0
            height: ListView.view ? ListView.view.height : 0
            sourceComponent: Disclosure{}

            onStatusChanged: {
                if (status === Loader.Ready && item) {
                  //  console.log("✓ Disclosure loaded")
                    loaderCache.disclosure = true
                    if (currentActiveTab === 4) {
                        Qt.callLater(function() {
                            if (item) item.requestDataUpdate()
                        })
                    }
                } else if (status === Loader.Error) {
                    console.error("✗ Disclosure failed to load")
                }
            }
        }
    }

    nibpListTrends: ObjectModel {
        Loader {
            id: nibpListLoader
            active: false
            asynchronous: true
            width: ListView.view ? ListView.view.width : 0
            height: ListView.view ? ListView.view.height : 0
            sourceComponent: NIBPList{}

            onStatusChanged: {
                if (status === Loader.Ready && item) {
                  //  console.log("✓ NIBPList loaded")
                    loaderCache.nibplist = true
                    if (currentActiveTab === 3) {
                        Qt.callLater(function() {
                            if (item) item.requestDataUpdate()
                        })
                    }
                } else if (status === Loader.Error) {
                    console.error("✗ NIBPList failed to load")
                }
            }
        }
    }

    model: VisualItemModel {
        TableModel {
            model: tabularTrends
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
            interactive: false
            ScrollIndicator.vertical: null
        }
        TableModel {
            model: graphicalTrends
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
            interactive: false
            ScrollIndicator.vertical: null
        }
        TableModel {
            model: eventsList
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
            interactive: false
            ScrollIndicator.vertical: null
        }
        TableModel {
            model: nibpListTrends
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
            interactive: false
            ScrollIndicator.vertical: null
        }
        TableModel {
            model: disclosure
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
            interactive: false
            ScrollIndicator.vertical: null
        }
    }

    function onInit() {
       // console.log("********* Review onInit - Smart Loading Started")
        currentActiveTab = -1
        pendingTabIndex = -1
        isTabSwitching = false
    }

    function onDestroy() {
       // console.log("********* Review onDestroy - Cleaning up")

        // متوقف کردن debounce timer
        tabSwitchDebouncer.stop()

        // غیرفعال کردن همه loaderها با تاخیر برای جلوگیری از crash
        Qt.callLater(function() {
            tabularTrendsLoader.active = false
            graphicalTrendsLoader.active = false
            eventsListLoader.active = false
            disclosureLoader.active = false
            nibpListLoader.active = false
        })

        tabularTrendsStatus = false
        graphicalTrendsStatus = false
        eventListTrendsStatus = false
        currentActiveTab = -1
        pendingTabIndex = -1
        isTabSwitching = false
    }

    // تابع اصلی برای switch کردن tab (بدون debounce)
    function performTabSwitch(tabIndex) {
        // جلوگیری از switch به tab فعلی
        if (tabIndex === currentActiveTab && loaderCache[getLoaderKey(tabIndex)]) {
          //  console.log("⊘ Tab already active:", tabIndex)
            isTabSwitching = false
            return
        }

      // console.log("→ Performing tab switch to:", tabs[tabIndex])
        isTabSwitching = true
        currentActiveTab = tabIndex

        // ریست کردن همه statusها
        tabularTrendsStatus = false
        graphicalTrendsStatus = false
        eventListTrendsStatus = false

        // مخفی کردن همه UI controlها اول
        _intervals.visible = false
        _intervalsTxt.visible = false
        _zoomTxt.visible = false
        _zoom.visible = false
        previous.visible = false
        next.visible = false
        nibpListRecordBtn.visible = false

        switch (tabIndex) {
            case 0: // Tabular Trends
                tabularTrendsStatus = true

                // اگر قبلا لود شده، فقط نمایش بده
                if (loaderCache.tabular && tabularTrendsLoader.status === Loader.Ready) {
                  //  console.log("↻ Reusing cached TabularTrends")
                    if (tabularTrendsLoader.item) {
                        tabularTrendsLoader.item.visible = true
                        tabularTrendsLoader.item.requestDataUpdate("open")
                    }
                } else {
                    tabularTrendsLoader.active = true
                }

            _intervals.visible = true
            _intervalsTxt.visible = true

                // غیرفعال کردن بقیه با تاخیر
                Qt.callLater(function() {
                    if (currentActiveTab === 0) {
                        graphicalTrendsLoader.active = false
                        eventsListLoader.active = false
                        disclosureLoader.active = false
                        nibpListLoader.active = false
                    }
                })
                break

            case 1: // Graphical Trends
                graphicalTrendsStatus = true

                if (loaderCache.graphical && graphicalTrendsLoader.status === Loader.Ready) {
                  //  console.log("↻ Reusing cached GraphicalTrends")
                    if (graphicalTrendsLoader.item) {
                        graphicalTrendsLoader.item.visible = true
                        graphicalTrendsLoader.item.requestDataUpdate("open")
                    }
                } else {
                    graphicalTrendsLoader.active = true
                }

                _zoomTxt.visible = true
                _zoom.visible = true
                previous.visible = true
                next.visible = true

                Qt.callLater(function() {
                    if (currentActiveTab === 1) {
                        tabularTrendsLoader.active = false
                        eventsListLoader.active = false
                        disclosureLoader.active = false
                        nibpListLoader.active = false
                    }
                })
                break

            case 2: // Events
                eventListTrendsStatus = true

                if (loaderCache.events && eventsListLoader.status === Loader.Ready) {
                  //  console.log("↻ Reusing cached EventsList")
                    if (eventsListLoader.item) {
                        eventsListLoader.item.visible = true
                        eventsListLoader.item.requestDataUpdate()
                    }
                } else {
                    eventsListLoader.active = true
                }

                Qt.callLater(function() {
                    if (currentActiveTab === 2) {
                        tabularTrendsLoader.active = false
                        graphicalTrendsLoader.active = false
                        disclosureLoader.active = false
                        nibpListLoader.active = false
                    }
                })
                break

            case 3: // NIBP List
                nibpListRecordBtn.visible = true

                if (loaderCache.nibplist && nibpListLoader.status === Loader.Ready) {
                  //  console.log("↻ Reusing cached NIBPList")
                    if (nibpListLoader.item) {
                        nibpListLoader.item.visible = true
                        nibpListLoader.item.requestDataUpdate()
                    }
                } else {
                    nibpListLoader.active = true
                }

                Qt.callLater(function() {
                    if (currentActiveTab === 3) {
                        tabularTrendsLoader.active = false
                        graphicalTrendsLoader.active = false
                        eventsListLoader.active = false
                        disclosureLoader.active = false
                    }
                })
                break

            case 4: // Full Disclosure
                if (loaderCache.disclosure && disclosureLoader.status === Loader.Ready) {
                 //   console.log("↻ Reusing cached Disclosure")
                    if (disclosureLoader.item) {
                        disclosureLoader.item.visible = true
                        disclosureLoader.item.requestDataUpdate()
                    }
                } else {
                    disclosureLoader.active = true
                }

                Qt.callLater(function() {
                    if (currentActiveTab === 4) {
                        tabularTrendsLoader.active = false
                        graphicalTrendsLoader.active = false
                        eventsListLoader.active = false
                        nibpListLoader.active = false
                    }
                })
                break
        }

        isTabSwitching = false
        lastTabSwitchTime = Date.now()
      //  console.log("✓ Tab switch completed")
    }

    function getLoaderKey(tabIndex) {
        switch(tabIndex) {
            case 0: return "tabular"
            case 1: return "graphical"
            case 2: return "events"
            case 3: return "nibplist"
            case 4: return "disclosure"
            default: return ""
        }
    }

    // تابع با debounce برای tab switching
    function scheduleTabSwitch(tabIndex) {
        var now = Date.now()
        var timeSinceLastSwitch = now - lastTabSwitchTime

       // console.log("⏳ Tab switch requested:", tabs[tabIndex], "- Time since last:", timeSinceLastSwitch + "ms")

        // اگر خیلی سریع switch میکنه (کمتر از 150ms)
        if (timeSinceLastSwitch < 150 && isTabSwitching) {
          //  console.log("⚠ Too fast! Debouncing...")
            pendingTabIndex = tabIndex
            tabSwitchDebouncer.restart()
            return
        }

        // اگر در حال switch هستیم، pending کن
        if (isTabSwitching) {
          //  console.log("⏸ Already switching, queuing...")
            pendingTabIndex = tabIndex
            tabSwitchDebouncer.restart()
            return
        }

        // اگر debounce timer فعال بود، ریست کن
        if (tabSwitchDebouncer.running) {
            tabSwitchDebouncer.stop()
        }

        pendingTabIndex = tabIndex
        tabSwitchDebouncer.start()
    }

    function tabChangeCallback() {
//        console.log("═══════════════════════════════════════")
//        console.log("Tab Change Event - Current:", GeneralSetting.menu.currentTab)
//        console.log("Menu Name:", GeneralSetting.menu.name)
//        console.log("Menu Opened:", GeneralSetting.menu.opened)

        if (GeneralSetting.menu.name === name && GeneralSetting.menu.opened) {
            if (!isOnInit) {
                onInit()
            }
            isOnInit = true

            var currentTabIndex = tabs.indexOf(GeneralSetting.menu.currentTab)
            if (currentTabIndex !== -1) {
                scheduleTabSwitch(currentTabIndex)
            }
        }
        else if (isOnInit) {
            isOnInit = false
            onDestroy()
        }

       // console.log("═══════════════════════════════════════")
    }

    Component.onCompleted: {
        Qt.callLater(function() {
            GeneralSetting.menu.currentTabChanged.connect(tabChangeCallback)
//            console.log("✓ Review initialized with Anti-Spam protection")
//            console.log("  - Debounce delay: 200ms")
//            console.log("  - Min switch interval: 150ms")
        })
    }

    initialize: Item {
        Connections {
            target: dsDevice
            function onInitialize() {
                Qt.callLater(init)
              //  console.log("✓ Review Initialize from dsDevice")
            }
        }
    }
}
