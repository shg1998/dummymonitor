import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Templates 2.15 as T
import QtGraphicalEffects 1.15

import "qrc:/qml/style"
import "qrc:/qml/extra"
import "qrc:/qml/models"

T.ComboBox {
    id: root

    // Properties
    property int textSize: 25
    property string unit: ""
    property alias backgroundColor: bg.color
    property alias color: contentText.color
    property var previousValue: currentValue
    property var disabledValues: []
    property int position: T.ComboBox.Bottom

    // Signals
    signal closed()
    signal userAccepted()

    // Basic configuration
    font {
        pixelSize: textSize
        bold: true
        family: "Ubuntu Condensed"
    }

    spacing: 5
    enabled: true
    implicitHeight: 50
    implicitWidth: 130
    currentIndex: 0

    // Event handlers
    onClosed: {
        if (popup.lastValue !== currentText) {
            userAccepted()
        }
    }

    // Public functions
    function acceptedValue() {
        return model[currentIndex]
    }

    // Optimized delegate with better performance
    delegate: ItemDelegate {
        id: delegateItem
        width: ListView.view ? ListView.view.width : root.width
        height: 40

        readonly property bool isDisabled: root.disabledValues.includes(modelData)
        readonly property bool isHighlighted: root.highlightedIndex === index

        enabled: !isDisabled

        background: Rectangle {
            color: parent.down ? Colors.theme.secondary : "transparent"
            radius: 8
            opacity: parent.enabled ? 1.0 : 0.5

            Behavior on color {
                ColorAnimation { duration: 100 }
            }
        }

        contentItem: Text {
            text: typeof modelData === "object" ? modelData[root.textRole] : modelData
            color: delegateItem.isHighlighted ? Colors.dark : Colors.light
            font: root.font
            elide: Text.ElideRight
            verticalAlignment: Text.AlignVCenter
            opacity: delegateItem.enabled ? 1.0 : 0.5

            Behavior on color {
                ColorAnimation { duration: 100 }
            }
        }
    }

    // Optimized indicator
    indicator: Item {
        id: indicatorItem
        visible: root.enabled
        x: root.width - width - 10
        y: root.topPadding + (root.availableHeight - height) / 2
        width: 12
        height: 8

        Canvas {
            id: arrow
            anchors.fill: parent
            contextType: "2d"

            onPaint: {
                var ctx = getContext("2d")
                ctx.reset()
                ctx.moveTo(0, 0)
                ctx.lineTo(width, 0)
                ctx.lineTo(width / 2, height)
                ctx.closePath()
                ctx.fillStyle = Colors.white
                ctx.fill()
            }

            Connections {
                target: root
                function onPressedChanged() {
                    arrow.requestPaint()
                }
            }
        }
    }

    // Optimized content item
    contentItem: Item {
        Text {
            id: contentText
            anchors {
                left: parent.left
                leftMargin: 10
                right: unitLabel.visible ? unitLabel.left : parent.right
                rightMargin: unitLabel.visible ? 5 : (root.indicator.width + root.spacing + 10)
                verticalCenter: parent.verticalCenter
            }

            text: root.displayText
            color: Colors.white
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideLeft
            font: root.font
        }

        Text {
            id: unitLabel
            visible: root.unit.length > 0
            anchors {
                right: parent.right
                rightMargin: 25
                verticalCenter: parent.verticalCenter
            }

            text: root.unit
            font {
                family: root.font.family
                weight: Font.ExtraBold
                pixelSize: root.font.pixelSize * 0.67
                letterSpacing: 1.02
            }
            color: Colors.theme.primary
        }
    }

    // Optimized background
    background: Rectangle {
        id: bg
        color: Colors.theme.action
        radius: 10

        // Optimized background with QElevationEffect
//        layer.enabled: true
//        layer.effect: QElevationEffect {
//            elevation: 2
//        }

        Behavior on color {
            ColorAnimation { duration: 150 }
        }
    }

    // Optimized popup
    popup: T.Popup {
        id: popup
        y: root.position === T.ComboBox.Bottom ? root.height + 10 : -implicitHeight - 10
        width: root.width
        implicitHeight: Math.min(250, listView.contentHeight + 10)
        padding: 5

        property string lastValue: ""

        onOpened: {
            lastValue = root.currentText
        }

        onClosed: {
            root.closed()
        }

        // Optimized transitions
        enter: Transition {
            ParallelAnimation {
                NumberAnimation {
                    property: "scale"
                    from: 0.9
                    to: 1.0
                    duration: 150
                    easing.type: Easing.OutQuart
                }
                NumberAnimation {
                    property: "opacity"
                    from: 0.0
                    to: 1.0
                    duration: 150
                }
            }
        }

        exit: Transition {
            ParallelAnimation {
                NumberAnimation {
                    property: "opacity"
                    from: 1.0
                    to: 0.0
                    duration: 100
                }
                NumberAnimation {
                    property: "scale"
                    from: 1.0
                    to: 0.9
                    duration: 100
                }
            }
        }

        // Optimized content
        contentItem: ListView {
            id: listView
            clip: true
            model: popup.visible ? root.delegateModel : null
            currentIndex: root.highlightedIndex
            interactive: contentHeight > height

            // Optimized scrolling
            ScrollBar.vertical: ScrollBar {
                visible: listView.interactive
                width: 8
                policy: ScrollBar.AsNeeded

                background: Rectangle {
                    color: Qt.rgba(Colors.white.r, Colors.white.g, Colors.white.b, 0.1)
                    radius: 4
                }

                contentItem: Rectangle {
                    color: Qt.rgba(Colors.white.r, Colors.white.g, Colors.white.b, 0.3)
                    radius: 4
                }
            }

            // Optimized highlight with smoother animation
            highlight: Rectangle {
                color: Colors.theme.secondary
                radius: 6
                opacity: 0.8

                Behavior on y {
                    enabled: !listView.flicking
                    SmoothedAnimation {
                        velocity: 500
                        duration: 150
                    }
                }
            }

            highlightMoveDuration: 150
        }

        // Optimized popup background
        background: Rectangle {
            id: popupBg
            color: Qt.lighter(Colors.theme.action, 1.15)
            radius: 10
            border {
                color: Colors.theme.action
                width: 1
            }

//            layer.enabled: true
//            layer.effect: QElevationEffect {
//                elevation: 15
//            }
        }
    }
}
