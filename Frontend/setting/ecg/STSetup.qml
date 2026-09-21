import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"

ObjectModel {
    id: parent
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 200
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("ST Analysis")+ mytrans.emptyString
            }
        }

        Item {
            width: 240
            height: parent.height
            Switch {
                id:_stAnalyze
                checked: stAnalyze
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    dsEcg.ecgSetting.stAnalyze  = stAnalyze = _stAnalyze.checked
                    dsEcg.emit_ecgSetting()

                    SettingsManager.setValue("ecg/st/stAnalyze",stAnalyze,"Ecg")

                }
            }
        }

        Item {
            width: 240
            height: parent.height
        }
        Item {
            width: 240
            height: parent.height
        }
    }
}
