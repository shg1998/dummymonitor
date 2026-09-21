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
  //  onWidthChanged: iconSize = Math.round(width * 0.38)


    text: qsTr("Dock Button")+ mytrans.emptyString
    icon.name: "home"
    scale: 1//index !== -1 ? 1 : 0
    z: 1

    onPressed: {
        if (!checkable) {
            textID.color = Colors.dark
            iconID.icon.color = Colors.dark
        }
    }
    onReleased: {
        if (!checkable) {
            textID.color = iconColor
            iconID.icon.color = iconColor
        }
    }
    onCanceled: {
            if (!checkable) {
                textID.color = iconColor
                iconID.icon.color = iconColor
            }
        }
    Behavior on scale {
        ScaleAnimator {
            from: 0
            to: 1
            duration: 200
            easing {
                type: Easing.OutQuart
                amplitude: 10
                period: 3
            }
        }
    }
    contentItem: Column {
        anchors.fill: parent
        spacing: 4
        anchors.margins: 2
        anchors.topMargin: iconTopMargin
        Layout.preferredWidth: parent.width
        IconLabel {
            id: iconID
            display: AbstractButton.IconOnly
            icon.name: parent.parent.icon.name
            icon.color: parent.parent.checked ? Colors.dark : iconColor
            scale: down ? 0.9 : 1
            icon.width: root.iconSize
            icon.height: root.iconSize
          //  antialiasing: true
            anchors.horizontalCenter: parent.horizontalCenter
            font.bold: false

            Behavior on scale {
                ScaleAnimator {
                    duration: 100
                }
            }
            Behavior on icon.color {
                ColorAnimation {
                    duration: 120
                }
            }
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

            Behavior on scale {
                ScaleAnimator {
                    duration: 50
                }
            }
            Behavior on color {
                ColorAnimation {
                    duration: 50
                }
            }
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
