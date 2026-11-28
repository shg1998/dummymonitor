import Bedside.Io.Extra 1.15
import Bedside.Io.Qml 1.15

import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15

import "qrc:/Virtualkeyboard/"
import "qrc:/qml/datamodel"
import "qrc:/qml/extra"
import "qrc:/qml/layout"
import "qrc:/qml/models"
import "qrc:/qml/models/parameters"
import "qrc:/qml/models/alarm"
import "qrc:/qml/style"
import "qrc:/qml/views"
import "qrc:/setting"

ApplicationWindow {
    id: window
    flags: Qt.FramelessWindowHint
    visibility: Window.FullScreen
    visible: true
    color: "transparent"//Colors.theme.background

    signal powerButtonClicked()

    // startup diagnostics (BEDUI_CENSUS / BEDUI_SAMPLE, see startupobjects.h): called by QPageView when all pages are
    // built; prints how many QML objects each part of the UI created (OBJECTS lines in the journal)
    signal censusRequested()
    function runStartupCensus() {
        dsDevice.startupCensus("header", [headerID])
        startupPageView.censusPages()
        dsDevice.startupCensus("menu", [menuLoader.item])
        censusRequested()           // the dock and the settings singletons report themselves (QDockView.runCensus)
        dsDevice.startupCensus("everything reachable from the window", [window])
        dsDevice.startupImages("header", [headerID])
        dsDevice.startupImages("menu", [menuLoader.item])
        dsDevice.startupImages("everything reachable from the window", [window])
    }

    property int languageUpdateTrigger: 0


    property bool headerReady: false
    property bool footerReady: false
    property bool pagesReady: false
    property bool menuReady: false
    property bool keyboardReady: false

    // The UI is built, laid out and fed with the first data while it is invisible: header, pages, footer and the
    // overlay have opacity 0 until this is true (set when the startup cover is revealed). The window itself is
    // transparent, so what the user sees until then is the splash of BedUIS, a separate process that keeps moving
    // while this one is busy. Then the finished UI fades in (and dsDevice.uiRevealed() lets BedUIS end its splash).
    property bool uiRevealed: false
    // No Behavior on the opacity bound to uiOpacity (header, page, footer...): the UI is switched on in one step. After the
    // reveal the main thread is busy for seconds (the setting pages are built), an animation would stop half way and leave
    // the UI faded until that is done.
    readonly property real uiOpacity: uiRevealed ? 1 : 0

    // When the finished UI is shown (BEDUI_REVEAL=0|1|2, main.cpp; 1 is the default):
    //   0  after the data has arrived and the layout is quiet (the old behaviour, about 2 s after the dock)
    //   1  as soon as the dock is built; the replica handshake, `initialize` and the first data follow behind it
    //   2  right after the first frame, before the dock: the dock (about 3 s of work for the main thread) is built behind
    //      the shown UI, whose buttons appear when it is done
    // The startup cover keeps blocking touches until the data path is up (startupCover.opacity = 0, revealTimer): a
    // button used before `initialize` would talk to a replica that is not ready.
    readonly property int revealStage: startupRevealStage

    function revealUi(what) {
        if (uiRevealed)
            return
        dsDevice.startupMark(what)
        uiRevealed = true               // the finished UI is drawn from the next frame on
        revealMarkerPending = true
        revealMarkerFallback.start()
    }

    // BedUIS (the splash process) is told when the frame that shows the UI has been swapped, not when the UI is merely
    // switched on: a timer here waited behind the replica handshake for over a second
    property bool revealMarkerPending: false

    function writeRevealMarker() {
        if (!revealMarkerPending)
            return
        revealMarkerPending = false
        revealMarkerFallback.stop()
        dsDevice.uiRevealed()           // BedUIS ends its splash a moment later
    }

    Connections {
        target: window
        enabled: window.revealMarkerPending
        function onFrameSwapped() { window.writeRevealMarker() }
    }

    // ---- the setting singletons are built behind the shown dock ----
    // The dock is built with its buttons only (name and icon are fixed in MenuButtons, the setting of each button is
    // resolved later). The 18 setting singletons (the pages of the menus: about 13000 objects, 2.5 s of synchronous
    // work) are built after the frame that shows the dock, and only then does the replica connection start, so the
    // first data still arrives after every singleton and its Connections exist (as it always did).
    property var dockItem: null
    property bool settingsPending: false

    function buildSettings() {
        if (!settingsPending)
            return
        settingsPending = false
        settingsFallback.stop()
        // BedUIS is told first: this runs on the frame that shows the revealed UI, and the build below keeps the main
        // thread busy for seconds (the marker used to be written after it, which delayed the end of the splash by that)
        writeRevealMarker()
        if (dockItem && dockItem.resolveSettings)
            dockItem.resolveSettings()
        dsDevice.startupMark("settings built")
        dsDevice.qmlLoaded()            // starts the replica connection (main.cpp), idempotent
    }

    Connections {
        target: window
        enabled: window.settingsPending
        function onFrameSwapped() { window.buildSettings() }
    }

    Timer {
        id: settingsFallback            // the frame that shows the dock did not come: build the settings anyway
        interval: 600
        repeat: false
        onTriggered: window.buildSettings()
    }

    Timer {
        id: revealMarkerFallback        // no frame came: do not keep the splash up
        interval: 1500
        repeat: false
        onTriggered: window.writeRevealMarker()
    }

    // timing mark: when the window is really shown (the phase between "window completed" and "engine.load returned"
    // took 3.3 s in the measurements and is not explained yet)
    onVisibleChanged: dsDevice.startupMark("window visible: " + visible)


    Component.onCompleted: {

        dsDevice.startupMark("main.qml window completed")

        BaseSize.screen.width = screen.width
        BaseSize.screen.height = screen.height
        QDeviceProperty.currentPage = Enumerations.PAGE_NORMAL

        // سریع‌ترین بخش اول
        Qt.callLater(() => {
                         headerReady = true
                     })

        QDeviceProperty.alarmPauseIcon = "/alarm/alarm-pause"


    }


    QFontLoader {
        source: "qrc:/fonts/Ubuntu_Condensed.ttf"
    }

    QFontLoader {
        source: "qrc:/fonts/Anton_Regular.ttf"
    }
    QFontLoader {
        source: "qrc:/fonts/KalamehWeb_Regular.ttf"
    }
    // QDischarged (no patient admitted / patient discharged) and QStandby (after the Standby quick key) are full-screen
    // pages that are not needed most of the time, and each of them took a few hundred ms of the way to the reveal
    // (DropShadow, canvas, animations). They are created when they are first needed, and kept. Their own Connections
    // cannot see the event that makes them necessary (they do not exist yet), so the loader shows them as soon as
    // they are created.
    property bool dischargedNeeded: false
    property bool standbyNeeded: false

    Connections {
        target: dsPatient
        function onPatientSettingChanged(value) {
            if (value.id <= 0)
                window.dischargedNeeded = true
        }
        function onGetPatientSettingChanged(value) {
            if (value.id <= 0 || value.status === Enumerations.PATIENT_STATTUS_DISCHARG)
                window.dischargedNeeded = true
        }
    }

    Connections {
        // GeneralSetting (a singleton) is created with the dock, not before
        target: window.dockWanted ? GeneralSetting : null
        function onStandbyChanged() {
            if (GeneralSetting.standby)
                window.standbyNeeded = true
        }
    }

    Loader {
        z: 1
        active: window.dockWanted && window.dischargedNeeded
        opacity: window.uiOpacity
        sourceComponent: QDischarged {
            width: screen.width
            height: screen.height
        }
        onLoaded: item.showWithAnimation()
    }
    Loader {
        z: 1
        active: window.dockWanted && (window.standbyNeeded || GeneralSetting.standby)
        opacity: window.uiOpacity
        sourceComponent: QStandby {
            width: screen.width
            height: screen.height
        }
        onLoaded: {
            if (GeneralSetting.standby)
                item.showWithAnimation()
        }
    }


    QPageView {
        id: startupPageView
        // the other pages are built one at a time after the menu is built (the menu is what the user reaches for first)
        preloadOtherPages: menuLoader.status === Loader.Ready || menuLoader.status === Loader.Error
        opacity: window.uiOpacity
        Component.onCompleted: {
            footerReady = true
        }
    }

    Rectangle {
        id: startupCover
        parent: Overlay.overlay
        anchors.fill: parent
        z: 1000000
        // The cover is a transparent touch blocker. The UI itself is hidden (opacity 0, see uiRevealed) until it is
        // finished, so what the user sees while it is built is the splash of BedUIS, a separate process that keeps
        // animating while this one is busy (an animation in this process froze for seconds at a time).
        // BEDUI_OPAQUE_COVER=1 brings back the opaque QSplashView cover of this window instead.
        color: startupCoverTransparent ? "transparent" : "#0C0C10"
        opacity: 1
        visible: opacity > 0

        Behavior on opacity {
            enabled: !startupCoverTransparent       // the transparent cover has nothing to fade, and it must stop blocking touches at once
            NumberAnimation { duration: 250 }
        }

        MouseArea {
            anchors.fill: parent
            enabled: startupCover.visible
        }

        // Touches work as soon as `initialize` has arrived (the replica is ready for commands) and the page is in place.
        // The UI is shown long before (reveal stage), so waiting for the layout to be quiet (revealTimer, which now only
        // starts the menu) kept a visible UI that did not answer for another second or more.
        Timer {
            id: touchUnlockTimer
            interval: 100
            repeat: false
            onTriggered: {
                dsDevice.startupMark("startup cover removed (ready for touch)")
                startupCover.opacity = 0
                dsDevice.startupBoostEnd()
            }
        }

        // popups and toasts live in the overlay (this cover is a child of it): hidden as well until the UI is revealed
        Binding {
            target: startupCover.parent
            property: "opacity"
            value: window.uiOpacity
            when: startupCoverTransparent
        }

        Loader {
            anchors.fill: parent
            active: !startupCoverTransparent
            sourceComponent: QSplashView {
                statusText: startupCover.initializeSeen ? "Loading interface" : "Starting up"
            }
        }

        property bool initializeSeen: false


        function tryReveal() {
            if (!initializeSeen)
                return
            if (startupPageView.savedPageRestored) {
                revealTimer.restart()
                if (window.revealStage >= 1 && !touchUnlockTimer.running && startupCover.opacity > 0)
                    touchUnlockTimer.start()
            }
        }


        Timer {
            id: revealTimer
            interval: 300   // the layout (chart area, box heights) has been quiet this long; was 500
            repeat: false
            onTriggered: {
                revealFailsafe.stop()
                window.revealUi("startup cover reveal (ready)")     // no-op when the UI was shown early
                if (startupCover.opacity > 0) {
                    dsDevice.startupMark("startup cover removed (ready for touch)")
                    startupCover.opacity = 0
                }
                dsDevice.startupBoostEnd()
                dsDevice.startupMark("menu starts")
                // the menu is loaded now, not before: while the cover is up nobody can use it, and building it
                // before the reveal delayed the replica handshake and the reveal itself (the power dialog follows
                // when all pages are loaded)
                menuReady = true
            }
        }

        Connections {
            target: QDeviceProperty
            function onValueChanged(key, value) {
                if (startupCover.visible && revealTimer.running
                        && (key === "chartWidth" || key === "chartHeight" || key === "cellWidth"
                            || key === "countSignal" || key === "currentPage"
                            || key.indexOf("boxHeight") === 0))
                    revealTimer.restart()
            }
        }

        Timer {
            id: revealFailsafe
            // Safety net if `initialize` never comes. It starts when the dock is built (nothing can initialize
            // before that, and the dock is built after the first frame), not when the window is created.
            interval: 12000
            running: false
            repeat: false
            onTriggered: {
                window.revealUi("startup cover reveal (failsafe)")
                startupCover.opacity = 0
                dsDevice.startupBoostEnd()
                menuReady = true
            }
        }

        Connections {
            target: startupPageView
            function onSavedPageRestoredChanged() { startupCover.tryReveal() }
        }

        Connections {
            target: dsDevice
            function onInitialize() {
                startupCover.initializeSeen = true
                startupCover.tryReveal()
            }
        }
    }


    Loader {

        id: menuLoader

        active: menuReady
        asynchronous: true

        source: "qrc:/qml/views/QMenuView.qml"

        onLoaded: {

            dsDevice.startupMark("QMenuView loaded")

            if (!item)
                return

            item.width = Size.menu.width
            item.height = Size.menu.height

            item.parent = window.contentItem

            item.anchors.left = window.left
            item.anchors.bottom = window.bottom

            keyboardReady = true
        }
    }



    // ---- the window is shown first, the dock is built right after ----
    // The dock creates every setting singleton (about 6 s, synchronous). It is built after the first frame of the
    // window (header, Normal page, startup cover) has been swapped, so that frame is on the screen about 7 s earlier.
    // The replica connection is started when the dock is built (dsDevice.qmlLoaded -> main.cpp), so the first data of
    // the replica still arrives after every setting singleton and its Connections exist, as before.
    property bool dockWanted: false

    Timer {
        id: dockStartTimer
        interval: 10    // was 150: it let main.cpp close an early splash window, which no longer exists (the UI is hidden until the reveal)
        repeat: false
        onTriggered: {
            dsDevice.startupMark("dock build starts")
            dockWanted = true
        }
    }

    Timer {
        id: dockAfterRevealFallback    // the frame that shows the early revealed UI did not come: build the dock anyway
        interval: 1500
        repeat: false
        onTriggered: {
            if (!window.dockWanted && !dockStartTimer.running)
                dockStartTimer.start()
        }
    }

    Timer {
        id: dockStartFailsafe    // no frame at all (for example no display): build the dock anyway
        interval: 20000
        running: true
        repeat: false
        onTriggered: dockWanted = true
    }

    Connections {
        target: window
        enabled: !window.dockWanted && !dockStartTimer.running
        function onFrameSwapped() {
            if (window.revealStage >= 2 && !window.uiRevealed && startupPageView.savedPageRestored) {
                // the first frame is on the screen: show the UI (the page it opens on is in place); the frame that
                // shows it comes next, and the dock is built after that frame (or after the fallback timer)
                window.revealUi("startup reveal (before the dock)")
                dockAfterRevealFallback.start()
                return
            }
            dockStartTimer.start()
        }
    }

    Connections {
        target: globalKeyFilter
        function onF2Pressed() {
            showPowerDialog()
        }
    }

    // QPowerDialog is a whole Dialog (header shape, buttons) opened only by F2 or the power button, and it cost 0.8 s
    // of the startup. It is created after the startup cover is removed (menuReady), or at the first F2 / power button
    // if that comes earlier.
    Loader {
        id: powerDialogLoader
        // after all pages are loaded (creating it takes 0.8 s on the main thread: right after the reveal it froze the
        // UI that had just appeared), or at once when F2 / the power button asks for it
        active: startupPageView.pagesLoaded
        sourceComponent: QPowerDialog {}
    }
    function showPowerDialog() {
        powerDialogLoader.active = true
        if (powerDialogLoader.item)
            powerDialogLoader.item.open()
    }

    // Big message when NIBP start is refused because of low battery (voltage <= 10.36 V)
    Popup {
        id: lowBatteryNibpPopup
        parent: Overlay.overlay
        anchors.centerIn: Overlay.overlay
        width: Math.min(window.width * 0.8, 900)
        height: 280
        modal: true
        focus: true
        padding: 20
        closePolicy: Popup.CloseOnPressOutside | Popup.CloseOnEscape

        background: Rectangle {
            radius: 15
            color: Colors.theme.foreground
            border.color: "red"
            border.width: 5
        }

        contentItem: Column {
            spacing: 20
            QText {
                text: qsTr("LOW BATTERY") + mytrans.emptyString
                color: "red"
                font.pixelSize: 56
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }
            QText {
                text: qsTr("NIBP measurement is not possible because the battery is low.") + "\n"
                      + qsTr("Connect the charger.") + mytrans.emptyString
                font.pixelSize: 30
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }

        Timer {
            id: lowBatteryNibpTimer
            interval: 6000
            onTriggered: lowBatteryNibpPopup.close()
        }
        onOpened: lowBatteryNibpTimer.restart()
        onClosed: lowBatteryNibpTimer.stop()
    }

    // Automatic low battery shutdown: "the system shuts down in N seconds" until the user plugs the charger
    // (Peripheral cancels the countdown, shutDown = 0) or the device powers off (shutDown = -2).
    Popup {
        id: shutdownCountdownPopup
        property int seconds: 0
        // The number counts down on its own timer here. Peripheral's messages (one per second, they pass
        // Peripheral -> CU -> UI) only start it, cancel it, or shorten it, so a late message can't freeze the number.
        property double endMs: 0
        property bool counting: false
        parent: Overlay.overlay
        anchors.centerIn: Overlay.overlay
        width: Math.min(window.width * 0.8, 900)
        height: 320

        function sync(sec) {                                // sec: seconds left reported by Peripheral
            var newEnd = Date.now() + sec * 1000
            if (!counting || newEnd < endMs - 1500) {       // first message, or Peripheral cut the time (critical voltage)
                endMs = newEnd
                counting = true
            }
            tick()
            if (!opened)
                open()
        }
        function tick() {
            seconds = Math.max(1, Math.ceil((endMs - Date.now()) / 1000))   // stays at 1 until the shutdown message
        }
        function stopCounting() {
            counting = false
            countdownTimer.stop()
        }
        Timer {
            id: countdownTimer
            interval: 100
            repeat: true
            running: shutdownCountdownPopup.counting && shutdownCountdownPopup.opened
            onTriggered: shutdownCountdownPopup.tick()
        }
        modal: true
        focus: true
        padding: 20
        closePolicy: Popup.NoAutoClose              // can't be dismissed, only the charger cancels it

        background: Rectangle {
            radius: 15
            color: Colors.theme.foreground
            border.color: "red"
            border.width: 6
        }

        contentItem: Column {
            spacing: 15
            QText {
                text: qsTr("BATTERY EMPTY") + mytrans.emptyString
                color: "red"
                font.pixelSize: 52
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }
            QText {
                text: shutdownCountdownPopup.seconds > 0
                      ? qsTr("The system will shut down in") + mytrans.emptyString
                      : qsTr("Shutting down...") + mytrans.emptyString
                font.pixelSize: 30
                anchors.horizontalCenter: parent.horizontalCenter
            }
            QText {
                visible: shutdownCountdownPopup.seconds > 0
                text: shutdownCountdownPopup.seconds + " " + qsTr("s") + mytrans.emptyString
                color: "red"
                font.pixelSize: 80
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }
            QText {
                visible: shutdownCountdownPopup.seconds > 0
                text: qsTr("Connect the charger to cancel.") + mytrans.emptyString
                font.pixelSize: 24
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }
    }

    Connections {
        target: dsDevice
        function onStatusShutdownCountdownChanged(seconds) {
            if (seconds === 0) {                    // canceled (charger plugged / voltage recovered)
                shutdownCountdownPopup.stopCounting()
                shutdownCountdownPopup.close()
                return
            }
            if (seconds < 0) {                      // -2 : shutting down now
                shutdownCountdownPopup.stopCounting()
                shutdownCountdownPopup.seconds = 0
                if (!shutdownCountdownPopup.opened)
                    shutdownCountdownPopup.open()
                return
            }
            shutdownCountdownPopup.sync(seconds)
        }
    }

    Connections {
        target: dsNibp
        function onStartRejectedLowBattery() {
            if (lowBatteryNibpPopup.opened)
                lowBatteryNibpTimer.restart()
            else
                lowBatteryNibpPopup.open()
        }
    }


    Loader {
        active: keyboardReady
        asynchronous: true

        sourceComponent: KeyBoard {

            id: customkeyboard

            onKeyboardShowChanged: {

              //  if (dockLoader.item) {
                //    dockLoader.item.visible =
                            status !== KeyBoard.SHOW
              //  }

                dsDevice.keyboardState =
                        status === KeyBoard.SHOW
            }

            Connections {

                target: Colors

                function onThemeChanged() {
                    customkeyboard.reloadTheme()
                }
            }
        }
    }

    header: QHeaderView {
        id: headerID
        opacity: window.uiOpacity
        Item {
            id: alarmBOX
            height: Size.notificationView.height
            width: Size.notificationView.width
            anchors.top: parent.top
            anchors.topMargin: 8
            anchors.horizontalCenter: parent.horizontalCenter

            property QtObject setting
            Component.onCompleted: {
                alarmBOX.setting = AlarmList
            }

            QMouseArea {
                pressAndHoldInterval: Constants.interval.pressAndHold
                OpenMenu {
                    id: menu
                    longPressedMode: true
                    setting: alarmBOX.setting
                }
            }
            Row {
                anchors.fill: alarmBOX
                spacing: 4
              //  antialiasing: true

                QAlarmPauseView {
                    id: pauseicon
                    visible: false
                    width: parent.height + 4
                    height: parent.height + 4
                }
                Column {
                    width: parent.width / 1.8
                    height: parent.height
                    spacing: 4
                 //   antialiasing: true

                    AlarmItem {
                        id: box2ID
                    }
                    AlarmItem {
                        id: box4ID
                    }
                }
                Column {
                    width: parent.width / 1.8
                    height: parent.height
                    spacing: 5
                  //  antialiasing: true

                    AlarmItem {
                        id: box1ID
                    }
                    AlarmItem {
                        id: box3ID
                    }
                }

            }
        }
    }

    footer: Loader {

        active: true
        asynchronous: false

        opacity: window.uiOpacity

        visible: QDeviceProperty.dockState === Enumerations.DOCK_STATE_SHOW

        sourceComponent: QFooter {

            Item {
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 10

                width: parent.width
                height: parent.height

                Loader {
                    id: dockLoader

                    anchors.fill: parent

                    active: window.dockWanted
                    // Must stay synchronous: the dock creates every setting singleton, and their Connections have to
                    // exist before the replica delivers its first data (measured: an asynchronous dock made the
                    // startup 5 s slower and let the singletons be created after the replica data had arrived)
                    asynchronous: false

                    property int recreateKey: window.languageUpdateTrigger

                    source: "qrc:/qml/views/QDockView.qml"

                    onLoaded: {
                       // console.log("QDockView loaded")
                        // the page switch button is enabled when the pages are really built (was a fixed 30 s timer)
                        if (item)
                            item.pagesReady = Qt.binding(function() { return startupPageView.pagesLoaded })
                        // QDockView says `height: parent.height * 0.9`, but this loader (anchors.fill) resizes the item it
                        // loads to its own size once, when the item is created. Which of the two wins depended on
                        // timing: the dock used to be created while the window was still taking its size (the 0.9
                        // binding ran last, dock 97 px at 1080p), since it is created after the first frame the
                        // loader's size came last (dock 108 px, a taller button bar). Set the rule again after the load
                        // so it holds whenever the dock is created.
                        if (item)
                            item.height = Qt.binding(function() { return dockLoader.height * 0.9 })
                        dsDevice.startupMark("QDockView loaded")
                        // reveal stage 1 (main.cpp, BEDUI_REVEAL): the finished UI is shown now; the replica handshake,
                        // `initialize` and the first data follow behind it (the cover below keeps touches off)
                        if (window.revealStage >= 1)
                            window.revealUi("startup reveal (dock built)")
                        // The QML side is ready: `initialize` can be sent once the replica has its data. This starts
                        // the replica connection (main.cpp) and is idempotent, the dock is rebuilt on language change.
                        // the setting singletons are built after the frame that shows the dock (window.buildSettings),
                        // which then starts the replica connection
                        window.dockItem = item
                        window.settingsPending = true
                        settingsFallback.start()
                        if (startupCover.visible)
                            revealFailsafe.restart()
                        // menuReady (menu, then the other pages) is set when the data path is up, see revealTimer
                    }

                    onStatusChanged: {
                        // never leave the UI waiting for `initialize` if the dock cannot be loaded
                        if (status === Loader.Error) {
                            dsDevice.qmlLoaded()
                            if (startupCover.visible)
                                revealFailsafe.restart()
                        }
                    }

                    onRecreateKeyChanged: {

                      //  console.log("Recreating dock")

                        active = false

                        Qt.callLater(() => {
                                         active = true
                                     })
                    }
                }
            }
        }
    }


    Connections {
        target: dsAlarm
        function onBox1Changed() {

            if (dsAlarm.box1.length > 0) {
                if (dsAlarm.box1[Enumerations.ALARM_PARAM_LEVEL] !== -1) {
                    box1ID.level = dsAlarm.box1[Enumerations.ALARM_PARAM_LEVEL]
                    box1ID.alarmData = dsAlarm.box1
                    box1ID.ack = dsAlarm.box1[Enumerations.ALARM_PARAM_ACKNOWLEDGED]
                    box1ID.loop = dsAlarm.boxLoop[Enumerations.ALARM_BOX_1]
                    box1ID.state = QConst.STATE_SHOW
                } else {
                    box1ID.state = QConst.STATE_HIDE
                }
            } else {
                box1ID.state = QConst.STATE_HIDE
            }
        }
        function onBox2Changed() {
            if (dsAlarm.box2.length > 0) {
                if (dsAlarm.box2[Enumerations.ALARM_PARAM_LEVEL] !== -1) {
                    box2ID.level = dsAlarm.box2[Enumerations.ALARM_PARAM_LEVEL]
                    box2ID.alarmData = dsAlarm.box2
                    box2ID.ack = dsAlarm.box2[Enumerations.ALARM_PARAM_ACKNOWLEDGED]
                    box2ID.loop = dsAlarm.boxLoop[Enumerations.ALARM_BOX_2]
                    box2ID.state = QConst.STATE_SHOW
                } else {
                    box2ID.state = QConst.STATE_HIDE
                }
            } else {
                box2ID.state = QConst.STATE_HIDE
            }
        }
        function onBox3Changed() {
            if (dsAlarm.box3.length > 0) {
                if (dsAlarm.box3[Enumerations.ALARM_PARAM_LEVEL] !== -1) {
                    box3ID.level = dsAlarm.box3[Enumerations.ALARM_PARAM_LEVEL]
                    box3ID.alarmData = dsAlarm.box3
                    box3ID.ack = dsAlarm.box3[Enumerations.ALARM_PARAM_ACKNOWLEDGED]
                    box3ID.loop = dsAlarm.boxLoop[Enumerations.ALARM_BOX_3]
                    box3ID.state = QConst.STATE_SHOW
                } else {
                    box3ID.state = QConst.STATE_HIDE
                }
            } else {
                box3ID.state = QConst.STATE_HIDE
            }
        }
        function onBox4Changed() {
            if (dsAlarm.box4.length > 0) {
                if (dsAlarm.box4[Enumerations.ALARM_PARAM_LEVEL] !== -1) {
                    box4ID.level = dsAlarm.box4[Enumerations.ALARM_PARAM_LEVEL]
                    box4ID.alarmData = dsAlarm.box4
                    box4ID.ack = dsAlarm.box4[Enumerations.ALARM_PARAM_ACKNOWLEDGED]
                    box4ID.loop = dsAlarm.boxLoop[Enumerations.ALARM_BOX_4]
                    box4ID.state = QConst.STATE_SHOW
                } else {
                    box4ID.state = QConst.STATE_HIDE
                }
            } else {
                box4ID.state = QConst.STATE_HIDE
            }
        }

        function onPauseIconChanged(value){


            switch(value){
            case 0:
                pauseicon.visible = false
                pauseicon.name = ""
                QDeviceProperty.alarmPauseIcon = QDeviceProperty.alarmPauseIconSetting
                QDeviceProperty.alarmPauseName = QDeviceProperty.alarmPauseNameSetting

                break;
            case 1:
                pauseicon.visible = true
                pauseicon.name = "/alarm/alarm-pause"
                QDeviceProperty.alarmPauseIcon = "/alarm/alarm-pause"
                QDeviceProperty.alarmPauseName = "Alarm"
                break;
            case 2:
                pauseicon.visible = true
                pauseicon.name = "/alarm/alarm-off"
                QDeviceProperty.alarmPauseIcon ="/alarm/alarm-off"
                QDeviceProperty.alarmPauseName = "Alarm"
                break;
            case 3:
                pauseicon.visible = true
                pauseicon.name = "/alarm/audio-pause"
                QDeviceProperty.alarmPauseIcon = "/alarm/audio-pause"
                QDeviceProperty.alarmPauseName = "Audio"
                break;
            case 4:
                pauseicon.visible = true
                pauseicon.name = "/alarm/audio-off"
                QDeviceProperty.alarmPauseIcon = "/alarm/audio-off"
                QDeviceProperty.alarmPauseName = "Audio"
                break;
            default:
                QDeviceProperty.alarmPauseIcon = QDeviceProperty.alarmPauseIconSetting
                QDeviceProperty.alarmPauseName = QDeviceProperty.alarmPauseNameSetting
            }
        }
    }

    Connections {
        target: mytrans
        function onLanguageChanged() {
           // console.log("Language changed! Recreating dock...")
            languageUpdateTrigger++
        }
    }


    Connections {
        target: dsDevice
        function onInitialize(){

            dsDevice.startupMark("initialize signal")

            // به‌جای پرش اجباری به صفحه 0، همان صفحه فعلی (صفحه ذخیره‌شده) دوباره layout خود را ارسال می‌کند
            Qt.callLater(() => { startupPageView.refreshCurrentPage() })
        }
        function onOpenPowerDialog() {
                showPowerDialog()
            }
    }
}
