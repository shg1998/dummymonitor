import QtQuick 2.15
import Bedside.Io.Extra 1.15
import "qrc:/setting"

// Transparent touch layer over a page's chart area.
// WaveEngine draws the signals in its own window under this one, so a click here is mapped
// to the channel drawn at that point (same rects as WaveEngine/Layout/wavelayoutmanager.cpp)
// and opens that parameter's setting menu, same as its card.
MouseArea {
    id: root
    anchors.fill: parent
    enabled: QDeviceProperty.currentPage === page

    property int page: Enumerations.PAGE_NORMAL

    // WaveEngine: first channel top (window coordinates) and gap between channels
    readonly property int normalTop: 80
    readonly property int fullParameterTop: 75
    readonly property int channelGap: 5

    function boxHeight(key) {
        var value = QDeviceProperty[key]
        return value > 0 ? value : 0
    }

    function channels() {
        var list = [
                    { setting: EcgSetting,  height: boxHeight("boxHeightEcg") },
                    { setting: Spo2Setting, height: boxHeight("boxHeightSpo2") },
                    dsGas.isGas ? { setting: GasSetting,  height: boxHeight("boxHeightGas") }
                                : { setting: RespSetting, height: boxHeight("boxHeightResp") },
                    { setting: Ibp1Setting, height: boxHeight("boxHeightIBP1") }
                ]
        if (page === Enumerations.PAGE_FULL_PARAMETER)
            list.push({ setting: Ibp2Setting, height: boxHeight("boxHeightIBP2") })
        return list
    }

    function settingAt(windowY) {
        if (page === Enumerations.PAGE_ECG_FULLSCREEN)
            return EcgSetting

        var y = page === Enumerations.PAGE_FULL_PARAMETER ? fullParameterTop : normalTop
        var list = channels()
        for (var i = 0; i < list.length; ++i) {
            if (list[i].height <= 0)
                continue
            if (windowY >= y && windowY < y + list[i].height + channelGap)
                return list[i].setting
            y += list[i].height + channelGap
        }
        return null
    }

    onClicked: {
        var setting = settingAt(mapToItem(null, mouse.x, mouse.y).y)
        if (!setting)
            return
        menuOpener.setting = setting
        menuOpener.changemenu()
    }

    Item {
        // OpenMenu connects to its parent's clicked signal; menus are opened explicitly above
        signal clicked()
        OpenMenu {
            id: menuOpener
        }
    }
}
