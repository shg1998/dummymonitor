import QtQuick 2.15
import "qrc:/qml/models/widget"

Row {
    anchors.fill: parent
    spacing: 5
    leftPadding: 10
    topPadding: 15

    Column {
        spacing: 5
        QCBrightness {
            height: 200
        }
        QCRemote {}
        QAlarmVolume {
            width: 250
        }
    }
    Column {
        spacing: 5

        QTools {
            width: 220
            height: 150
        }
        QVolume {
            width: 220
        }
        QBattery {
            width: 220
        }

        QCCentral {}
    }
}
