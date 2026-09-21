import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15
import QtQml.Models 2.1

import "qrc:/qml/layout"
import "qrc:/qml/models"
import "qrc:/qml/views"
import "qrc:/qml/extra"
import "qrc:/qml/style"

Rectangle {
    id: root
    color: "transparent"
    width: parent ? parent.width : 100
    height: parent ? parent.height : 100
    radius: 10
    property var headers: []
    property var fullTabs: [qsTr("ALarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString, qsTr("More")+ mytrans.emptyString + "\n" + qsTr("Leads")+ mytrans.emptyString]
    property var shortTabs: [qsTr("ALarm")+ mytrans.emptyString, qsTr("Setup")+ mytrans.emptyString]

    property var tabNames: moreLead ? fullTabs : shortTabs
    property alias model: stackView.children
    property alias currentIndex: listview.currentIndex

    property bool moreLead:true

    Row {
        id: row
        width: parent.width * 0.99
        height: parent.height * 0.98
        padding: 0
        spacing: 0
        anchors.centerIn: parent
        RShape {
            width: parent.width * 0.12
            height: parent.height
            color: Qt.lighter(Colors.theme.surface, 1.7)
            tlRadius: 15
            blRadius: 15
            ListView {
                id: listview
                spacing: 10
                leftMargin: 5
                rightMargin: 0
                topMargin: 5
                bottomMargin: 5
                currentIndex: root.currentIndex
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
                Behavior on contentY {
                    NumberAnimation {
                        easing.type: Easing.InQuart
                        duration: 500
                    }
                }
                onCurrentIndexChanged:  stackView.currentIndex = currentIndex

                delegate: Button {
                    width: parent.width
                    checkable: true
                    height: (root.height / 6) - (listview.spacing * 1.5)

                    checked: index === listview.currentIndex

                    onClicked: {
                        dsDevice.playeSound(3)
                        listview.currentIndex = index
                    }

                    property int minimumPixelSize: 18
                    text: modelData

                    font.pixelSize: minimumPixelSize + Math.round(
                                        Math.sqrt(
                                            parent.width * 0.01 + parent.height * 0.01))

                    contentItem: QText {
                        text: modelData
                        anchors.fill: parent
                        leftPadding: 15
                        rightPadding: 5
                        color: parent.checked ? Colors.theme.secondary : Colors.white
                        smooth: true
                        font.pixelSize: parent.font.pixelSize
                        font.weight: Font.Black
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        wrapMode: Text.Wrap
                        font.capitalization: Font.Capitalize
                        elide: Text.ElideMiddle
                        scale: parent.checked ? 1.1 : 1
                        width: parent.width
                    }
                    background: RShape {
                        anchors.fill: parent

                        color: Colors.theme.background
                        opacity: parent.checked ? 0.4 : 0
                        tlRadius: 10
                        blRadius: 10

                        x: parent.checked ? 0 : 100

                    }
                    Rectangle {
                        height: parent.height * 0.6
                        width: parent.width * 0.02
                      //  radius: 10
                        anchors.left: parent.left
                        anchors.leftMargin: 5

                        anchors.verticalCenter: parent.verticalCenter
                        color: parent.checked ? Colors.theme.secondary : "transparent"
                        scale: parent.checked ? 1 : 0

                    }

                }

            }
        }

        RShape {
            id: stackBody
            width: parent.width * 0.88
            height: parent.height
            color: Qt.lighter(Colors.theme.surface, 1.7)
            trRadius: 15
            brRadius: 15


            RShape {
                trRadius: 15
                brRadius: 15
                blRadius: 15
                tlRadius: listview.currentIndex === 0 ? 0 : 15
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
                id: stackView
                width: parent.width * 0.99
                height: parent.height * 0.96
                currentIndex: root.currentIndex
                anchors.top: parent.top
                anchors.topMargin: 10
            }
        }


    }
}


