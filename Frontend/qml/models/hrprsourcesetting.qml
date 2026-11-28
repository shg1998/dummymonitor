import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"

RowLayout {
    id: root

    height: 40

    Layout.fillWidth: true
    Layout.preferredHeight: 40

    function sync() {
        sourceChoice.currentIndex = dsEcg.ecgSetting.source
    }

    Component.onCompleted: sync()

    Connections {
        target: dsEcg

        function onEcgSettingChanged() {
            root.sync()
        }
    }

    Item {
        Layout.preferredWidth: 210
        Layout.preferredHeight: 40

        QText {
            anchors.verticalCenter: parent.verticalCenter

            text: qsTr("HR/PR Source") + mytrans.emptyString
        }
    }

    ComboBox {
        id: sourceChoice

        Layout.preferredWidth: 210
        font.pixelSize: 25

        model: QConverter.ecgHrSourceToList()

        property bool selectionHappened: false

        popup.onVisibleChanged: {
            if (popup.visible || !selectionHappened) {
                dsDevice.playeSound(3)
            }

            if (!popup.visible) {
                selectionHappened = false
            }
        }

        onActivated: {
            selectionHappened = true
            dsDevice.playeSound(3)

            dsEcg.ecgSetting.source = currentIndex
            dsEcg.emit_ecgSetting()

            SettingsManager.setValue(
                "ecg/source",
                currentIndex,
                "Ecg"
            )
        }
    }

    Item {
        Layout.fillWidth: true
    }
}
