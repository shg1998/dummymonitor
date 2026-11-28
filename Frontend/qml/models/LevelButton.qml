import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/style"
import Bedside.Io.Extra 1.15

Button {
    id: root
    onClicked: {

        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

        popupID.open()
    }
    font.pixelSize: 23
    implicitHeight: 45
    implicitWidth: 127
    padding: 5
    bgRadius: 8

    property var filter: [Enumerations.ALARM_LEVEL_1, Enumerations.ALARM_LEVEL_2, Enumerations.ALARM_LEVEL_3, Enumerations.ALARM_LEVEL_4]
    property var items: [{
            "color": QConst.ALARM_COLOR_LEVEL_1,
            "text": qsTr("High")+ mytrans.emptyString,
            "level": Enumerations.ALARM_LEVEL_1,
            "textColor": Color.white
        }, {
            "color": QConst.ALARM_COLOR_LEVEL_2,
            "text": qsTr("Med")+ mytrans.emptyString,
            "level": Enumerations.ALARM_LEVEL_2,
            "textColor": Color.dark
        }, {
            "color": QConst.ALARM_COLOR_LEVEL_3,
            "text": qsTr("Low")+ mytrans.emptyString,
            "level": Enumerations.ALARM_LEVEL_3,
            "textColor": Color.dark
        }, {
            "color": QConst.ALARM_COLOR_LEVEL_4,
            "text": qsTr("Prompt")+ mytrans.emptyString,
            "level": Enumerations.ALARM_LEVEL_4,
            "textColor": Color.white
        }]

    property alias popup: popupID
    signal selectionChanged
    property int currentSelection: 0

    function isInList(value) {
        return filter.indexOf(value) !== -1
    }

//    layer.enabled: true
//    layer.effect: QElevationEffect {
//        elevation: 2
//    }
    onCurrentSelectionChanged: {

        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
        var item = items.find(function (element) {
            return element.level === root.currentSelection
        })
        if (item !== undefined) {
            root.defaultColor = item.color
            root.pressedColor = item.color
            root.textColor = item.textColor
            root.text = item.text
        }
    }
    contentItem: Text {
        anchors.left: parent.left
        anchors.leftMargin: currentSelection === 3 ? 6 : 10
        verticalAlignment: Text.AlignVCenter
        horizontalAlignment: Text.AlignHCenter
        text: parent.text
        color: parent.textColor
        font.pixelSize: parent.font.pixelSize
        font.bold: parent.font.bold
        font.family: "Ubuntu Condensed"
        font.weight: Font.Black
        font.capitalization: Font.Capitalize
      //  antialiasing: true
    }

//    Behavior on currentSelection {
//        PropertyAnimation {
//            property: "textColor"
//            duration: 50
//        }
//    }
//    function getNextSelection() {
//        var currentIndex = filter.indexOf(currentSelection)
//        if (currentIndex !== -1) {
//            var nextIndex = (currentIndex + 1) % filter.length
//            currentSelection = filter[nextIndex]
//        } else {
//            currentSelection
//                    = filter[0] // If currentSelection is not in filter, start with the first item
//        }
//    }
//    QIconButton {
//        anchors.verticalCenter: parent.verticalCenter
//        anchors.right: parent.right
//        anchors.rightMargin: 3
//        enabled: filter.length === 1 ? false : true
//        opacity: enabled ? 1 : 0.6
//        width: parent.height * 0.85
//        height: parent.height * 0.8
//        radius: 5
//        icon.name: "caret-right"
//        icon.color: currentSelection === 3 ? Colors.theme.surface : Colors.white
//        defaultColor: currentSelection === 3 ? Colors.theme.primary : Colors.theme.action
//        pressedColor: defaultColor
//        onClicked: {
//            getNextSelection()
//        }
//        z: 1
//    }
    QPopOver {
        id: popupID
        width: root.width
        height: root.height //* (root.levels.length + 0.2)
        parent: root
        anchors.centerIn: parent
        backgroundColor: Colors.theme.action
        radius: 5

        // The four level choices (rectangles, texts and tap handlers) are created the first time the popup opens:
        // the app has 61 level buttons and none of these popups is open at startup.
        property bool contentWanted: false
        onAboutToShow: contentWanted = true

        contentItem: Loader {
            active: popupID.contentWanted

            sourceComponent: Column {
                width: parent.width
                height: parent.height
                spacing: 4

                Repeater {
                    model: root.items
                    delegate: Rectangle {
                        width: root.width * 0.8
                        height: root.height * 0.9
                        color: modelData.color
                      //  antialiasing: true
                        anchors.horizontalCenter: parent.horizontalCenter
                        border.color: Colors.theme.action
                        border.width: 1
                        radius: 8
                        enabled: root.isInList(modelData.level)
                        visible: enabled

                        Text {
                            anchors.centerIn: parent
                            font: root.font
                            text: modelData.text
                            color: modelData.textColor
                        }

                        TapHandler {
                            onTapped: {
                                popupID.close()
                                root.currentSelection = modelData.level
                                root.selectionChanged(modelData.level)
                            }
                        }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        var item = items.find(function (element) {
            return element.level === filter[currentSelection]
        })
        if (item !== undefined) {
            root.defaultColor = item.color
            root.pressedColor = item.color
            root.textColor = item.textColor
            root.text = item.text
        }
    }
}
