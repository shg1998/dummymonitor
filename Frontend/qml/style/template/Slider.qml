import QtQuick 2.15
import QtQuick.Templates 2.15 as T
import "qrc:/qml/style"
import "qrc:/qml/extra"

T.Slider {
    id: root
    value: 30
    from: 0
    to: 100
    width: 130
    height: 50
    stepSize: 1.0
    //antialiasing: true
    snapMode: Slider.SnapOnRelease
    live: false
    property int radius: 10
    property color backgroundColor: Colors.theme.mute
    property color borderColor: Colors.theme.mute
    // lowest selectable value; the bar can't be dragged below it (defaults to `from`)
    property real minimumValue: from
    readonly property real minimumPosition: to > from ? Math.max(0, Math.min(1, (minimumValue - from) / (to - from))) : 0
    readonly property real fillPosition: Math.max(visualPosition, minimumPosition)
    onValueChanged: {
        // increase() goes through the C++ setter, so a `value:` binding set by the user is kept
        while (value < minimumValue && value < to)
            increase()
    }
   // property color progressColor: Colors.theme.backgroundLight

    property alias progressBar: progressBarID
    background: Rectangle {
        x: root.leftPadding
        y: root.topPadding + root.availableHeight / 2 - height / 2
        //antialiasing: true
        width: parent.width
        height: parent.height
        radius: root.radius
        color: backgroundColor
        clip: true
        border.width: 5
        border.color: borderColor

        Rectangle {
            id: progressBarID
            width: root.fillPosition * parent.width - 10
            height: parent.height
            //antialiasing: true
            anchors {
                left: parent.left
                top: parent.top
                bottom: parent.bottom
                leftMargin: 5
                topMargin: 5
                bottomMargin: 5
            }
            color: "#9bf6ff"
            radius: root.radius
            Behavior on width {
                NumberAnimation {
                    duration: 50
                }
            }
        }
    }
}
