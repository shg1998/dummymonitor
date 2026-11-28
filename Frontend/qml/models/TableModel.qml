import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"

ListView {
    id: tableView
    model: []
    z: 1
    spacing: 20
    //antialiasing: true
    smooth: true
    leftMargin: 15
    rightMargin: 5
    topMargin: 20
    orientation: Qt.Vertical
    layoutDirection: Qt.LeftToRight
    snapMode: ListView.SnapToItem
    clip: true
    headerPositioning: ListView.OverlayHeader

    // Performance optimization
    cacheBuffer: count > 100 ? 500 : 1000
    reuseItems: true
    pixelAligned: true

    // Smooth scrolling
    maximumFlickVelocity: 2500
    flickDeceleration: 1500

    // اگه می‌خوای performance بیشتر
    property bool enableLazyLoading: count > 50

    ScrollIndicator.vertical: ScrollIndicator {
        active: true
    }

    property var headers: []
    property bool visibleHeader: true
    property int headerSpace: width / 4
    property bool light: false

    // The overlay header's height follows the view height, but the content keeps the position it got
    // for the old (e.g. zero) height, so after the menu lays the table out the first row sits under the
    // header until the list is dragged. Go back to the beginning once the size / visibility has settled.
    Timer {
        id: toBeginningTimer
        interval: 0
        repeat: false
        onTriggered: {
            if (tableView.visible && !tableView.moving && !tableView.dragging)
                tableView.positionViewAtBeginning()
        }
    }
    onHeightChanged: toBeginningTimer.restart()
    onVisibleChanged: {
        if (visible)
            toBeginningTimer.restart()
    }

    header: Rectangle {
        visible: tableView.visibleHeader
        id: headerItem
        width: parent.width
        height: visible ? tableView.height * 0.08 : 0
        z: 2
        //antialiasing: true
        color: Colors.theme.foreground
        radius: 5
        anchors.horizontalCenter: parent.horizontalCenter

        // Cache header
        layer.enabled: true
        layer.smooth: true

        Row {
            id: rowHeader
            anchors.fill: parent
            padding: 5
            leftPadding: 10
            rightPadding: 0
            spacing: tableView.headerSpace
            //antialiasing: true

            Repeater {
                model: tableView.headers
                QText {
                    font.bold: true
                    font.pixelSize: 20
                    elide: Text.ElideMiddle
                    text: modelData
                    color: Colors.white
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }
    }
}
