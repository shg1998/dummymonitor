import QtQuick 2.15
import Bedside.Io.Extra 1.15
import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"

Item {
    id: root
    width: parent.width
    height: parent.height
    property int minimumPixelSize: 95
    property real paramScale: 0.18
    property int lablePixelSize: minimumPixelSize * 0.135
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property alias label: param_name
    property bool longPressed: false
    property int min: 12
    property int max: 16
    property int alarmleftMargin: 10
    property int alarmMinPixelSize: root.minimumPixelSize / 5.5
    property QtObject setting//: BfaSetting
    property color color: QConst.BFA_COLOR
    property bool bigMode: false

    QMouseArea {
        // change this with tap handler
        id: bfamousearea
        pressAndHoldInterval: Constants.interval.pressAndHold
        OpenMenu {
            longPressedMode: true
            setting: root.setting
        }
        onLongPressedChanged: root.longPressed = longPressed
    }

    QParamLable {
        id: param_name
        minimumPixelSize: root.lablePixelSize
        backgroundColor: root.color
        width: root.lableWidth
        height: root.lableheight
        largText: qsTr("BFI")+ mytrans.emptyString
        smallText: "%"
        textScale: 0.7
        padding: 5
    }

    QIconLabel {
        height: param_name.height
        width: bigMode ? 40 : 30
        enabled: true
        icon.icon.name: "/alarm/alarm-off"
        text: ""
        icon.icon.color: "red"
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        padding: 2
        anchors.leftMargin: 2
        iconSize: width
        visible: !bfa_range.visible
    }

    AlarmRangeText {
        id: bfa_range
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        anchors.leftMargin: 5
        enabled: false
        visible: enabled
        color: root.color
      //  minValue: dsAlarm.alarmRespSetting.respLow
      //  maxValue: dsAlarm.alarmRespSetting.respHigh
    }

    AlarmText {
        id: csi
        text: "--"
        anchors.centerIn: parent
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        minFontSize: minimumPixelSize + Math.round(
                         Math.sqrt(parent.width * 0.5 + parent.height * 0.5))
        color: root.color
        leftPadding: 5
        rightPadding: 8
        heightPadding: 0.36
        radius: 12
    }
    Column {
        spacing: 5
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        anchors.left: parent.left
        anchors.leftMargin: 100
        visible: true

        Row {
            spacing: 5
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                 id:txtwhiteimp
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("White Lead")+ mytrans.emptyString+" "
                font.family: QConst.T_FONT_ANTON
                color: whiteimp.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:whiteimp
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
        Row {
            spacing: 5
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                id:txtblackimp
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("Black Lead")+ mytrans.emptyString+" "
                font.family: QConst.T_FONT_ANTON
                color: blackimp.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:blackimp
                font.pixelSize:root.minimumPixelSize * (paramScale * 1.2)
                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }

    }

    Column {
        spacing: 5
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        anchors.left: parent.right
        anchors.leftMargin: -100
        visible: true

        Row {
            spacing: 5
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                 id:txtparam1
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("EMG")+ mytrans.emptyString+" "
                font.family: QConst.T_FONT_ANTON
                color: root.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:param1
                font.pixelSize: root.minimumPixelSize * (paramScale * 2)
                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
        Row {
            spacing: 5
            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                id:txtparam2
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("BS")+ mytrans.emptyString+" "
                font.family: QConst.T_FONT_ANTON
                color: root.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:param2
                font.pixelSize:root.minimumPixelSize * (paramScale * 2)
                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
        Row {
            spacing: 5

            Behavior on opacity {
                NumberAnimation {
                    duration: 100
                }
            }
            QText {
                id:txtparam3
                font.pixelSize: root.minimumPixelSize * (paramScale * 1.2)
                text: qsTr("SQI")+ mytrans.emptyString + " "
                font.family: QConst.T_FONT_ANTON
                color: root.color
                anchors.bottom: parent.bottom
            }
            QText {
                id:param3
                font.pixelSize:root.minimumPixelSize * (paramScale * 2)
                text: "--"
                font.family: QConst.T_FONT_ANTON
                color: root.color
            }
        }
    }

    Connections {
        target: dsBfa
       // enabled: root.enabled
        function onBfaResultChanged(value) {


            function updateImpTextAndColor(impVal, impItem) {
                if (impVal < 1) {
                    impItem.text = "<1 ko";
                    impItem.color = "yellow";
                } else if (impVal <= 4) {
                    impItem.text = impVal + " ko";
                    impItem.color = "yellow";
                } else if (impVal <= 10) {
                    impItem.text = impVal + " ko";
                    impItem.color = "red";
                } else {
                    impItem.text = ">10 ko";
                    impItem.color = "red";
                }
            }

                updateImpTextAndColor(value.blackImp, blackimp);
                updateImpTextAndColor(value.whiteImp, whiteimp);



            csi.text = value.csi
            param1.text = value.emg
            param2.text = value.bs
            param3.text = value.sqi
        }
    }
}
