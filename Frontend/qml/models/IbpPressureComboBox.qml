import QtQuick 2.15
import QtQuick.Controls 2.15 as Controls
import Bedside.Io.Extra 1.15

import "qrc:/qml/style"
import "qrc:/qml/style/template" as Style

Style.ComboBox {
    id: control

    property int pressureUnit: 0

    // model and currentValue contain the original mmHg values.
    unit: QConverter.ibpPressureUnitText(pressureUnit)

    displayText: currentIndex < 0
                 ? "--"
                 : QConverter.ibpPressureText(
                       Number(currentValue), pressureUnit)

    delegate: Controls.ItemDelegate {
        id: option

        width: ListView.view ? ListView.view.width : control.width
        height: 40
        enabled: !control.disabledValues.includes(modelData)

        background: Rectangle {
            color: option.down ? Colors.theme.secondary : "transparent"
            radius: 8
            opacity: option.enabled ? 1 : 0.5
        }

        contentItem: Text {
            text: QConverter.ibpPressureText(
                      Number(modelData), control.pressureUnit)

            color: control.highlightedIndex === index
                   ? Colors.dark : Colors.light

            font: control.font
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
            opacity: option.enabled ? 1 : 0.5
        }
    }
}
