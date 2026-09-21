import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/layout"
import "qrc:/qml/models"
import "qrc:/qml/views"
import "qrc:/qml/extra"
import "qrc:/qml/style"

Rectangle {
    id: root
    color: Colors.theme.background
    width: parent.width
    height: parent.height
    radius: 10
    property var tabNames: []

    property var noParamNames: []
    property var fsParamNamesI: []
    property var fsParamNamesII: []
    property var bgParamNames: []
    property var feParamNamesI: []
    property var feParamNamesII: []
    property var feParamNamesIII: []

    property int npICELL1: 0
    property int npICELL2: 1
    property int npICELL3: 2
    property int npICELL4: 3

    property int fpHICELL1: 0
    property int fpHICELL2: 1
    property int fpHICELL3: 2
    property int fpHICELL4: 3

    property int fpVICELL1: 0
    property int fpVICELL2: 1
    property int fpVICELL3: 2

    property int bpICELL1: 0
    property int bpICELL2: 1
    property int bpICELL3: 2
    property int bpICELL4: 3
    property int bpICELL5: 4
    property int bpICELL6: 5

    property int epICELL11: 0
    property int epICELL12: 1

    property int epICELL21: 0
    property int epICELL22: 1

    property int epICELL31: 0
    property int epICELL32: 1

    Row {
        width: parent.width
        height: parent.height
        padding: 0
        spacing: 5
        leftPadding: 5
        topPadding: 5
        Rectangle {
            width: parent.width * 0.11
            height: parent.height * 0.97
            color: Colors.theme.foreground
            radius: 10
            //antialiasing: true
//            layer.enabled: true
//            layer.effect: QElevationEffect {
//                elevation: 16
//            }

            ListView {
                id: listview
                spacing: 10
                leftMargin: 3
                rightMargin: 3
                topMargin: 5
                bottomMargin: 5
                anchors.fill: parent
                orientation: ListView.Vertical
                boundsBehavior: Flickable.StopAtBounds
                flickableDirection: Flickable.AutoFlickIfNeeded
                snapMode: ListView.SnapToItem
                highlightMoveDuration: 63
                highlightRangeMode: ListView.ApplyRange
                preferredHighlightBegin: 0
                preferredHighlightEnd: 0
                clip: true
                model: root.tabNames
                //antialiasing: true

                ButtonGroup {
                    id: groupbutton
                    property int currentIndex: 0
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        currentIndex = button.index
                    }
                }
                delegate: Button {
                    width: parent.width
                    checkable: true
                    height: (root.height / listview.count) - (listview.spacing * 1.3)
                    ButtonGroup.group: groupbutton
                    property int index: root.tabNames.indexOf(modelData)
                    text: modelData
                    font.pixelSize: 17

                    contentItem: QText {
                        text: modelData
                        anchors.fill: parent
                        leftPadding: 15
                        rightPadding: 3
                        color: groupbutton.currentIndex
                               === index ? Colors.theme.secondary : Colors.white

                        font.pixelSize: parent.font.pixelSize
                        font.weight: Font.Black
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        wrapMode: Text.Wrap
                        font.capitalization: Font.Capitalize
                        elide: Text.ElideMiddle
                    }
                    background: Rectangle {
                        anchors.fill: parent
                        color: checked ? Colors.theme.background : "transparent"
                        opacity: 0.4
                        radius: 10
                        //antialiasing: true
                        Behavior on color {
                            ColorAnimation {
                                duration: 50
                            }
                        }
                    }
                    Rectangle {
                        height: parent.height * 0.8
                        width: parent.width * 0.1
                        radius: 10
                        anchors.left: parent.left
                        anchors.leftMargin: 3
                        //antialiasing: true
                        anchors.verticalCenter: parent.verticalCenter
                        color: checked ? Colors.theme.secondary : "transparent"
                        scale: groupbutton.currentIndex === parent.index ? 1 : 0
                        Behavior on scale {
                            ScaleAnimator {
                                duration: 100
                            }
                        }
                    }
                }
            }
        }

        Rectangle {
            width: root.width * 0.88
            height: root.height * 0.97
            color: "transparent"
            radius: 10
            //antialiasing: true

            StackLayout {
                id: stackViews
                anchors.fill: parent
                //antialiasing: true
                currentIndex: groupbutton.currentIndex

                Item {
                    //TAP 1
                    Row {
                        width: root.width * 0.88
                        height: root.height * 0.97
                        spacing: 15
                        padding: 15
                        leftPadding: 40
                        topPadding: 10
                        Column {
                            //free space
                            spacing: 10
                            width: parent.width * 0.6
                            height: parent.height
                        }
                        Column {
                            spacing: 10
                            width: parent.width * 0.3
                            height: parent.height

                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 80
                                    tumbler.currentIndex: npICELL1
                                    tumblerFontSize: 40
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: noParamNames
                                    popup.onClosed: {
                                        npICELL1 = currentIndex
                                    }
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 80
                                    tumblerFontSize: 40
                                    font.pixelSize: 60
                                    tumbler.currentIndex: npICELL2
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: noParamNames
                                    popup.onClosed: npICELL2 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 80
                                    tumblerFontSize: 40
                                    font.pixelSize: 60
                                    tumbler.currentIndex: npICELL3
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: noParamNames
                                    popup.onClosed: npICELL3 = currentIndex
                                }
                            }

                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 80
                                    tumblerFontSize: 40
                                    font.pixelSize: 60
                                    tumbler.currentIndex: npICELL4
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: noParamNames
                                    popup.onClosed: npICELL4 = currentIndex
                                }
                            }
                        }
                    }
                }

                Item {
                    //TAP 2
                    Row {
                        width: root.width * 0.88
                        height: root.height * 0.99
                        spacing: 15
                        padding: 15
                        leftPadding: 40
                        topPadding: 5
                        Column {
                            //free space
                            spacing: 5
                            width: parent.width * 0.6
                            height: parent.height

                            Rectangle {
                                //free space
                                width: parent.width
                                height: parent.height * 0.77
                                radius: 15
                                color: "transparent"
                            }

                            Row {
                                spacing: 15
                                width: parent.width
                                height: parent.height * 0.18

                                Rectangle {
                                    width: parent.width / 2.04
                                    height: parent.height
                                    radius: 15
                                    color: Colors.theme.foreground
                                    QTumblerButton {
                                        defaultColor: parent.color
                                        textColor: Colors.theme.background
                                        popup.width: parent.width
                                        popup.height: parent.height + 90
                                        tumblerFontSize: 35
                                        font.pixelSize: 50
                                        tumbler.currentIndex: fpVICELL1
                                        width: parent.width
                                        height: parent.height
                                        anchors.centerIn: parent
                                        label: "%1"
                                        model: fsParamNamesII
                                        popup.onClosed: fpVICELL1 = currentIndex
                                    }
                                }
                                Rectangle {
                                    width: parent.width / 2.04
                                    height: parent.height
                                    radius: 15
                                    color: Colors.theme.foreground
                                    QTumblerButton {
                                        defaultColor: parent.color
                                        textColor: Colors.theme.background
                                        popup.width: parent.width
                                        popup.height: parent.height + 90
                                        tumblerFontSize: 35
                                        font.pixelSize: 50
                                        tumbler.currentIndex: fpVICELL2
                                        width: parent.width
                                        height: parent.height
                                        anchors.centerIn: parent
                                        label: "%1"
                                        model: fsParamNamesII
                                        popup.onClosed: fpVICELL2 = currentIndex
                                    }
                                }
                                Rectangle {
                                    width: parent.width / 2.04
                                    height: parent.height
                                    radius: 15
                                    color: Colors.theme.foreground
                                    QTumblerButton {
                                        defaultColor: parent.color
                                        textColor: Colors.theme.background
                                        popup.width: parent.width
                                        popup.height: parent.height + 90
                                        tumblerFontSize: 35
                                        font.pixelSize: 50
                                        width: parent.width
                                        height: parent.height
                                        tumbler.currentIndex: fpVICELL3
                                        anchors.centerIn: parent
                                        label: "%1"
                                        model: fsParamNamesII
                                        popup.onClosed: fpVICELL3 = currentIndex
                                    }
                                }
                            }
                        }
                        Column {
                            spacing: 8
                            width: parent.width * 0.3
                            height: parent.height * 0.8

                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 90
                                    tumbler.currentIndex: fpHICELL1
                                    tumblerFontSize: 40
                                    font.pixelSize: 50
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: fsParamNamesI
                                    popup.onClosed: {
                                        fpHICELL1 = currentIndex
                                    }
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 90
                                    tumblerFontSize: 40
                                    font.pixelSize: 50
                                    tumbler.currentIndex: fpHICELL2
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: fsParamNamesI
                                    popup.onClosed: fpHICELL2 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 90
                                    tumblerFontSize: 40
                                    font.pixelSize: 50
                                    tumbler.currentIndex: fpHICELL3
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: fsParamNamesI
                                    popup.onClosed: fpHICELL3 = currentIndex
                                }
                            }

                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.6
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 90
                                    tumblerFontSize: 40
                                    font.pixelSize: 50
                                    tumbler.currentIndex: fpHICELL4
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: fsParamNamesI
                                    popup.onClosed: fpHICELL4 = currentIndex
                                }
                            }
                        }
                    }
                }

                Item {
                    //TAP 3
                    Row {
                        width: root.width * 0.88
                        height: root.height * 0.97
                        spacing: 15
                        padding: 10
                        leftPadding: 70
                        topPadding: 25
                        Column {
                            spacing: 15
                            width: parent.width / 3.8
                            height: parent.height
                            Rectangle {

                                width: parent.width
                                height: parent.height / 2.5
                                radius: 10
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 20
                                    tumblerFontSize: 35
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    tumbler.currentIndex: bpICELL1
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: bgParamNames
                                    popup.onClosed: bpICELL1 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 2.5
                                radius: 10
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 20
                                    tumblerFontSize: 35
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    tumbler.currentIndex: bpICELL2
                                    label: "%1"
                                    model: bgParamNames
                                    popup.onClosed: bpICELL2 = currentIndex
                                }
                            }
                        }

                        Column {
                            spacing: 15
                            width: parent.width / 3.8
                            height: parent.height
                            Rectangle {
                                width: parent.width
                                height: parent.height / 2.5
                                radius: 10
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 20
                                    tumblerFontSize: 35
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    tumbler.currentIndex: bpICELL3
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: bgParamNames
                                    popup.onClosed: bpICELL3 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 2.5
                                radius: 10
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 20
                                    tumblerFontSize: 35
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    tumbler.currentIndex: bpICELL4
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: bgParamNames
                                    popup.onClosed: bpICELL4 = currentIndex
                                }
                            }
                        }

                        Column {
                            spacing: 15
                            width: parent.width / 3.8
                            height: parent.height
                            Rectangle {
                                width: parent.width
                                height: parent.height / 2.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 20
                                    tumblerFontSize: 35
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    tumbler.currentIndex: bpICELL5
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: bgParamNames
                                    popup.onClosed: bpICELL5 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 2.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 20
                                    tumblerFontSize: 35
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    tumbler.currentIndex: bpICELL6
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: bgParamNames
                                    popup.onClosed: bpICELL6 = currentIndex
                                }
                            }
                        }
                    }
                }
                Item {
                    //TAP 4
                    Row {
                        width: root.width * 0.88
                        height: root.height * 0.97
                        spacing: 15
                        padding: 10
                        leftPadding: 70
                        topPadding: 25
                        Column {
                            spacing: 15
                            width: parent.width / 3.8
                            height: parent.height

                            Label {
                                text: qsTr("FUll SCREEN")+ mytrans.emptyString
                                padding: 5
                                color: Colors.dark
                                //antialiasing: true

                                font {
                                    pixelSize: 22
                                    bold: true
                                    family: "Ubuntu Condensed"
                                }

                                anchors.horizontalCenter: parent.horizontalCenter
                                background: Rectangle {
                                    color: Colors.theme.primary
                                    radius: 5
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 10
                                color: Colors.theme.foreground

                                QText {
                                    anchors.centerIn: parent
                                    font.pixelSize: 60
                                    text: qsTr("ECG")+ mytrans.emptyString
                                    color: Colors.theme.background
                                }

                                QIconLabel {
                                    icon.icon.name: "lock"
                                    background.color: "transparent"
                                    elevationEffect: false
                                    icon.icon.color: Colors.theme.background
                                    icon.text: ""
                                    anchors.right: parent.right
                                    anchors.top: parent.top
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 70
                                    tumblerFontSize: 32
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: feParamNamesI
                                    tumbler.currentIndex: epICELL11
                                    popup.onClosed: epICELL11 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 70
                                    tumblerFontSize: 32
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: feParamNamesI
                                    tumbler.currentIndex: epICELL12
                                    popup.onClosed: epICELL12 = currentIndex
                                }
                            }
                        }

                        Column {
                            spacing: 15
                            width: parent.width / 3.8
                            height: parent.height
                            Label {
                                text: qsTr("BIG SCREEN")+ mytrans.emptyString
                                padding: 5
                                color: Colors.dark
                                //antialiasing: true

                                font {
                                    pixelSize: 22
                                    bold: true
                                    family: "Ubuntu Condensed"
                                }

                                anchors.horizontalCenter: parent.horizontalCenter
                                background: Rectangle {
                                    color: Colors.theme.primary
                                    radius: 5
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 10
                                color: Colors.theme.foreground

                                QText {
                                    anchors.centerIn: parent
                                    font.pixelSize: 60
                                    text: qsTr("ECG")+ mytrans.emptyString
                                    color: Colors.theme.background
                                }

                                QIconLabel {
                                    icon.icon.name: "lock"
                                    background.color: "transparent"
                                    elevationEffect: false
                                    icon.icon.color: Colors.theme.background
                                    icon.text: ""
                                    anchors.right: parent.right
                                    anchors.top: parent.top
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 70
                                    tumblerFontSize: 32
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: feParamNamesII
                                    tumbler.currentIndex: epICELL21
                                    popup.onClosed: epICELL21 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 70
                                    tumblerFontSize: 32
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    model: feParamNamesII
                                    tumbler.currentIndex: epICELL22
                                    popup.onClosed: epICELL22 = currentIndex
                                }
                            }
                        }

                        Column {
                            spacing: 15
                            width: parent.width / 3.8
                            height: parent.height
                            Label {
                                text: qsTr("HALF SCREEN")+ mytrans.emptyString
                                color: Colors.dark
                                anchors.horizontalCenter: parent.horizontalCenter
                                padding: 5
                                //antialiasing: true

                                font {
                                    pixelSize: 22
                                    bold: true
                                    family: "Ubuntu Condensed"
                                }

                                background: Rectangle {
                                    color: Colors.theme.primary
                                    radius: 5
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 10
                                color: Colors.theme.foreground
                                QText {
                                    anchors.centerIn: parent
                                    font.pixelSize: 60
                                    text: qsTr("ECG")+ mytrans.emptyString
                                    color: Colors.theme.background
                                }

                                QIconLabel {
                                    icon.icon.name: "lock"
                                    background.color: "transparent"
                                    elevationEffect: false
                                    icon.icon.color: Colors.theme.background
                                    icon.text: ""
                                    anchors.right: parent.right
                                    anchors.top: parent.top
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 70
                                    tumblerFontSize: 32
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    tumbler.currentIndex: epICELL31
                                    model: feParamNamesIII
                                    popup.onClosed: epICELL31 = currentIndex
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: parent.height / 4.5
                                radius: 15
                                color: Colors.theme.foreground
                                QTumblerButton {
                                    defaultColor: parent.color
                                    textColor: Colors.theme.background
                                    popup.width: parent.width
                                    popup.height: parent.height + 70
                                    tumblerFontSize: 32
                                    font.pixelSize: 60
                                    width: parent.width
                                    height: parent.height
                                    anchors.centerIn: parent
                                    label: "%1"
                                    tumbler.currentIndex: epICELL32
                                    model: feParamNamesIII
                                    popup.onClosed: epICELL32 = currentIndex
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    Component.onCompleted: groupbutton.buttons[0].checked = true
}
