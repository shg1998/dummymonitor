import Bedside.Io.Extra 1.15
import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/style"
import "qrc:/qml/models"

Popup {
    id: modal
    width: 600
    height: 200
    modal: true
    focus: true
    padding: 0
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    anchors.centerIn: Overlay.overlay
    property int remainingTime: 5
    property alias model: repeater.model
    property bool loading: false
    Timer {
        id: closeTimer
        interval: 1000
        running: modal.visible
        repeat: true
        onTriggered: {
            modal.remainingTime -= 1
            if (modal.remainingTime <= 0) {
                modal.close()
                closeTimer.stop()
            }
        }
    }

    onOpened: {
        remainingTime = 5
        closeTimer.start()
    }
    background: Rectangle {
        color: Color.theme.primary
        radius: 10
        //antialiasing: true
//        smooth: true
//        layer.enabled: true
//        layer.samples: 4
//        layer.smooth: true
    }
    QText {
        anchors.top: parent.top
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
        text: QConverter.pageNameToString(QDeviceProperty.currentPage)
        color: Color.white
        font.weight: Font.ExtraBold
        font.pixelSize: parent.height * 0.3
        font.capitalization: Font.Capitalize
    }

    RShape {
        width: parent.width
        height: parent.height - 100
        anchors.bottom: parent.bottom
        color: Color.theme.foreground

        tlRadius: 10
        trRadius: 10
        brRadius: 10
        blRadius: 10

        QText {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 10
            text: loading
                  ? qsTr("Loading pages...")
                  : qsTr("Auto Close in") + mytrans.emptyString + ": " + modal.remainingTime + "s"

            font.pixelSize: 12
        }

        Loader {
            anchors.fill: parent
            active: loading

            sourceComponent: Item {

                BusyIndicator {
                    running: true
                    anchors.centerIn: parent
                    width: 64
                    height: 64
                }

                QText {
                    text: qsTr("Please wait...")
                    anchors.top: parent.verticalCenter
                    anchors.topMargin: 50
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }

        Flickable {
            visible: !loading

            id: timeline
            width: parent.width
            height: 100
            contentWidth: Math.max(model.count * 125, width)
            clip: true
            interactive: contentWidth > width
            anchors.horizontalCenter: parent.horizontalCenter

            Item {
                width: contentWidth
                height: parent.height
                anchors.centerIn: parent

                Row {
                    spacing: 25
                    anchors.centerIn: parent

                    Repeater {
                        id: repeater
                        model: model

                        delegate: MouseArea {
                            width: 100
                            height: 80

                            onClicked: {

                                dsDevice.playeSound(3)

                                swipeView.currentIndex = index
                                console.log(index);
                                SettingsManager.setValue("page/currentPage",index,"Page")
                                modal.remainingTime = 5
                            }

                            Column {
                                spacing: 5
                                width: 100
                                anchors.verticalCenter: parent.verticalCenter
                                anchors.horizontalCenter: parent.horizontalCenter

                                Rectangle {
                                    width: 16
                                    height: 16
                                    radius: 8
                                    color: QDeviceProperty.currentPage === index
                                           ? "green"
                                           : "blue"

                                    anchors.horizontalCenter: parent.horizontalCenter
                                }

                                QText {
                                    text: model.page
                                    color: QDeviceProperty.currentPage === index
                                           ? "green"
                                           : "gray"

                                    font.bold: true
                                    font.pixelSize: 16
                                    anchors.horizontalCenter: parent.horizontalCenter
                                }
                            }
                        }
                    }
                }
            }
        }
    }

}

