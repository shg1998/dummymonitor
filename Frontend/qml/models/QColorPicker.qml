import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/style"

Button {
    id: root
    property var modelList: ["#0000ff", "#8a2be2", "#a52a2a", "#deb887", "#7fff00", "#d2691e", "#6495ed", "#dc143c", "#00ffff", "#b8860b", "#006400", "#bdb76b", "#8b008b", "#556b2f", "#ff8c00", "#9932cc", "#8fbc8f", "#483d8b", "#00ced1", "#1e90ff", "#228b22", "#ff00ff", "#ffd700", "#daa520", "#adff2f", "#cd5c5c", "#4b0082", "#7cfc00", "#32cd32", "#00ff00", "#0000cd", "#ff4500", "#ff0000", "#800080", "#ffff00", "#9acd32", "#ee82ee", "#00ff7f", "#ffffff", "#9400d3"]
    onClicked: {

        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

        _popup.open()
    }
    font.pixelSize: 20
    implicitHeight: 45
    implicitWidth: 90
    property int currentSelection: 0
    padding: 5
    property alias popup: _popup
    signal selectionChanged(var color)

    QIconButton {
        anchors.verticalCenter: parent.verticalCenter
        anchors.right: parent.right
        anchors.rightMargin: 2
        width: parent.height * 0.92
        height: parent.height * 0.92
        radius: 8
        icon.name: "caret-right"
        defaultColor: Color.theme.foreground
        pressedColor: Color.theme.foreground
        onClicked: {
            currentSelection = (currentSelection + 1) % root.modelList.length
            root.selectionChanged(root.modelList[currentSelection])

            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

        }
    }

    contentItem: Text {
        text: qsTr(parent.text)
        color: parent.textColor
        width: parent.width * 0.8
        anchors.leftMargin: 5
        font.pixelSize: 0
        font.bold: parent.font.bold
        font.family: "Ubuntu Condensed"
        font.weight: Font.Black
        horizontalAlignment: Text.AlignLeft
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WordWrap
        font.capitalization: Font.AllLowercase
        elide: Text.ElideLeft
      //  antialiasing: true
        visible: false
    }

    Behavior on defaultColor {

        ColorAnimation {
            easing.type: Easing.OutQuart
            duration: 500
        }
    }

    QPopOver {
        id: _popup
        width: 550
        parent: parent
        anchors.centerIn: parent
        backgroundColor: Colors.theme.background
        contentItem: GridLayout {
            id: gridLayout
            anchors.fill: parent
            columnSpacing: 2
            rowSpacing: 2
            rows: 7
            columns: 10
            anchors.left: parent.left
            anchors.leftMargin: 5
            anchors.topMargin: 5
            anchors.bottomMargin: 5
         //   antialiasing: true
            Repeater {
                model: root.modelList
                Rectangle {
                    width: _popup.width * 0.09
                    height: _popup.width * 0.09
                    //color: modelData
                 //   antialiasing: true
                    QMouseArea {
                        onClicked: {
                            _popup.close()
                            root.selectionChanged(modelData)

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        }
                    }
                    radius: 10
                }
            }
        }
    }
}
