import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import QtGraphicalEffects 1.15
import QtQuick.Layouts 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/style"
import "qrc:/qml/extra"
import "qrc:/setting"

AbstractButton {
    id: root
    checkable: true
    property color defaultColor: Qt.darker(Colors.theme.foreground, 1.8)
    property color selectedColor: Colors.theme.primary
    property color iconColor: Colors.white
    property int iconTopMargin: 5
    property alias image: iconID
    property int iconSize: 42
    // size of the icon: iconSize, unless a button sets its own (the acknowledge button, bound to the button's width,
    // which is 0 until the button is laid out: a size of 0 must not reach sourceSize, an icon without sourceSize is
    // loaded at the natural size of its SVG)
    property int iconWidth: iconSize
    property int iconHeight: iconSize
    readonly property int _iconWidth: iconWidth > 0 ? iconWidth : iconSize
    readonly property int _iconHeight: iconHeight > 0 ? iconHeight : iconSize
  //  onWidthChanged: iconSize = Math.round(width * 0.38)


    text: qsTr("Dock Button")+ mytrans.emptyString
    icon.name: "home"
    scale: 1//index !== -1 ? 1 : 0
    z: 1

    onPressed: {
        if (!checkable) {
            textID.color = Colors.dark
            iconID.color = Colors.dark
        }
    }
    onReleased: {
        if (!checkable) {
            textID.color = iconColor
            iconID.color = iconColor
        }
    }
    onCanceled: {
            if (!checkable) {
                textID.color = iconColor
                iconID.color = iconColor
            }
        }
    contentItem: Column {
        anchors.fill: parent
        spacing: 4
        anchors.margins: 2
        anchors.topMargin: iconTopMargin
        Layout.preferredWidth: parent.width
        // An IconImage with the size set up front, not an IconLabel: the label's own image was loaded with other sizes
        // first (about 280 SVG renders of ~300 px for the 57 icons of the menu, 620 MB of image buffers copied and
        // colorized, ~1 s of memcpy while the menu is built). Here sourceSize is set before the first load.
        IconImage {
            id: iconID
            name: root.icon.name
            color: root.checked ? Colors.dark : root.iconColor
            scale: down ? 0.9 : 1
            width: root._iconWidth
            height: root._iconHeight
            sourceSize: Qt.size(root._iconWidth, root._iconHeight)
          //  antialiasing: true
            anchors.horizontalCenter: parent.horizontalCenter
        }

        QText {
            id: textID
            text: parent.parent.text
            anchors.left: parent.left
            anchors.right: parent.right
            width: parent.width
            elide: Text.ElideLeft
            font.pixelSize: 16
            scale: down ? 0.9 : 1
            horizontalAlignment: Text.Center
            LayoutMirroring.enabled: true
            wrapMode: Text.WordWrap
            font.capitalization: Font.Capitalize
            color: parent.parent.checked ? Colors.dark : iconColor
        }
    }

   // antialiasing: true
    background: Rectangle {
        anchors.fill: parent
      //  antialiasing: true
        radius: 10
        color: checkable ? parent.checked ? selectedColor : defaultColor : down ? defaultColor = selectedColor : defaultColor = Qt.darker(Colors.theme.foreground, 1.8)
        scale: down ? 0.9 : 1
        Behavior on color {
            ColorAnimation {
                duration: 200
            }
        }

        Behavior on scale {
            ScaleAnimator {
                duration: 100
            }
        }
    }
}
