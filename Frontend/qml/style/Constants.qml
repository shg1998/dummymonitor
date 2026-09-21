pragma Singleton

import QtQuick 2.15

QtObject {
    objectName: "Constants"
    property QtObject interval: QtObject {
        property int pressAndHold: 50
        property int min: 60 * 1000
        property int buffSize: 100
        property int btnCentral: 5000
        property int alarmPause: 10000
    }
}
