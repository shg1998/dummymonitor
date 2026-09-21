import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/qml/extra"

Rectangle {
    id: root
    radius: 8
    height: parent.height / 2
    width: parent.width
    state: QConst.STATE_HIDE
    //antialiasing: true
    property int level: -1
    property bool loop: false
    property int ack: 0 //ACKNOWLEDGED_NONE
    property string text: ""
    onLevelChanged: {
        color = getColor(root.level)
        textID.color = textColorCallback(root.level)
    }
    function textColorCallback(LEVEL) {
        if (LEVEL === Enumerations.ALARM_COLOR_RED
                || LEVEL === Enumerations.ALARM_COLOR_GRAY) {
            return Colors.white
        } else
            return Colors.dark
    }
    function getColor(LEVEL) {
        switch (LEVEL) {
        case Enumerations.ALARM_COLOR_RED:
            return QConst.ALARM_COLOR_LEVEL_1
        case Enumerations.ALARM_COLOR_YELLOW:
            return QConst.ALARM_COLOR_LEVEL_2
        case Enumerations.ALARM_COLOR_CYAN:
            return QConst.ALARM_COLOR_LEVEL_3
        case Enumerations.ALARM_COLOR_GRAY:
            return QConst.ALARM_COLOR_LEVEL_4
        default:
            return "transparent"
        }
    }
    function format(SITUATION, MAX_VALUE, MIN_VALUE, TEXT) {
        if (SITUATION === -1) {
            return TEXT
        } else {
            let text = "%1 %2 %3"
            switch (SITUATION) {
            case Enumerations.ALARM_SITUATION_HIGH:
                return text.arg(TEXT).arg(">").arg(MAX_VALUE)
            case Enumerations.ALARM_SITUATION_LOW:
                return text.arg(TEXT).arg("<").arg(MIN_VALUE)
            }
        }
    }

    Image {
        id: loopID
        source: "qrc:/icons/iconpack/scalable/refresh.svg"
        cache: true
        anchors.left: parent.left
        anchors.leftMargin: 5
        width: 26
        height: 26
        sourceSize: Qt.size(26, 26)
        anchors.verticalCenter: parent.verticalCenter
        //antialiasing: true
        smooth: true
        visible: root.loop
        opacity: visible ? 1 : 0

        Behavior on opacity {
            OpacityAnimator {
                duration: 10
            }
        }
        ColorOverlay {
            //antialiasing: true
            anchors.fill: loopID
            source: loopID
            smooth: true
            color: textID.color
        }
    }

    Image {
        id: ackID
        source: "qrc:/icons/iconpack/scalable/check.svg"
        cache: true
        anchors.right: parent.right
        anchors.rightMargin: 5
        width: 23
        height: 23
        sourceSize: Qt.size(23, 23)
        anchors.verticalCenter: parent.verticalCenter
        //antialiasing: true
        smooth: true
        visible: (root.ack !== 0) ? true : false // ACKNOWLEDGED_NONE
        opacity: visible ? 1 : 0

        Behavior on opacity {
            OpacityAnimator {
                duration: 10
            }
        }
        ColorOverlay {
            //antialiasing: true
            smooth: true
            anchors.fill: ackID
            source: ackID
            color: textID.color
        }
    }

    QText {
        id: textID
        font.pixelSize: 22
        anchors.centerIn: parent
        text: qsTr(root.text)+mytrans.emptyString
        font.bold: true
        font.hintingPreference: Font.PreferFullHinting
    }
    states: [
        State {
            name: QConst.STATE_SHOW
            PropertyChanges {
                target: root
                height: root.parent.height / 2
                anchors.topMargin: 10
                opacity: 1
                scale: 1
            }
        },
        State {
            name: QConst.STATE_HIDE
            PropertyChanges {
                target: root
                height: 0
                anchors.topMargin: height * -2
                opacity: 0
                scale: 1
            }
        }
    ]
    transitions: [
        Transition {
            from: QConst.STATE_SHOW
            to: QConst.STATE_HIDE

            ParallelAnimation {
                NumberAnimation {
                    property: "height"
                    easing.type: Easing.InOutSine
                    duration: 50
                }
                NumberAnimation {
                    property: "opacity"
                    easing.type: Easing.InOutSine
                    duration: 50
                }
                NumberAnimation {
                    property: "anchors.topMargin"
                    easing.type: Easing.OutCirc
                    duration: 100
                }
            }
        },
        Transition {
            from: QConst.STATE_HIDE
            to: QConst.STATE_SHOW
            ParallelAnimation {
                NumberAnimation {
                    property: "height"
                    easing.type: Easing.InOutSine
                    duration: 50
                }
                NumberAnimation {
                    property: "opacity"
                    easing.type: Easing.InOutSine
                    duration: 50
                }
                NumberAnimation {
                    property: "anchors.topMargin"
                    easing.type: Easing.OutCirc
                    duration: 100
                }
            }
        }
    ]
}
