pragma Singleton

import QtQuick 2.15

QtObject {
    objectName: "Size"
    property QtObject screen: QtObject {
        property int width: 0
        property int height: 0
        property int dpi: 0
    }
    property QtObject menu: QtObject {
        property int width: screen.width * 0.5
        property int height: screen.height * 0.6

        property QtObject footer: QtObject {
            property int buttonWidth: menu.width * 0.12
            property int buttonHeight: menu.height * 0.08
        }

        property QtObject view: QtObject {
            property int width: 0
            property int height: 0
        }
    }

    property QtObject dockView: QtObject {
        property int width: screen.width * 0.65
        property int height: screen.height - 15
        property var position: {
            "X": 0,
            "y": 0
        }

        property QtObject smallBody: QtObject {
            property int width: screen.width * 0.65
            property int height: screen.height - 15
        }

        property QtObject largBody: QtObject {
            property int width: screen.width * 0.65
            property int height: screen.height - 15
        }
    }

    property QtObject header: QtObject {
        property int width: screen.width
        property int height: screen.height * 0.08
    }
    property QtObject patientView: QtObject {
        property int width: header.width * 0.13
        property int height: header.height * 0.75
    }
    property QtObject clockView: QtObject {
        property int width: header.width * 0.10
        property int height: header.height * 0.75
    }
    property QtObject notificationView: QtObject {
        property int height: header.height * 0.75
        property int width: header.width * 0.3
    }
    property QtObject alarmPauseView: QtObject {
        property int width: header.width * 0.065
        property int height: header.height * 0.8
    }
    property QtObject toastView: QtObject {
        property int width: header.width * 0.1
        property int height: header.height * 0.75
    }

    property QtObject msgDialog: QtObject {
        property int width: menu.width * 0.4
        property int height: menu.height * 0.4
    }

    property QtObject patientToolTipView: QtObject {
        property int width: screen.width * 0.28
        property int height: screen.height * 0.25
    }
}
