import QSetting 1.0
import QtGraphicalEffects 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    ColumnLayout {
        anchors.fill: parent
        spacing: 24

        GridLayout {
            Layout.fillWidth: true
            columns: 2
            columnSpacing: 32
            rowSpacing: 24

            Text {
                text: "🏷️ Brand"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            ComboBox {
                id: brandCombo
                Layout.fillWidth: true
                Layout.maximumWidth: 300
                font.pixelSize: 15
                implicitHeight: 48
                model: ["trionara", "saadat", "pix"]
                currentIndex: 0

                background: Rectangle {
                    radius: 12
                    color: brandCombo.pressed ? currentPalette.inputPressed : (brandCombo.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                    border.color: brandCombo.activeFocus ? currentPalette.inputBorderFocus : currentPalette.inputBorder
                    border.width: brandCombo.activeFocus ? 2 : 1
                }

                contentItem: Text {
                    text: brandCombo.displayText
                    font: brandCombo.font
                    color: currentPalette.textPrimary
                    verticalAlignment: Text.AlignVCenter
                    leftPadding: 16
                    rightPadding: 32
                }

                onActivated: {
                 //   console.log("Brand selected:", brandCombo.currentText)
                }
            }

            Text {
                text: "⬆️ Upgrade"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            Button {
                id: upgradeButton
                implicitWidth: 150
                implicitHeight: 48

                background: Rectangle {
                    radius: 12
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: currentPalette.headerGradientStart }
                        GradientStop { position: 1.0; color: currentPalette.headerGradientEnd }
                    }
                    opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)

                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0
                        verticalOffset: 2
                        radius: 8
                        samples: 17
                        color: currentPalette.shadowDark
                        transparentBorder: true
                    }
                }

                contentItem: RowLayout {
                    spacing: 8
                    anchors.centerIn: parent

                    Text {
                        text: "Upgrade"
                        color: "white"
                        font.pixelSize: 15
                        font.bold: true
                    }
                    Text {
                        text: "▲"
                        color: "white"
                        font.pixelSize: 15
                        font.bold: true
                    }
                }

                onClicked: {
                  //  console.log("Upgrade clicked (placeholder)")
                    upgrade.start();
                }
            }

            Text {
                text: "♻ Factory Reset"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            Button {
                id: factoryResetButton
                implicitWidth: 150
                implicitHeight: 48

                background: Rectangle {
                    radius: 12
                    color: currentPalette.inputBackground
                    border.color: currentPalette.inputBorder
                    border.width: 1

                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0
                        verticalOffset: 2
                        radius: 8
                        samples: 17
                        color: currentPalette.shadowLight
                        transparentBorder: true
                    }
                }

                contentItem: RowLayout {
                    spacing: 8
                    anchors.centerIn: parent

                    Text {
                        text: "↻"
                        color: currentPalette.textPrimary
                        font.pixelSize: 18
                    }
                    Text {
                        text: "Factory Reset"
                        color: currentPalette.textPrimary
                        font.pixelSize: 15
                    }
                }

                onClicked: {
                  //  console.log("Factory Reset clicked (placeholder)")

                    upgrade.resetDatabase();
                }
            }
        }

        Item { Layout.fillHeight: true }
    }

    Popup {
        id: upgradeLogPopup
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        width: 420
        height: popupContent.implicitHeight + 60
        anchors.centerIn: parent

        property string popupMessage: ""
        property string popupType: "info"

        function getTypeColor() {
            switch(popupType) {
                case "success": return "#2ecc71"
                case "error":   return "#e74c3c"
                default:        return currentPalette.headerGradientStart
            }
        }
        function getTypeIcon() {
            switch(popupType) {
                case "success": return "✓"
                case "error":   return "⚠"
                default:        return "ℹ"
            }
        }

        Timer {
            id: autoCloseTimer
            interval: 4000
            repeat: false
            onTriggered: upgradeLogPopup.close()
        }

        onOpened: autoCloseTimer.start()
        onClosed: autoCloseTimer.stop()

        enter: Transition {
            NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 200 }
            NumberAnimation { property: "scale";   from: 0.92; to: 1; duration: 200; easing.type: Easing.OutBack }
        }
        exit: Transition {
            NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 150 }
            NumberAnimation { property: "scale";   from: 1; to: 0.92; duration: 150 }
        }

        background: Rectangle {
            color: currentPalette.cardBackground
            radius: 22
            border.color: currentPalette.inputBorder
            border.width: 1
            layer.enabled: true
            layer.effect: DropShadow {
                horizontalOffset: 0; verticalOffset: 12; radius: 32; samples: 65
                color: currentPalette.shadowDark
                transparentBorder: true
            }
        }

        contentItem: ColumnLayout {
            id: popupContent
            spacing: 20

            RowLayout {
                Layout.fillWidth: true
                spacing: 14

                Rectangle {
                    width: 48; height: 48; radius: 16
                    color: upgradeLogPopup.getTypeColor()
                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                        color: Qt.rgba(upgradeLogPopup.getTypeColor().r, upgradeLogPopup.getTypeColor().g, upgradeLogPopup.getTypeColor().b, 0.4)
                        transparentBorder: true
                    }
                    Text {
                        anchors.centerIn: parent
                        text: upgradeLogPopup.getTypeIcon()
                        font.pixelSize: 28
                        color: "white"
                    }
                }

                ColumnLayout {
                    spacing: 4
                    Text {
                        text: {
                            if (upgradeLogPopup.popupType === "success") return "Upgrade Successful"
                            if (upgradeLogPopup.popupType === "error")   return "Upgrade Error"
                            return "Upgrade Info"
                        }
                        font.pixelSize: 18
                        font.bold: true
                        color: currentPalette.textPrimary
                    }
                    Text {
                        text: "Upgrade process log"
                        font.pixelSize: 12
                        color: currentPalette.textSecondary
                    }
                }

                Item { Layout.fillWidth: true }

                Rectangle {
                    width: 32; height: 32; radius: 8
                    color: closeMa.pressed ? Qt.darker(currentPalette.inputBackground, 1.1) : (closeMa.containsMouse ? currentPalette.inputHover : "transparent")
                    border.color: closeMa.containsMouse ? currentPalette.inputBorder : "transparent"
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 120 } }

                    Text {
                        anchors.centerIn: parent
                        text: "✕"
                        font.pixelSize: 14
                        color: currentPalette.textSecondary
                    }
                    MouseArea {
                        id: closeMa
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: upgradeLogPopup.close()
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: currentPalette.inputBorder
            }

            Text {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: upgradeLogPopup.popupMessage
                font.pixelSize: 14
                color: currentPalette.textPrimary
                leftPadding: 8
                rightPadding: 8
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 8
                spacing: 12

                Item { Layout.fillWidth: true }

                Rectangle {
                    width: 100; height: 36; radius: 10
                    color: okMa.pressed ? Qt.darker(currentPalette.headerGradientStart, 1.2) : (okMa.containsMouse ? Qt.lighter(currentPalette.headerGradientStart, 1.1) : currentPalette.headerGradientStart)
                    opacity: 0.9
                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0; verticalOffset: 2; radius: 6; samples: 13
                        color: "#40000000"
                        transparentBorder: true
                    }
                    Text {
                        anchors.centerIn: parent
                        text: "OK"
                        color: "white"
                        font.bold: true
                        font.pixelSize: 13
                    }
                    MouseArea {
                        id: okMa
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: upgradeLogPopup.close()
                    }
                }
            }
        }
    }

    Connections {
        target: upgrade

        function onLogMessage(msg) {
            var lowerMsg = msg.toLowerCase()
            if (lowerMsg.indexOf("error") !== -1 || lowerMsg.indexOf("fail") !== -1)
                upgradeLogPopup.popupType = "error"
            else if (lowerMsg.indexOf("success") !== -1 || lowerMsg.indexOf("complete") !== -1)
                upgradeLogPopup.popupType = "success"
            else
                upgradeLogPopup.popupType = "info"

            upgradeLogPopup.popupMessage = msg
            upgradeLogPopup.open()
        }
    }
}
