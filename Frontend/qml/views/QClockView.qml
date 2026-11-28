import QDateTime 1.0
import Bedside.Io.Qml 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/setting"
Loader{
    asynchronous: false
    // built right after the first frame of the window (main.qml dockWanted), so the clock shows up a moment after
    // the window; still long before the replica connects
    active: window.dockWanted
    sourceComponent:
        Rectangle {
        id: timeView
        height: BaseSize.clockView.height
        width: BaseSize.clockView.width
        color: Color.theme.foreground
        radius: 10
        border.color: Qt.lighter(Color.theme.background, 1.3)
        border.width: 1
        property QtObject setting: DateTime
        QMouseArea {
            pressAndHoldInterval: Constants.interval.pressAndHold
            OpenMenu {
                id: menu
                longPressedMode: true
                setting: timeView.setting
            }
        }

        QText {
            id: timeID
            font.pixelSize: 35
            font.bold: true
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.leftMargin: 25
            anchors.topMargin: -4
            padding: 0
            font.family: QConst.T_FONT_ANTON

            QText {
                id: secondID
                anchors.left: parent.right
                anchors.verticalCenter: parent.verticalCenter
                leftPadding: 2
                font.pixelSize: 20
                font.family: QConst.T_FONT_ANTON
                opacity: text === "0" ? 0 : 1
                scale: text === "0" ? 0 : 1
                Behavior on opacity {
                    OpacityAnimator {
                        duration: 100
                    }
                }
                Behavior on scale {
                    ScaleAnimator {
                        duration: 100
                    }
                }

                QText {
                    id: stateID
                    anchors.left: parent.right
                    font.family: QConst.T_FONT_ANTON
                    font.pixelSize: 14
                    leftPadding: 2
                }
            }


        }
        QText {
            id: dateID
            anchors.left: parent.left
            anchors.leftMargin: 10
            anchors.right: parent.right
            anchors.rightMargin: 10
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 4
            color: Color.light
            font.family: QConst.T_FONT_ANTON
            font.pixelSize: 14
            font.bold: false

            minimumPixelSize: 10
            fontSizeMode: Text.Fit
            width: parent.width * 0.9
        }


        Connections {
            target: SystemDateTime
            function onCurrentDateTimeChanged() {
                timeID.text = SystemDateTime.getTime()
                secondID.text = SystemDateTime.getSecond()
                stateID.text = SystemDateTime.getTimeState()
                dateID.text = formatDate(SystemDateTime.getDate())

                function formatDate(dateList) {
                        if (dateList.length !== 5) return "Invalid Date";
                        return dateList[0] + " " + dateList[4] + " " + dateList[2] + " (" + dateList[3] + ")";
                    }

            }
        }

    }
}
