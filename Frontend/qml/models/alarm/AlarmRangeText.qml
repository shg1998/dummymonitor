import QtQuick 2.15
import "qrc:/qml/models"
import "qrc:/qml/style"

Column {
    id: root
    spacing: 5
    property string color: "red"
    property string maxValue: "--"
    property string minValue: "--"
    property bool isMinAlarm
    property bool isMaxAlarm
    property int levelMin: 1
    property int levelMax: 1
    property bool isMinfreez: false
    property bool isMaxfreez: false
    function triggered(isReady) {
        maxID.triggered(isReady)
        minID.triggered(isReady)
    }
    opacity: visible ? 1 : 0
    scale: visible ? 1 : 0.90
    property alias min: minID
    property alias max: maxID
//    Behavior on opacity {
//        NumberAnimation {
//            duration: 100
//        }
//    }
//    Behavior on scale {
//        NumberAnimation {
//            duration: 100
//        }
//    }

    AlarmText {
        id: maxID
        text: qsTr(maxValue) //=== "0" ? "--" : maxValue
        minFontSize: root.bigMode ? 35 : 20
        status: isMaxAlarm
        color: root.color
        alarmColor: getColor(levelMax)
        backgroundColor: Colors.theme.background
        borderColor: Colors.theme.foreground
        leftPadding: 5
        rightPadding: 8
        heightPadding: 0.1
        bold: false
        radius: 5
        freeze: isMaxfreez
    }

    AlarmText {
        id: minID
        text: qsTr(minValue) // === "0" ? "--" : minValue
        minFontSize: root.bigMode ? 35 : 20
        status: isMinAlarm
        color: root.color
        alarmColor: getColor(levelMin)
        backgroundColor: Colors.theme.background
        borderColor: Colors.theme.foreground
        leftPadding: 5
        rightPadding: 8
        heightPadding: 0.1
        bold: false
        radius: 5
        freeze: isMinfreez
    }
}
