import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15

import "qrc:/qml/layout"
import "qrc:/qml/models"
import "qrc:/qml/views"
import "qrc:/qml/extra"
import "qrc:/qml/style"

Rectangle {
    id: root
    color: "transparent"
    width: parent.width
    height: parent.height
    property var tabNames: []
    property var items: []
    radius: 10
    Row {
        id: row
        width: parent.width * 0.99
        height: parent.height * 0.98
        padding: 0
        spacing: -2
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.top: parent.top
        anchors.margins: 5
        anchors.centerIn: parent
//        layer.enabled: true
//        layer.effect: QElevationEffect {

//            elevation: 30
//        }
        RShape {
            width: parent.width * 0.12
            height: parent.height
            color: "#0d1321"
            tlRadius: 15
            blRadius: 15
            ListView {
                id: listview
                spacing: 10
                leftMargin: 5
                rightMargin: 0
                topMargin: 5
                bottomMargin: 5
                currentIndex: 0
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

                Behavior on contentY {
                    NumberAnimation {
                        easing.type: Easing.InQuart
                        duration: 500
                    }
                }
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
                    height: (root.height / 6) - (listview.spacing * 1.4)
                    ButtonGroup.group: groupbutton
                    property int index: root.tabNames.indexOf(modelData)
                    property int minimumPixelSize: 20
                    text: modelData

                    font.pixelSize: minimumPixelSize + Math.round(
                                        Math.sqrt(
                                            parent.width * 0.01 + parent.height * 0.01))

                    contentItem: QText {
                        text: modelData
                        anchors.fill: parent
                        leftPadding: 15
                        rightPadding: 3
                        color: parent.checked ? Colors.theme.secondary : Colors.white
                        smooth: true
                        font.pixelSize: parent.font.pixelSize
                        font.weight: Font.Black
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        wrapMode: Text.Wrap
                        font.capitalization: Font.Capitalize
                        elide: Text.ElideMiddle
                        scale: parent.checked ? 1.3 : 1
                        Behavior on scale {
                            ScaleAnimator {
                                duration: 150
                                easing: Easing.SineCurve
                            }
                        }
                    }
                    background: RShape {
                        height: parent.height
                        width: parent.checked ? parent.width : 0
                        scale: parent.checked ? 1 : 0.9
                        color: Colors.theme.background
                        opacity: 0.4
                        tlRadius: 10
                        blRadius: 10
                        //antialiasing: true
                        x: parent.checked ? 0 : 100
                        Behavior on scale {
                            ScaleAnimator {
                                duration: 170
                                easing: Easing.SineCurve
                            }
                        }
                        Behavior on x {
                            XAnimator {
                                duration: 150
                                easing: Easing.SineCurve
                            }
                        }
                    }
                    Rectangle {
                        height: parent.height * 0.6
                        width: parent.width * 0.1
                        radius: 10
                        anchors.left: parent.left
                        anchors.leftMargin: 5
                        //antialiasing: true
                        anchors.verticalCenter: parent.verticalCenter
                        color: parent.checked ? Colors.theme.secondary : "transparent"
                        scale: parent.checked ? 1 : 0
                        Behavior on scale {
                            ScaleAnimator {
                                duration: 150
                            }
                        }
                    }
                }
            }
        }

        RShape {
            width: parent.width * 0.88
            height: parent.height
            color: "#0d1321"
            trRadius: 15
            brRadius: 15
            //antialiasing: true

            RShape {
                trRadius: 15
                brRadius: 15
                blRadius: 15 //groupbutton.buttons[listview.count - 1].checked ? 0 : 15
                tlRadius: groupbutton.buttons[0].checked ? 0 : 15
                anchors {
                    left: parent.left
                    right: parent.right
                    top: parent.top
                    bottom: parent.bottom
                    leftMargin: 0
                    rightMargin: 5
                    topMargin: 5
                    bottomMargin: 5
                }
                opacity: 0.4
                color: Colors.theme.background
            }

            StackLayout {
                id: stackViews
                width: parent.width * 0.99
                height: parent.height * 0.99
                //antialiasing: true
                currentIndex: groupbutton.currentIndex

                VisualItemModel {
                    id: views
                    children: root.items
                }

                Repeater {
                    model: views
                }
            }
        }
    }
    Component.onCompleted: groupbutton.buttons[0].checked = true
}
