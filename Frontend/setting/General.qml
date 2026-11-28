pragma Singleton

import Bedside.Io.Extra 1.15
import QtQuick 2.15
import "qrc:/qml/models"

QtObject {
    objectName: "VisualInstance"

    // Standby screen (QStandby) is shown while true, quick key (dock) Standby sets it, Resume Monitor button clears it
    property bool standby: false

    // auto NIBP that was running when standby started, started again on resume (manual/STAT measurement is not repeated)
    property bool nibpAutoBeforeStandby: false

    // all services except UI pause in standby (Backend sends it to SigProc, DB, Alarm, Recorder),
    // NIBP is stopped from UI (same as NIBP stop button) so cuff is not inflated in standby
    onStandbyChanged: {
        if (standby) {
            nibpAutoBeforeStandby = dsNibp.start && dsNibp.nibpSetting.interval === Enumerations.NIBP_INTERVL_AUTO
            if (dsNibp.start)
                dsNibp.start = false
        }

        dsDevice.deviceSetting.standby = standby

        if (!standby && nibpAutoBeforeStandby) {
            nibpAutoBeforeStandby = false
            dsNibp.start = true
        }
    }

    property var mainMenuBtn: VisualItemModel {
        QIconButton {
            icon.name: "poweroff"
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            defaultColor: "transparent"
            onClicked: {
                 dsDevice.requestPowerDialog()
            }
        }
    }

    property QtObject menu: QtObject {
        objectName: "Menu"
        property string icon: "main"
        property bool isMainMenu: true
        property bool opened: false
        property string name: ""
        property string currentTab: ""
        property int currentTabIndex: 0
        property var tabs: []
        property bool isRoleAdmin: false
        property bool showTab: tabs.length > 1 ? true : false
        onTabsChanged: showTab = tabs.length > 1 ? true : false
        property var model: VisualItemModel {}
        property var buttons: []
    }
}
