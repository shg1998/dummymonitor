import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.Material 2.15
import QtQuick.Controls.Material.impl 2.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/qml/extra"

Item {
    id: root

    property int minFontSize: 50

    property bool status: false
    property bool freeze: false
    property bool dataExpired: false

    property int radius: 10

    property color color: "red"
    property color alarmColor: "red"

    property color backgroundColor: Colors.theme.background
    property color borderColor: Colors.theme.foreground

    property real heightPadding: 0.07
    property real leftPadding: 0
    property real rightPadding: 1.2

    property string text: "--"
    property string font: QConst.T_FONT_ANTON

    property alias bold: view.font.bold
 //   property alias animation: properties

    width: view.width
    height: view.height - (heightPadding * view.height)

    property bool blinkVisible: false

    readonly property color currentTextColor:
        blinkVisible ? textColorCallback(currentLevel) : color

    readonly property color currentBackgroundColor:
        blinkVisible ? alarmColor : "transparent"

    readonly property color currentBorderColor:
        blinkVisible ? borderColor : "transparent"

    readonly property int currentBorderWidth:
        blinkVisible ? 2 : 0

    property int currentLevel: Enumerations.ALARM_LEVEL_1

    function getColor(level)
    {
        currentLevel = level

        switch (level) {
        case Enumerations.ALARM_LEVEL_1:
            return QConst.ALARM_COLOR_LEVEL_1

        case Enumerations.ALARM_LEVEL_2:
            return QConst.ALARM_COLOR_LEVEL_2

        case Enumerations.ALARM_LEVEL_3:
            return QConst.ALARM_COLOR_LEVEL_3

        case Enumerations.ALARM_LEVEL_4:
            return QConst.ALARM_COLOR_LEVEL_4

        default:
            return "transparent"
        }
    }

    function textColorCallback(level)
    {
        if (level === Enumerations.ALARM_LEVEL_1
                || level === Enumerations.ALARM_LEVEL_4)
            return Colors.white

        return Colors.theme.background
    }

    function triggered(isReady)
    {
        var newVisible
            if (!status)   newVisible = false
            else if (freeze) newVisible = true
            else           newVisible = isReady

            if (blinkVisible !== newVisible)  // فقط وقتی واقعاً تغییر داشته
                blinkVisible = newVisible
    }

    QText {
        id: view

        z: 1

        anchors.centerIn: parent
        anchors.verticalCenter: parent.verticalCenter

     //   antialiasing: true

        text: root.text

        color: root.currentTextColor

        leftPadding: root.leftPadding
        rightPadding: root.rightPadding
        bottomPadding: 0.9

        font.family: root.font
        font.hintingPreference: Font.PreferFullHinting
        font.pixelSize: root.minFontSize
        font.letterSpacing: 1.2

        style: root.dataExpired ? Text.Outline : Text.Normal

        font.weight:
            root.dataExpired
            ? Font.Light
            : Font.Bold

        styleColor:
            root.dataExpired
            ? root.color
            : "transparent"
    }

    Rectangle {
        id: background

        anchors.fill: parent

      //  antialiasing: true

        radius: root.radius

        color: root.currentBackgroundColor

        border.color: root.currentBorderColor
        border.width: root.currentBorderWidth

        opacity: root.blinkVisible ? 1 : 0

//        Behavior on opacity {
//            OpacityAnimator {
//                duration: 10
//            }
//        }
    }

//    QtObject {
//        id: properties

//        property QtObject easing: QtObject {
//            property int show: Easing.Linear
//            property int hidde: Easing.Linear
//            property int duration: 10
//        }
//    }
}
