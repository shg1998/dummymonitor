import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Controls 1.4
import QtQuick.Shapes 1.7
import QtQuick.Controls.Material 2.15
import QtQuick.Controls.Material.impl 2.15

Shape {
    id: root
    width: 200
    height: 100
    vendorExtensionsEnabled: true
    //antialiasing: true
    smooth: true
//    layer.enabled: true
//    layer.samples: 4
//    layer.smooth: true
    property color color: "red"

    // set following properties to specify radius
    property real tlRadius: 0
    property real trRadius: 0
    property real brRadius: 0
    property real blRadius: 0

    ShapePath {
        strokeColor: "transparent"
        fillColor: root.color
        startX: 0
        startY: root.tlRadius

        PathArc {
            x: root.tlRadius
            y: 0
            radiusX: root.tlRadius
            radiusY: root.tlRadius
            useLargeArc: false
        }
        PathLine {
            x: root.width - root.trRadius
            y: 0
        }
        PathArc {
            x: root.width
            y: root.trRadius
            radiusX: root.trRadius
            radiusY: root.trRadius
            useLargeArc: false
        }
        PathLine {
            x: root.width
            y: root.height - root.brRadius
        }
        PathArc {
            x: root.width - root.brRadius
            y: root.height
            radiusX: root.brRadius
            radiusY: root.brRadius
            useLargeArc: false
        }
        PathLine {
            x: root.blRadius
            y: root.height
        }
        PathArc {
            x: 0
            y: root.height - root.blRadius
            radiusX: root.blRadius
            radiusY: root.blRadius
            useLargeArc: false
        }
        PathLine {
            x: 0
            y: root.tlRadius
        }
    }
}
