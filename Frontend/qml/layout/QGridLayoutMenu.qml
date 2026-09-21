import QtQuick.Layouts 1.15

QGridLayout {
    anchors.fill: parent
    anchors.margins: 15
    anchors.rightMargin: 145
    anchors.leftMargin: 145
    rows: 100
    columns: 100
    columnSpacing: 10
    rowSpacing: 10
  //  antialiasing: true
    property real columnSpan: columns / 6
    property real rowSpan: rows / 3.5
}
