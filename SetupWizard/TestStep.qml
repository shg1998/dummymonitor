import QSetting 1.0
import QtGraphicalEffects 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import TestModule 1.0

Item {

    TestManager {
        id: testManager
        onTestResultReady: {
//            testResult.text = result;
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 30

        ColumnLayout {
            Layout.alignment: Qt.AlignTop
            spacing: 20

            Text {
                text: "LED Tests"
                font.pixelSize: 18
                font.weight: Font.Bold
                color: currentPalette.textAccent
                Layout.alignment: Qt.AlignHCenter
            }

            ColumnLayout {
                spacing: 6
                Layout.alignment: Qt.AlignHCenter
                Text {
                    text: "Cyan LED"
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                    color: currentPalette.textAccent
                    Layout.alignment: Qt.AlignHCenter
                }
                Button {
                    implicitWidth: 180
                    implicitHeight: 48
                    background: Rectangle {
                        radius: 12
                        color: "Cyan"
                        opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)
                        layer.enabled: true
                        layer.effect: DropShadow {
                            horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                            color: currentPalette.shadowDark; transparentBorder: true
                        }
                    }
                    contentItem: RowLayout {
                        spacing: 8
                        anchors.centerIn: parent
                        Text { text: "TEST LED"; color: "black"; font.pixelSize: 15; font.bold: true }
                        Text { text: "▶"; color: "black"; font.pixelSize: 14 }
                    }
                    onClicked: testManager.testCyanLed()
                }
            }

            ColumnLayout {
                spacing: 6
                Layout.alignment: Qt.AlignHCenter
                Text {
                    text: "Yellow LED"
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                    color: currentPalette.textAccent
                    Layout.alignment: Qt.AlignHCenter
                }
                Button {
                    implicitWidth: 180
                    implicitHeight: 48
                    background: Rectangle {
                        radius: 12
                        color: "Yellow"
                        opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)
                        layer.enabled: true
                        layer.effect: DropShadow {
                            horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                            color: currentPalette.shadowDark; transparentBorder: true
                        }
                    }
                    contentItem: RowLayout {
                        spacing: 8
                        anchors.centerIn: parent
                        Text { text: "TEST LED"; color: "black"; font.pixelSize: 15; font.bold: true }
                        Text { text: "▶"; color: "black"; font.pixelSize: 14 }
                    }
                    onClicked: testManager.testYellowLed()
                }
            }

            ColumnLayout {
                spacing: 6
                Layout.alignment: Qt.AlignHCenter
                Text {
                    text: "Red LED"
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                    color: currentPalette.textAccent
                    Layout.alignment: Qt.AlignHCenter
                }
                Button {
                    implicitWidth: 180
                    implicitHeight: 48
                    background: Rectangle {
                        radius: 12
                        color: "Red"
                        opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)
                        layer.enabled: true
                        layer.effect: DropShadow {
                            horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                            color: currentPalette.shadowDark; transparentBorder: true
                        }
                    }
                    contentItem: RowLayout {
                        spacing: 8
                        anchors.centerIn: parent
                        Text { text: "TEST LED"; color: "white"; font.pixelSize: 15; font.bold: true }
                        Text { text: "▶"; color: "white"; font.pixelSize: 14 }
                    }
                    onClicked: testManager.testRedLed()
                }
            }
        }


        ColumnLayout {
            Layout.alignment: Qt.AlignTop | Qt.AlignHCenter
            spacing: 20
            Text {
                text: "Recorder Test"
                font.pixelSize: 18
                font.weight: Font.Bold
                color: currentPalette.textAccent
                Layout.alignment: Qt.AlignHCenter
            }
            Button {
                implicitWidth: 200
                implicitHeight: 56
                Layout.alignment: Qt.AlignHCenter
                background: Rectangle {
                    radius: 14
                    color: "#8E44AD"
                    opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)
                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                        color: currentPalette.shadowDark; transparentBorder: true
                    }
                }
                contentItem: RowLayout {
                    spacing: 10
                    anchors.centerIn: parent
                    Text { text: "TEST RECORDER"; color: "white"; font.pixelSize: 16; font.bold: true }
                    Text { text: "⏺"; color: "white"; font.pixelSize: 16 }
                }
                onClicked: testManager.testRecorder()
            }
        }


        ColumnLayout {
            Layout.alignment: Qt.AlignTop | Qt.AlignHCenter
            spacing: 20
            Text {
                text: "Sound Test"
                font.pixelSize: 18
                font.weight: Font.Bold
                color: currentPalette.textAccent
                Layout.alignment: Qt.AlignHCenter
            }
            Button {
                implicitWidth: 200
                implicitHeight: 56
                Layout.alignment: Qt.AlignHCenter
                background: Rectangle {
                    radius: 14
                    color: "#2980B9"
                    opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)
                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                        color: currentPalette.shadowDark; transparentBorder: true
                    }
                }
                contentItem: RowLayout {
                    spacing: 10
                    anchors.centerIn: parent
                    Text { text: "TEST SOUND"; color: "white"; font.pixelSize: 16; font.bold: true }
                    Text { text: "🔊"; color: "white"; font.pixelSize: 16 }
                }
                onClicked: testManager.testSound()
            }
        }
    }

    //    Rectangle {
    //        anchors {
    //            horizontalCenter: parent.horizontalCenter
    //            bottom: parent.bottom
    //            bottomMargin: 15
    //        }
    //        width: parent.width * 0.8
    //        height: 60
    //        radius: 12
    //        color: currentPalette.shadowDark
    //        opacity: 0.15
    //        border.color: currentPalette.textAccent
    //        border.width: 1
    //        Text {
    //            id: testResult
    //            anchors.centerIn: parent
    //            text: "Ready to test..."
    //            font.pixelSize: 14
    //            color: currentPalette.textAccent
    //            horizontalAlignment: Text.AlignHCenter
    //            width: parent.width - 20
    //            wrapMode: Text.WordWrap
    //        }
    //    }

}
