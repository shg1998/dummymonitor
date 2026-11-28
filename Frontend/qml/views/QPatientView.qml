import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import Bedside.Io.Extra 1.15
import QtQuick.Layouts 1.15

import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/setting"
import "qrc:/qml/layout"
import "qrc:/src/js/utilitis.js" as JSUtils

Loader{
    asynchronous: false
    // built right after the first frame of the window (main.qml dockWanted), so the header's patient box shows up a
    // moment after the window; still long before the replica connects
    active: window.dockWanted
    sourceComponent:
        Rectangle {
        id: root
        height: BaseSize.patientView.height
        width: BaseSize.patientView.width
        color: Colors.theme.foreground
        radius: 10

        property QtObject setting//: PatientSetting
        property bool longPressed: false

        Component.onCompleted: {
            root.setting = PatientSetting
        }

        QMouseArea {
            pressAndHoldInterval: Constants.interval.pressAndHold
            onLongPressedChanged: root.longPressed = longPressed

            OpenMenu {
                id: menu
                longPressedMode: true
                setting: root.setting
            }
        }
        QIconLabel{
            id: bed
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            iconSize: BaseSize.patientView.height? (BaseSize.patientView.height * 0.6) : 34
            fontSize: 34
            // bedNo is the index of the bed combo box (0 = bed 1), so 0 is a valid bed and has to be shown too
            text: dsPatient.patientSetting.bedNo >= 0 ? dsPatient.patientSetting.bedNo + 1 : ""
            icon {
                icon {
                    name: "bed"
                }
            }
        }
        QIconLabel{
            id: categoty
            anchors.left: parent.left
            anchors.leftMargin: 70
            anchors.verticalCenter: parent.verticalCenter
            iconSize: BaseSize.patientView.height? (BaseSize.patientView.height * 0.7) : 28
            fontSize: 28
            text:""
            icon {
                icon {
                    name: "user"
                }
            }
        }
        QText{
            anchors.left: parent.left
            anchors.leftMargin: 120
            anchors.top: parent.top
            anchors.topMargin: 5
            text: QConverter.patientCategotyToString(dsPatient.patientSetting.category) === "UNSPECIFIED"? "":QConverter.patientCategotyToString(dsPatient.patientSetting.category)
        }
        QText{
            anchors.left: parent.left
            anchors.leftMargin: 120
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 5
            text: QConverter.patientGenderToString(dsPatient.patientSetting.gender) === "UNSPECIFIED"? "":QConverter.patientGenderToString(dsPatient.patientSetting.gender)
        }


    }
}
