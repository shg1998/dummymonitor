pragma Singleton

import QtQuick 2.15
import Bedside.Io.Extra 1.15

QtObject {
    objectName: "Color"
    property int type: Enumerations.THEME_ROYAL
    property QtObject theme: royal
    property real contrast: 1
    property color success: Qt.darker("#28A745", 1.2)
    property color danger: Qt.darker("#DC3545", 1.2)
    property color warning: Qt.darker("#FFC107", 1.2)
    property color light: Qt.darker("#FFFFFF", 1.2)
    property color white: "#FFFFFF"
    property color black: "#000000"
    property color dark: "#302C42"

    property QtObject royal: QtObject {
        objectName: "ROYAL"
        property real _contrast: 1
        property color primary: setContrast("#4CC9F0", contrast)
        property color secondary: setContrast("#C3E1F8", contrast)
        property color background: setContrast("#0C0C10", contrast)
        property color foreground: setContrast(Qt.lighter("#211B2D",
                                                          1.1), contrast)
        property color action: setContrast(Qt.lighter("#2F2541", 1.1), contrast)
        property color mute: setContrast(Qt.darker("#2F2541", 1.6), contrast)
        property color surface: setContrast(Qt.lighter("#16121F",
                                                       1.2), contrast)
    }

    property QtObject navy: QtObject {
        objectName: "NAVY"
        property real _contrast: 1
        property color primary: setContrast("#ffbe0b", contrast)
        property color secondary: setContrast("#fcbf49", contrast)
        property color background: setContrast("#0C0C10", contrast)
        property color foreground: setContrast(Qt.lighter("#211B2D",
                                                          1.1), contrast)
        property color action: setContrast(Qt.lighter("#2F2541", 1.1), contrast)
        property color mute: setContrast(Qt.darker("#2F2541", 1.4), contrast)
        property color surface: setContrast(Qt.lighter("#16121F",
                                                       1.2), contrast)
    }

    property QtObject metro: QtObject {
        objectName: "METRO"
        property real _contrast: 1
        property color primary: setContrast("#fbe134", contrast)
        property color secondary: setContrast("#ffee99", contrast)
        property color background: setContrast("#0C0C10", contrast)
        property color foreground: setContrast(Qt.lighter("#211B2D",
                                                          1.1), contrast)
        property color action: setContrast(Qt.lighter("#2F2541", 1.1), contrast)
        property color mute: setContrast(Qt.darker("#2F2541", 1.4), contrast)
        property color surface: setContrast(Qt.lighter("#16121F",
                                                       1.2), contrast)
    }
    property QtObject coral: QtObject {
        objectName: "CORAL"
        property real _contrast: 1
        property color primary: setContrast("#C8233E", contrast)
        property color secondary: setContrast("#ea526f", contrast)
        property color background: setContrast("#0C0C10", contrast)
        property color foreground: setContrast(Qt.lighter("#211B2D",
                                                          1.1), contrast)
        property color action: setContrast(Qt.lighter("#2F2541", 1.1), contrast)
        property color mute: setContrast(Qt.darker("#2F2541", 1.4), contrast)
        property color surface: setContrast(Qt.lighter("#16121F",
                                                       1.2), contrast)
    }
    property QtObject solo: QtObject {
        objectName: "SOLO"
        property real _contrast: 1

        property color primary: setContrast("#fca311", contrast)
        property color secondary: setContrast("#f5cb5c", contrast)
        property color background: setContrast("#0C0C10", contrast)
        property color foreground: setContrast(Qt.lighter("#211B2D",
                                                          1.1), contrast)
        property color action: setContrast(Qt.lighter("#2F2541", 1.1), contrast)
        property color mute: setContrast(Qt.darker("#2F2541", 1.4), contrast)
        property color surface: setContrast(Qt.lighter("#16121F",
                                                       1.2), contrast)
    }
    function setTheme(type) {
        if (typeof '' === 'string') {
            switch (type) {
            case "ROYAL":
                theme = royal
                contrast = royal._contrast
                break
            case "METRO":
                theme = metro
                contrast = metro._contrast
                break
            case "SOLO":
                theme = solo
                contrast = solo._contrast
                break
            case "CORAL":
                theme = coral
                contrast = coral._contrast
                break
            case "NAVY":
                theme = navy
                contrast = navy._contrast
                break
            default:
                theme = royal
                contrast = royal._contrast
            }
        } else {

            switch (type) {
            case Enumerations.THEME_ROYAL:
                theme = royal
                contrast = royal._contrast
                break
            case Enumerations.THEME_METRO:
                theme = metro
                contrast = metro._contrast
                break
            case Enumerations.THEME_SOLO:
                theme = solo
                contrast = solo._contrast
                break
            case Enumerations.THEME_CORAL:
                theme = coral
                contrast = coral._contrast
                break
            case Enumerations.THEME_NAVY:
                theme = navy
                contrast = navy._contrast
                break
            default:
                theme = royal
                contrast = royal._contrast
            }
        }
    }
    function resetContrast(type) {

        if (typeof '' === 'string') {
            switch (type.toUpperCase()) {
            case "ROYAL":
                contrast = royal._contrast
                break
            case "METRO":
                contrast = metro._contrast
                break
            case "SOLO":
                contrast = solo._contrast
                break
            case "CORAL":
                contrast = coral._contrast
                break
            case "NAVY":
                contrast = navy._contrast
                break
            }
        } else {
            switch (type) {
            case Enumerations.THEME_ROYAL:
                contrast = royal._contrast
                break
            case Enumerations.THEME_METRO:
                contrast = metro._contrast
                break
            case Enumerations.THEME_SOLO:
                contrast = solo._contrast
                break
            case Enumerations.THEME_CORAL:
                contrast = coral._contrast
                break
            case Enumerations.THEME_NAVY:
                contrast = navy._contrast
                break
            }
        }
    }
    function transparency(color, value) {
        return String(color).replace("#", "#%1".arg(value))
    }
    function setContrast(color, contrast) {
        if (contrast === 1) {
            return color
        } else {
            if (contrast < 1) {
                return Qt.lighter(color, Math.abs(contrast))
            } else {
                return Qt.darker(color, Math.abs(contrast))
            }
        }
    }
}
