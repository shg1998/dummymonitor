import QtQuick 2.15
import QtGraphicalEffects 1.15

Item {
    id: effect

//    property var source
//    property int elevation: 0
//    property bool fullWidth: false
//    property bool fullHeight: false
//    property Item sourceItem: source ? source.sourceItem : null

//    // Simplified elevation mapping - much more efficient
//    readonly property real shadowOffset: Math.min(elevation * 0.5, 8)
//    readonly property real shadowBlur: Math.min(elevation * 1.5, 24)
//    readonly property real shadowOpacity: Math.min(0.15 + elevation * 0.02, 0.35)

//    // Single optimized shadow instead of three separate ones
//    DropShadow {
//        anchors.fill: parent
//        source: sourceItem
//        horizontalOffset: 0
//        verticalOffset: shadowOffset
//        radius: shadowBlur
//        samples: Math.min(shadowBlur * 2 + 1, 25) // Limit samples for performance
//        color: Qt.rgba(0, 0, 0, shadowOpacity)
//        cached: true // Important for performance
//        visible: elevation > 0 && sourceItem
//    }
}
