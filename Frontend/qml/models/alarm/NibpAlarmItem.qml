import QtQuick 2.15
import "qrc:/qml/models"

// ALARM
Column {

    spacing: 5
    property string maxValue: 50
    property string minValue: 10
    property bool isMinAlarm
    property bool isMaxAlarm
    property int levelMin: 1
    property int levelMax: 1
    property bool isMinfreez: false
    property bool isMaxfreez: false

    AlarmText {
        id: maxID
        text: maxValue === "0" ? "--" : maxValue
        minFontSize: root.bigMode ? 35 : 25
        status: isMaxAlarm && dsAlarm.isReadyBlanking
        color: root.color
        alarmColor: getColor(levelMax)
        backgroundColor: Colors.theme.backgroundDark
        borderColor: Colors.theme.backgroundDarkPrimary
        font: QConst.T_FONT_DEFAULT
        leftPadding: 5
        rightPadding: 5
        heightPadding: 0.1
        bold: true
        radius: 5
        freeze: isMaxfreez
    }

    AlarmText {
        id: minID
        text: minValue === "0" ? "--" : minValue
        minFontSize: root.bigMode ? 35 : 25
        status: isMinAlarm && dsAlarm.isReadyBlanking
        color: root.color
        alarmColor: getColor(levelMin)
        backgroundColor: Colors.theme.backgroundDark
        borderColor: Colors.theme.backgroundDarkPrimary
        font: QConst.T_FONT_DEFAULT
        leftPadding: 5
        rightPadding: 5
        heightPadding: 0.1
        bold: true
        radius: 5
        freeze: isMinfreez
    }
}
