import QtQuick 2.15
import QtQuick.Layouts 1.15

GridLayout {
    anchors.fill: parent
    rows: 16
    columns: 16
    anchors.bottomMargin: 5
  //  antialiasing: true

    property int index: 0
    property double colMulti: width / columns
    property double rowMulti: height / rows
    function prefWidth(item) {
        return colMulti * item.Layout.columnSpan
    }
    function prefHeight(item) {
        return rowMulti * item.Layout.rowSpan
    }
}
