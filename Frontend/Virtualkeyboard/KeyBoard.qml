import QtQuick 2.15
import QtQuick.VirtualKeyboard 2.15
import QtQuick.VirtualKeyboard.Settings 2.15
import "qrc:/qml/style"

InputPanel {
    id: keyboardPanel
    y: Qt.inputMethod.visible ? parent.height + height : parent.height
    property string defaultLanguage: "en_US"
    property int layoutMode: KeyBoard.SMALL
    scale: 0.9
    anchors.left: parent.left
    anchors.right: parent.right
  //  antialiasing: true
    visible: Qt.inputMethod.visible
    signal keyboardShowChanged(var status)
    signal reloadTheme
    onReloadTheme: {
        keyboard.style.keyboardSpaceKeyColor = Colors.theme.secondary
        keyboard.style.keyboardEnterKeyColor = Colors.theme.primary
        keyboard.style.keyboardCapsLockActiveColor = Colors.theme.foreground
        keyboard.style.keyboardBackgroundColor = Qt.darker(Colors.theme.foreground, 1.2)
        keyboard.style.keyboardKeysColor = Colors.theme.background
        keyboard.style.keyboardCapsLockActiveColor = Colors.theme.secondary
    }

    enum STATUS {
        SHOW,
        HIDDE
    }
    enum LAYOUTSIZE {
        LARGE,
        NORMAL,
        SMALL,
        FULL_SCREEN
    }
    function setLayoutSize(size) {
        switch (size) {
        case KeyBoard.LARGE:
            anchors.margins = parent.width * 0.18
            anchors.leftMargin = parent.width * 0.12
            break
        case KeyBoard.NORMAL:
            anchors.margins = parent.width * 0.22
            anchors.leftMargin = parent.width * 0.16
            break
        case KeyBoard.SMALL:
            anchors.margins = parent.width * 0.28
            anchors.leftMargin = parent.width * 0.22
            break
        case KeyBoard.FULL_SCREEN:
            anchors.margins = 0
            break
        }
        return anchors.margins
    }

    states: State {
        name: "visible"
        when: keyboardPanel.active
        PropertyChanges {
            target: keyboardPanel
            y: parent.height - keyboardPanel.height - 10
            scale: 1
        }
    }
    transitions: Transition {
        from: ""
        to: "visible"
        reversible: true
        ParallelAnimation {
            NumberAnimation {
                properties: "y"
                duration: 350
                easing.type: Easing.InCirc
            }
            NumberAnimation {
                properties: "scale"
                duration: 400
                easing.type: Easing.InCirc
            }
        }
    }

    Component.onCompleted: {
        VirtualKeyboardSettings.locale = defaultLanguage
        //        keyboard.style.keyboardBackground = null
        keyboard.style.selectionListBackground = null
        keyboard.style.fontFamily = "Ubuntu Condensed"
        InputContext.animating = true
        reloadTheme()
        setLayoutSize(layoutMode)
    }

    Connections {
        target: Qt.inputMethod
        function onVisibleChanged() {
            if (Qt.inputMethod.visible) {
                keyboardPanel.keyboardShowChanged(KeyBoard.SHOW)
                setLayoutSize(layoutMode)
            } else {
                keyboardPanel.keyboardShowChanged(KeyBoard.HIDDE)
                setLayoutSize(layoutMode)
            }
        }
    }
}
