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
        // alarm / QRS / key volume are set only in the Volume menu (setting/Volume.qml)
    }
    Column {
        spacing: 5

        QTools {
            width: 220
            height: 150
        }
        QBattery {
            width: 220
        }
        // the Central connection is always on (no button) : its state is shown by the icon of the action bar
    }
}
