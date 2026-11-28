import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/style"
import "qrc:/qml/extra"
import "qrc:/qml/layout"
import "qrc:/qml/models"
import "qrc:/setting"
import "qrc:/qml/pages/menu"

Pane {

    id: root

    property int layout: Enumerations.LAYOUT_CENTER
    property int radius: 15

    enabled: true

    implicitWidth: Size.menu.width
    implicitHeight: Size.menu.height

    width: Size.menu.width
    height: Size.menu.height

    padding: 5

    //antialiasing: true

    scale: 1
    z: 10

    // =====================================
    // POSITIONING
    // =====================================

    x: {

        if (!parent)
            return 0

        if (layout === Enumerations.LAYOUT_CENTER)
            return parent.width * 0.22

        if (layout === Enumerations.LAYOUT_LEFT)
            return parent.width * 0.05

        return 0
    }

    property real openedY: parent
                                 ? parent.height - height - 5
                                 : 0

    property real closedY: parent
                                 ? parent.height + 110
                                 : 2000

    // =====================================
    // INITIAL STATE
    // =====================================

    Component.onCompleted: {

        Qt.callLater(function() {
            root.state = QDeviceProperty.menuState
        })
    }

    Connections {

        target: QDeviceProperty

        function onMenuStateChanged() {

            Qt.callLater(function() {
                root.state = QDeviceProperty.menuState
            })
        }
    }

    // =====================================
    // STATES
    // =====================================

    states: [

        State {

            name: QConst.MENU_STATE_OPEN

            PropertyChanges {
                target: root

                y: root.openedY
                opacity: 1
                scale: 1
            }
        },

        State {

            name: QConst.MENU_STATE_CLOSE

            PropertyChanges {
                target: root

                y: root.closedY
                opacity: 0
                scale: 0.9
            }
        }
    ]

    // =====================================
    // TRANSITIONS
    // =====================================

    Transition {

        from: QConst.MENU_STATE_CLOSE
        to: QConst.MENU_STATE_OPEN

        ParallelAnimation {

            NumberAnimation {
                properties: "y"
                duration: 300
                easing.type: Easing.OutCubic
            }

            NumberAnimation {
                properties: "opacity"
                duration: 250
                easing.type: Easing.InOutQuad
            }

            NumberAnimation {
                properties: "scale"
                duration: 350
                easing.type: Easing.OutBack
            }
        }
    }

    Transition {

        from: QConst.MENU_STATE_OPEN
        to: QConst.MENU_STATE_CLOSE

        ParallelAnimation {

            NumberAnimation {
                properties: "y"
                duration: 600
                easing.type: Easing.InOutCubic
            }

            NumberAnimation {
                properties: "opacity"
                duration: 450
                easing.type: Easing.InOutQuad
            }

            NumberAnimation {
                properties: "scale"
                duration: 500
                easing.type: Easing.InOutCubic
            }
        }
    }

    // =====================================
    // BEHAVIORS
    // =====================================

    Behavior on y {
        NumberAnimation {
            duration: 600
            easing.type: Easing.InOutCubic
        }
    }

    Behavior on opacity {
        NumberAnimation {
            duration: 350
            easing.type: Easing.InOutQuad
        }
    }

    Behavior on scale {
        NumberAnimation {
            duration: 450
            easing.type: Easing.OutBack
        }
    }

    // =====================================
    // STATE CALLBACK
    // =====================================

    onStateChanged: {

        switch (state) {

        case QConst.MENU_STATE_OPEN:
            dsDevice.isMenuOpen = true
            break

        case QConst.MENU_STATE_CLOSE:
            dsDevice.isMenuOpen = false
            break
        }
    }

    // =====================================
    // CONTENT
    // =====================================

    QGridLayout {

        anchors.fill: parent
        anchors.margins: 0

        rows: 100
        columns: 1

        columnSpacing: 0

        // =====================================
        // HEADER
        // =====================================

        BodyLayout {

            Layout.rowSpan: 13

            color: GeneralSetting.menu.isMainMenu
                   ? "transparent"
                   : Colors.theme.surface

            radius: 15

            RShape {

                id: titleBox

                visible: !GeneralSetting.menu.isMainMenu

                // 15% of the header, wider only when the menu name does not fit
                width: Math.max(parent.width * 0.15, titleText.implicitWidth + 30)
                height: parent.height * 0.5

                anchors.left: parent.left
                anchors.leftMargin: 30

                brRadius: 10
                blRadius: 10

                color: Colors.theme.foreground

                QText {

                    id: titleText

                    color: Colors.theme.primary

                    font.pixelSize: 28

                    text: GeneralSetting.menu.name

                    anchors.horizontalCenter:
                        parent.horizontalCenter
                }
            }

            Item {

                id: tabContainer

                width: containerWidth
                height: parent.height * 0.8

                // centered (+35) as before; moved right / narrowed only when a long tab list would
                // run over the menu title or the close button (e.g. Alarm Setup)
                readonly property real minX: titleBox.x + titleBox.width + 10
                readonly property real maxRight: closebtn.x - 10
                readonly property real centeredX: (parent.width - width) / 2 + 35

                x: Math.max(minX, Math.min(centeredX, maxRight - width))

                anchors{
                    verticalCenter:parent.verticalCenter
                }
                visible:
                    !GeneralSetting.menu.isMainMenu
                    && GeneralSetting.menu.showTab

                enabled:
                    !GeneralSetting.menu.isMainMenu

                readonly property int tabCount:
                    GeneralSetting.menu.tabs.length

                // با ۵ تب (مثل Review: Tab/Graph Trends, Events, NIBP List, Disclosure) عرض ۱۵۰ باعث
                // سرریز و نیاز به اسکرول افقی می‌شد؛ فقط برای منوهای شلوغ (۵ تب یا بیشتر) کف عرض کمتر می‌شود -
                // منوهای دیگر (کمتر از ۵ تب) دقیقا همان ۱۵۰ قبلی را دارند.
                readonly property int minTabWidth: tabCount >= 5 ? 100 : 150

                readonly property int tabSpacing: 5

                readonly property real maxContainerWidth:
                    Math.min(parent.width * 0.9 - ((parent.width * 0.9) / tabCount),
                             maxRight - minX)

                readonly property int calculatedTabWidth: {

                    var availableWidth =
                            parent.width * 0.8

                    var tabWidth =
                            (availableWidth
                             - (tabSpacing * (tabCount - 1)))
                            / tabCount

                    var totalWidth =
                            (tabWidth * tabCount)
                            + (tabSpacing * (tabCount - 1))
                            + 10

                    if (totalWidth > maxContainerWidth) {

                        tabWidth =
                                (maxContainerWidth
                                 - (tabSpacing * (tabCount - 1))
                                 - 10)
                                / tabCount
                    }

                    return Math.max(
                                Math.floor(tabWidth),
                                minTabWidth)
                }

                readonly property int containerWidth: {

                    var totalTabsWidth =
                            calculatedTabWidth * tabCount

                    var totalSpacingWidth =
                            tabSpacing * (tabCount - 1)

                    var totalWidth =
                            totalTabsWidth
                            + totalSpacingWidth
                            + 10

                    return Math.min(
                                totalWidth,
                                maxContainerWidth)
                }

                QTabBar {

                    id: tabbar

                    width: parent.width
                    height: parent.height

                    tabNames: GeneralSetting.menu.tabs

                    enabled:
                        !GeneralSetting.menu.isMainMenu

                    visible:
                        !GeneralSetting.menu.isMainMenu
                        && GeneralSetting.menu.showTab

                    currentTabIndex:
                        GeneralSetting.menu.currentTabIndex

                    clip: true

                    contentItem: Flickable {

                        id: flickable

                        contentWidth: tabRow.width
                        contentHeight: height

                        boundsBehavior:
                            Flickable.StopAtBounds

                        flickableDirection:
                            Flickable.HorizontalFlick

                        clip: true

                        Row {

                            id: tabRow

                            height: parent.height

                            spacing: tabContainer.tabSpacing
                            padding: 5

                            Repeater {

                                model: tabbar.tabNames

                                TabButton {

                                    text: modelData

                                    height:
                                        tabRow.height
                                        - tabRow.padding * 2

                                    width:
                                        tabContainer.calculatedTabWidth

                                    font.pixelSize: 24

                                    checked:
                                        index === tabbar.currentIndex

                                    onCheckedChanged: {

                                        if (checked) {

                                            tabbar.currentIndex = index

                                            GeneralSetting.menu.currentTabIndex = index

                                            GeneralSetting.menu.currentTab = text
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            QIconButton {

                id: closebtn

                pressedColor: "Red"

                icon.name: "close"

                anchors.right: parent.right
                anchors.rightMargin: 10

                anchors.top: parent.top
                anchors.topMargin: 10

                width: parent.height * 0.85
                height: parent.height * 0.98

                defaultColor:
                    !GeneralSetting.menu.isMainMenu
                    ? Colors.theme.foreground
                    : Colors.theme.background

                anchors.verticalCenter:
                    parent.verticalCenter

                onClicked: {

                    dsDevice.playeSound(3)

                    QDeviceProperty.menuState =
                            QConst.MENU_STATE_CLOSE

                    GeneralSetting.menu.opened = false
                    GeneralSetting.menu.name = ""
                    GeneralSetting.menu.currentTabIndex = -1
                }
            }
        }

        // =====================================
        // BODY
        // =====================================

        BodyLayout {

            Layout.rowSpan:
                !GeneralSetting.menu.isMainMenu
                ? 74
                : 68


            color: "transparent"

            radius: 15

            QSettingView {

                anchors.fill: parent

                currentIndex: tabbar.currentIndex

                anchors.topMargin: -3
            }

            QTabView {

                enabled:
                    !GeneralSetting.menu.isMainMenu

                visible:
                    !GeneralSetting.menu.isMainMenu

                currentIndex: tabbar.currentIndex
            }

            SwipeView {

                id: menusiwpeview

                clip: true

                enabled:
                    GeneralSetting.menu.isMainMenu

                visible:
                    GeneralSetting.menu.isMainMenu

                anchors.fill: parent

                Loader {
                  //  active: SwipeView.isCurrentItem
                    asynchronous: true
                    sourceComponent: PageLayout { PageOne {} }
                }

                Loader {
                   // active: SwipeView.isCurrentItem
                    asynchronous: true
                    sourceComponent: PageLayout { PageTwo {} }
                }
            }

            Component.onCompleted: {

                BaseSize.menu.view.width = width
                BaseSize.menu.view.height = height
            }
        }

        // =====================================
        // PAGINATION
        // =====================================

        BodyLayout {

            visible: GeneralSetting.menu.isMainMenu
            enabled: GeneralSetting.menu.isMainMenu

            Layout.rowSpan: 5

            color: "transparent"

            radius: 15

            PageIndicator {

                id: indicator

                //antialiasing: true

                count: menusiwpeview.count
                currentIndex: menusiwpeview.currentIndex

                anchors.horizontalCenter:
                    parent.horizontalCenter

                enabled:
                    GeneralSetting.menu.isMainMenu

                visible:
                    GeneralSetting.menu.isMainMenu
            }
        }

        // =====================================
        // FOOTER
        // =====================================

        BodyLayout {

            Layout.rowSpan: 12

            color:
                Qt.lighter(
                    Colors.theme.action,
                    1.05)

            radius: 15

            QMenuFooter {
                id: menufooter
                children: GeneralSetting.menu.buttons
            }
        }
    }

    // =====================================
    // BACKGROUND
    // =====================================

    background: Rectangle {

        color: Colors.theme.foreground

        anchors.fill: parent

        radius: parent.radius
    }
}
