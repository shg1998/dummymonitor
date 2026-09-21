import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/qml/models/widget"
import "qrc:/setting"

Rectangle {
    id: header
    color: "transparent"
    width: window.width
    height: window.height * 0.07
    property bool pageNameView: false
    QActionView {
        id: actionBar
    }

    Row {
        spacing: 15
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.topMargin: 10
        anchors.leftMargin: dsDevice.deviceSetting.demo ? -2 : 12
        QDemoIcon {}
        QPatientView {}
        QClockView {}
    }

//    QAlarmPauseView {
//        anchors.right: actionBar.left
//        anchors.rightMargin: 10
//        state: "OPEN"
//    }
//    Rectangle {
//        id: pagetitleview
//        anchors.horizontalCenter: parent.horizontalCenter
//        width: parent.width * 0.15
//        height: parent.height * 0.7
//        radius: 15
//        anchors.top: parent.top
//        anchors.topMargin: (height / 2) * -2
//        scale: 0
//        opacity: 0
//        antialiasing: true
//        smooth: true
//        color: Color.theme.primary
//        property string title: QConverter.pageNameToString(
//                                   QDeviceProperty.currentPage)

//        QText {
//            id: text
//            anchors.horizontalCenter: parent.horizontalCenter
//            anchors.bottom: parent.bottom
//            anchors.bottomMargin: 1
//            text: parent.title
//            color: Colors.dark
//            font.weight: Font.ExtraBold
//            font.pixelSize: parent.height * 0.4
//            font.capitalization: Font.Capitalize
//        }

//        SequentialAnimation {
//            id: animation
//            running: false
//            ParallelAnimation {
//                NumberAnimation {
//                    target: pagetitleview
//                    property: "anchors.topMargin"
//                    to: (25) * -1
//                    duration: 400
//                    easing.type: Easing.InCurve
//                }
//                NumberAnimation {
//                    target: pagetitleview
//                    property: "scale"
//                    to: 1
//                    duration: 300
//                }
//                NumberAnimation {
//                    target: pagetitleview
//                    property: "opacity"
//                    to: 1
//                    duration: 400
//                }

//                PropertyAction {
//                    target: header
//                    property: "pageNameView"
//                    value: true
//                }
//            }

//            PauseAnimation {
//                duration: 800
//            }
//            ParallelAnimation {
//                NumberAnimation {
//                    target: pagetitleview
//                    property: "anchors.topMargin"
//                    to: (25) * -2
//                    duration: 400
//                    easing.type: Easing.InOutQuad
//                }
//                NumberAnimation {
//                    target: pagetitleview
//                    property: "scale"
//                    to: 0
//                    duration: 300
//                }
//                NumberAnimation {
//                    target: pagetitleview
//                    property: "opacity"
//                    to: 0
//                    duration: 400
//                }
//                PropertyAction {
//                    target: header
//                    property: "pageNameView"
//                    value: false
//                }
//            }
//        }
//    }

  //  Component.onCompleted: pagetitleview.titleChanged.connect(animation.restart)
}
