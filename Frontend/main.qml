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

    property int languageUpdateTrigger: 0


    property bool headerReady: false
    property bool footerReady: false
    property bool pagesReady: false
    property bool menuReady: false
    property bool keyboardReady: false


    Component.onCompleted: {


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
    QDischarged{
        width: screen.width
        height: screen.height
    }


    QPageView {
        id: startupPageView
        Component.onCompleted: {
            footerReady = true
        }
    }

    Rectangle {
        id: startupCover
        parent: Overlay.overlay
        anchors.fill: parent
        z: 1000000
        color: "#0C0C10"   
        opacity: 1
        visible: opacity > 0

        Behavior on opacity {
            NumberAnimation { duration: 250 }
        }

        MouseArea {
            anchors.fill: parent
            enabled: startupCover.visible
        }

        QSplashView {
            anchors.fill: parent
            statusText: startupCover.initializeSeen ? "Loading interface" : "Starting up"
        }

        property bool initializeSeen: false

       
        function tryReveal() {
            if (!initializeSeen)
                return
            if (startupPageView.pagesLoaded
                    || startupPageView.savedPageAtStart === Enumerations.PAGE_NORMAL)
                revealTimer.restart()
        }

      
        Timer {
            id: revealTimer
            interval: 500
            repeat: false
            onTriggered: startupCover.opacity = 0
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
            interval: 12000
            running: true
            repeat: false
            onTriggered: startupCover.opacity = 0
        }

        Connections {
            target: startupPageView
            function onPagesLoadedChanged() { startupCover.tryReveal() }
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



    Connections {
        target: globalKeyFilter
        function onF2Pressed() {
            powerOptionsPopup.open()
        }
    }

    QPowerDialog{id: powerOptionsPopup}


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

                    active: true
                    asynchronous: false

                    property int recreateKey: window.languageUpdateTrigger

                    source: "qrc:/qml/views/QDockView.qml"

                    onLoaded: {
                       // console.log("QDockView loaded")
                        menuReady = true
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
                    box1ID.text = box1ID.format(
                                dsAlarm.box1[Enumerations.ALARM_PARAM_SITUATION],
                                dsAlarm.box1[Enumerations.ALARM_PARAM_LIM_HIGH],
                                dsAlarm.box1[Enumerations.ALARM_PARAM_LIM_LOW],
                                dsAlarm.box1[Enumerations.ALARM_PARAM_TEXT])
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
                    box2ID.text = box2ID.format(
                                dsAlarm.box2[Enumerations.ALARM_PARAM_SITUATION],
                                dsAlarm.box2[Enumerations.ALARM_PARAM_LIM_HIGH],
                                dsAlarm.box2[Enumerations.ALARM_PARAM_LIM_LOW],
                                dsAlarm.box2[Enumerations.ALARM_PARAM_TEXT])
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
                    box3ID.text = box3ID.format(
                                dsAlarm.box3[Enumerations.ALARM_PARAM_SITUATION],
                                dsAlarm.box3[Enumerations.ALARM_PARAM_LIM_HIGH],
                                dsAlarm.box3[Enumerations.ALARM_PARAM_LIM_LOW],
                                dsAlarm.box3[Enumerations.ALARM_PARAM_TEXT])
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
                    box4ID.text = box4ID.format(
                                dsAlarm.box4[Enumerations.ALARM_PARAM_SITUATION],
                                dsAlarm.box4[Enumerations.ALARM_PARAM_LIM_HIGH],
                                dsAlarm.box4[Enumerations.ALARM_PARAM_LIM_LOW],
                                dsAlarm.box4[Enumerations.ALARM_PARAM_TEXT])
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


            Qt.callLater(() => {  QDeviceProperty.currentPage = 1})
            Qt.callLater(() => { QDeviceProperty.currentPage = 0})
        }
        function onOpenPowerDialog() {
                powerOptionsPopup.open()
            }
    }
}
