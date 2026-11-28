import QtQuick 2.15
import Bedside.Io.Extra 1.15
import QtQuick.Controls.impl 2.15
import QtGraphicalEffects 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/alarm"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"
import "qrc:/src/js/utilitis.js" as JSUtils

Item {
    id: root
    enabled: false
    width: parent.width
    height: parent.height
    property QtObject setting//: ibpchannel === Enumerations.IBP_CHANNEL_1 ? Ibp1Setting : Ibp2Setting
    property int  ibpchannel: Enumerations.IBP_CHANNEL_1
    property int minimumPixelSize: 90
    property int systolicLabelGap: -1
    property bool compactMeanAlarmRange: false

    property bool fitPressureLayout: false
    property bool fixedPressureLabelWidth: false
    property int pressureLabelBaseFontSize: 0
    property int pressureLayoutGap: 4

    property int ppvHorizontalOffset: 0
    property real ppvFontScale: 1.0

    property bool centerPressureRow: false
    property real pressurePairSideSpace: pressureFontSideSpace

    readonly property bool pressurePairEmpty:
        (QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
         || QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN)
        && sysDiaRow.visible
        && root.pressureValuesEmpty

    readonly property string pressureFontSample:
        root.pressureText(300).replace(/[0-9]/g, "8")

    property real pressureFontSideSpace:
        Math.max(72, Math.round(width * 0.14))

    readonly property real pressureFontAvailableWidth: {
        var side = pressurePairSideSpace  + 10

        var left = systolicLabelGap >= 0
                ? Math.max(side,
                           param_name.x + param_name.width
                           + Math.max(0, systolicLabelGap))
                : side

        return Math.max(1, width - left - side)
    }

    readonly property int fixedMeanFontSize: {
        var padding = mean.leftPadding + mean.rightPadding
                    + 2 * meanRow.spacing

        var ratio = Math.min(
                    1,
                    Math.max(1, width - 2 * pressureFontSideSpace - padding)
                    / Math.max(1, meanFontMeasure.implicitWidth),
                    Math.max(1, height - 2 * pressureLayoutGap)
                    / Math.max(1, meanFontMeasure.implicitHeight))

        return Math.max(1, Math.floor(
                            pixelSize
                            * (ratio < 1 ? ratio * 0.97 : 1)))
    }

    readonly property int fixedPpvFontSize: {
        var base = Math.max(
                    10,
                    Math.round(minimumPixelSize * 0.30 * ppvFontScale))

        var ratio = Math.min(
                    1,
                    Math.max(1, ppvRow.width - 2)
                    / Math.max(1, ppvFontMeasure.implicitWidth),
                    Math.max(1, ppvRow.height - 2)
                    / Math.max(1, ppvFontMeasure.implicitHeight))

        return Math.max(1, Math.floor(
                            base
                            * (ratio < 1 ? ratio * 0.97 : 1)))
    }

    QText {
        id: meanFontMeasure
        visible: false

        text: "(" + root.pressureFontSample + ")"

        font.family: QConst.T_FONT_ANTON
        font.pixelSize: root.pixelSize
        font.weight: Font.Bold
        font.letterSpacing: 1.2
    }

    QText {
        id: ppvFontMeasure
        visible: false

        text: "%PPV 888"

        font.family: QConst.T_FONT_ANTON
        font.pixelSize: Math.max(
                            10,
                            Math.round(root.minimumPixelSize
                                       * 0.30 * root.ppvFontScale))
        font.letterSpacing: 1.2
    }


property real pressureLayoutLabelWidth: 0
    property int pressureLayoutPairFont: 1
    property int pressureLayoutMeanFont: 1

    property real pressureLayoutPairX: 0
    property real pressureLayoutPairY: 0
    property real pressureLayoutMeanX: 0
    property real pressureLayoutMeanY: 0

    readonly property string pressureLayoutInputs: [
        fitPressureLayout, fixedPressureLabelWidth, width, height, pressureUnit, sys.enabled,
        sys.text, dia.text, mean.text, pixelSize,

        param_name.x, param_name.y,
        param_name.width, param_name.height,
        pressureLabelBaseFontSize, param_name.textScale,
        param_name.leftPadding, param_name.rightPadding,

        sys_range.visible, sys_range.x, sys_range.y,
        sys_range.width, sys_range.height,

        dia_range.visible, dia_range.x, dia_range.y,
        dia_range.width, dia_range.height,

        sysOffIcon.visible, sysOffIcon.x, sysOffIcon.y,
        sysOffIcon.width, sysOffIcon.height,

        diaOffIcon.visible, diaOffIcon.x, diaOffIcon.y,
        diaOffIcon.width, diaOffIcon.height,

        mean_range.visible, mean_range.width,
        mean_range.height, mean_range.scale,

        meanOffIcon.width, meanOffIcon.height,
        pressureLayoutGap,

        ppvRow.visible, ppvRow.x, ppvRow.width
    ].join("|")

    onPressureLayoutInputsChanged: {
        if (fitPressureLayout)
            Qt.callLater(root.updatePressureLayout)
    }

    function measurePressureText(probe, size) {
        probe.font.pixelSize = Math.max(1, size)
        probe.forceLayout()

        return {
            w: probe.implicitWidth,
            h: probe.implicitHeight
        }
    }

    function largestPressureFont(limit, fits) {
        var low = 1
        var high = Math.max(1, Math.floor(limit))

        while (low < high) {
            var size = Math.ceil((low + high) / 2)

            if (fits(size))
                low = size
            else
                high = size - 1
        }

        return low
    }

    function meanPressureSize(size) {
        var number = measurePressureText(meanMeasure, size)
        var open = measurePressureText(openMeasure, size)
        var close = measurePressureText(closeMeasure, size)

        return {
            w: open.w + meanRow.spacing
               + number.w + mean.leftPadding + mean.rightPadding
               + meanRow.spacing + close.w,

            h: Math.max(open.h, close.h, number.h + 0.9),

            inkH: (number.h + 0.9) * (1 - mean.heightPadding),

            numberCenter: open.w + meanRow.spacing
                          + (number.w + mean.leftPadding
                             + mean.rightPadding) / 2
        }
    }

    function pairPressureSize(size) {
        var systolic = measurePressureText(sysMeasure, size)
        var diastolic = measurePressureText(diaMeasure, size)
        var slash = measurePressureText(slashMeasure, size)

        var sysWidth = systolic.w + sys.leftPadding + sys.rightPadding

        return {
            w: sysWidth + sysDiaRow.spacing
               + slash.w + sysDiaRow.spacing
               + diastolic.w + dia.leftPadding + dia.rightPadding,

            h: Math.max(slash.h, systolic.h + 0.9, diastolic.h + 0.9),

            inkH: Math.max(
                (systolic.h + 0.9) * (1 - sys.heightPadding),
                (diastolic.h + 0.9) * (1 - dia.heightPadding)),

            slashCenter: sysWidth + sysDiaRow.spacing + slash.w / 2
        }
    }

    function centeredPressureX(rowWidth) {
        if (!sysDiaRow.visible)
            return 0

        var gap = Math.max(2, pressureLayoutGap)
        var rowY = sys_dia_Col.y + sysDiaRow.y
        var top = rowY + Math.min(sys.y, dia.y)
        var bottom = rowY + Math.max(sys.y + sys.height, dia.y + dia.height)
        var left = gap
        var right = width - gap - rowWidth

        function crosses(item, low, high) {
            return item.y < high + gap
                    && item.y + item.height > low - gap
        }

        if (crosses(param_name, top, bottom))
            left = Math.max(left, param_name.x + param_name.width + gap)
        if (crosses(sys_range, top, bottom))
            left = Math.max(left, sys_range.x + sys_range.width + gap)
        if (crosses(dia_range, top, bottom))
            right = Math.min(right, dia_range.x - gap - rowWidth)
        if (crosses(sysOffIcon, top, bottom))
            left = Math.max(left, sysOffIcon.x + sysOffIcon.width + gap)
        if (crosses(diaOffIcon, top, bottom))
            right = Math.min(right, diaOffIcon.x - gap - rowWidth)

        var meanY = sys_dia_Col.y + meanRow.y
        var rangeTop = meanY + mean_range.parent.y + mean_range.y
        var iconTop = meanY + meanOffIcon.parent.y + meanOffIcon.y
        var lowerTop = Math.min(meanY + mean.y, rangeTop, iconTop)
        var lowerBottom = Math.max(
                    meanY + mean.y + mean.height,
                    rangeTop + mean_range.height,
                    iconTop + meanOffIcon.height)

        var lowerLeft = gap
        var lowerRight = width - gap

        if (ppvRow.visible && crosses(ppvRow, lowerTop, lowerBottom))
            lowerLeft = Math.max(lowerLeft, ppvRow.x + ppvRow.width + gap)
        if (crosses(sys_range, lowerTop, lowerBottom))
            lowerLeft = Math.max(lowerLeft, sys_range.x + sys_range.width + gap)
        if (crosses(dia_range, lowerTop, lowerBottom))
            lowerRight = Math.min(lowerRight, dia_range.x - gap)
        if (crosses(sysOffIcon, lowerTop, lowerBottom))
            lowerLeft = Math.max(lowerLeft, sysOffIcon.x + sysOffIcon.width + gap)
        if (crosses(diaOffIcon, lowerTop, lowerBottom))
            lowerRight = Math.min(lowerRight, diaOffIcon.x - gap)

        var side = Math.max(
                    mean_range.width + mean_range.anchors.rightMargin,
                    meanOffIcon.width + meanOffIcon.anchors.rightMargin)

        left = Math.max(
                    left,
                    lowerLeft + side + meanRow.width
                    + dia.rightPadding - rowWidth)

        right = Math.min(
                    right,
                    lowerRight + dia.rightPadding - rowWidth)

        return Math.max(left, Math.min((width - rowWidth) / 2, right))
                - sys_dia_Col.x
    }

    function updatePressureLayout() {
        if (!fitPressureLayout || width <= 0 || height <= 0)
            return

        var gap = pressureLayoutGap

        labelNameMeasure.text = param_name.largText

        var name = measurePressureText(
                    labelNameMeasure, param_name.font.pixelSize)

        var unit = measurePressureText(
                    labelUnitMeasure,
                    Math.round(param_name.font.pixelSize * param_name.textScale))

        pressureLayoutLabelWidth = Math.ceil(
                    name.w + unit.w
                    + param_name.leftPadding + param_name.rightPadding + 4)

        var bottom = height - gap

        var top = gap

        var meanSideWidth = mean_range.visible
                ? mean_range.width * mean_range.scale + gap
                : meanOffIcon.width + gap

        var meanSideHeight = mean_range.visible
                ? mean_range.height * mean_range.scale
                  + 2 * Math.abs(mean_range.anchors.verticalCenterOffset)
                : meanOffIcon.height

        var pairSizes = {}
        var meanSizes = {}

        function pairSizeAt(size) {
            if (pairSizes[size] === undefined)
                pairSizes[size] = pairPressureSize(size)

            return pairSizes[size]
        }

        function meanSizeAt(size) {
            if (meanSizes[size] === undefined)
                meanSizes[size] = meanPressureSize(size)

            return meanSizes[size]
        }

        function arrangement(size) {
            var meanSize = sys.enabled
                    ? Math.max(1, Math.round(size * 0.6)) : size

            var m = meanSizeAt(meanSize)
            var groupHeight = Math.max(m.inkH, meanSideHeight)

            var groupTop = sys.enabled
                    ? bottom - groupHeight
                    : top + (bottom - top - groupHeight) / 2

            var groupBottom = groupTop + groupHeight
            var left = gap
            var right = width - gap

            function crosses(item) {
                return item.visible
                        && item.y < groupBottom + gap
                        && item.y + item.height > groupTop - gap
            }

            if (crosses(param_name))
                left = Math.max(
                            left, param_name.x + param_name.width + gap)

            if (crosses(sys_range))
                left = Math.max(
                            left, sys_range.x + sys_range.width + gap)

            if (crosses(dia_range))
                right = Math.min(right, dia_range.x - gap)

            if (crosses(sysOffIcon))
                left = Math.max(
                            left, sysOffIcon.x + sysOffIcon.width + gap)

            if (crosses(diaOffIcon))
                right = Math.min(right, diaOffIcon.x - gap)

            if (ppvRow.visible)
                left = Math.max(
                            left,
                            ppvRow.x + ppvRow.width + gap)

            var meanY = groupTop + (groupHeight - m.h) / 2

            var meanX = (width - m.w) / 2

            var pairY = 0
            var pairX = gap
            var p = null

            var fits = m.w + meanSideWidth <= right - left
                    && groupHeight <= bottom - top

            if (sys.enabled) {
                p = pairSizeAt(size)

                var rowGap = Math.max(
                            -25,
                            gap + (p.inkH + Math.max(m.inkH, meanSideHeight)
                                   - p.h - m.h) / 2)

                pairY = meanY - rowGap - p.h

                var pairRight = width - gap

                function crossesPair(item) {
                    return item.visible
                            && item.y < pairY + p.h + gap
                            && item.y + item.height > pairY - gap
                }

                if (crossesPair(param_name))
                    pairX = Math.max(
                                pairX,
                                param_name.x + param_name.width + gap)

                if (crossesPair(sys_range))
                    pairX = Math.max(
                                pairX,
                                sys_range.x + sys_range.width + gap)

                if (crossesPair(dia_range))
                    pairRight = Math.min(pairRight, dia_range.x - gap)

                if (crossesPair(sysOffIcon))
                    pairX = Math.max(
                                pairX,
                                sysOffIcon.x + sysOffIcon.width + gap)

                if (crossesPair(diaOffIcon))
                    pairRight = Math.min(pairRight, diaOffIcon.x - gap)

                pairX = width
                        - root.pressureFontSideSpace - 10 - p.w

                meanX = pairX + p.w
                        - dia.rightPadding - m.w

                fits = fits
                        && p.w <= pairRight - pairX
                        && pairY + (p.h - p.inkH) / 2 >= gap
            }

            fits = fits
                    && meanX - meanSideWidth >= left
                    && meanX + m.w <= right

            return {
                fits: fits,
                meanSize: meanSize,
                meanY: meanY,
                meanX: meanX,
                pairX: pairX,
                pairY: pairY
            }
        }

        var size = sysDiaRow.visible
                ? root.fittedPressureFontSize
                : root.fixedMeanFontSize


        var result = arrangement(size)

        if (centerPressureRow && sysDiaRow.visible) {
            sysMeasure.text = pressureFontSample
            diaMeasure.text = pressureFontSample

            var reference = pairPressureSize(size)

            var limit = measurePressureText(
                        diaMeasure,
                        Math.max(dia_range.max.minFontSize,
                                 dia_range.min.minFontSize))

            var padding = Math.max(
                        dia_range.max.leftPadding + dia_range.max.rightPadding,
                        dia_range.min.leftPadding + dia_range.min.rightPadding)

            var alarmEdge = width - dia_range.anchors.rightMargin
                            - limit.w - padding - gap

            sysMeasure.text = sys.text
            diaMeasure.text = dia.text
            sysMeasure.font.pixelSize = size
            diaMeasure.font.pixelSize = size

            var inkTop = result.pairY + (reference.h - reference.inkH) / 2
            var labelEdge = param_name.x + param_name.width + gap

            if (inkTop < param_name.y + param_name.height + gap
                    && labelEdge + reference.w > alarmEdge) {
                var upperTop = Math.min(sys_range.y, dia_range.y)
                               - gap - reference.inkH

                if (upperTop >= gap)
                    result.pairY = upperTop - (reference.h - reference.inkH) / 2
            }
        }

        pressureLayoutPairFont = size
        pressureLayoutMeanFont = result.meanSize

        pressureLayoutPairX = result.pairX
        pressureLayoutPairY = result.pairY

        pressureLayoutMeanX = result.meanX
        pressureLayoutMeanY = result.meanY
    }

    QText {
        id: sysMeasure
        visible: false
        text: sys.text
        font.family: sys.font
        font.weight: Font.Bold
        font.hintingPreference: Font.PreferFullHinting
    }

    QText {
        id: diaMeasure
        visible: false
        text: dia.text
        font.family: dia.font
        font.weight: Font.Bold
        font.hintingPreference: Font.PreferFullHinting
    }

    QText {
        id: slashMeasure
        visible: false
        text: sysDiaSlash.text
        font.family: sysDiaSlash.font.family
    }

    QText {
        id: meanMeasure
        visible: false
        text: mean.text
        font.family: mean.font
        font.weight: Font.Bold
        font.hintingPreference: Font.PreferFullHinting
    }

    QText {
        id: openMeasure
        visible: false
        text: "("
        font.family: QConst.T_FONT_ANTON
    }

    QText {
        id: closeMeasure
        visible: false
        text: ")"
        font.family: QConst.T_FONT_ANTON
    }

    QText {
        id: labelNameMeasure
        visible: false
        textFormat: Text.RichText
        font.family: param_name.font.family
        font.weight: Font.ExtraBold
    }

    QText {
        id: labelUnitMeasure
        visible: false
        textFormat: Text.RichText
        text: root.fixedPressureLabelWidth
              ? "cmH\u2082O" : param_name.smallText
        font.bold: true
    }

    readonly property bool pressureValuesEmpty:
        sys.text === "--" && dia.text === "--" && mean.text === "--"

    property bool alightmentCenter:
        !sys.enabled || (systolicLabelGap >= 0 && pressureValuesEmpty)

    readonly property bool systolicBesideLabel:
        systolicLabelGap >= 0 && sys.enabled && !alightmentCenter

    property int lablePixelSize: minimumPixelSize * 0.19
    property int lableWidth: width * 0.20
    property int lableheight: 27//parent.height * 0.17
    property int alarmMinPixelSize: root.minimumPixelSize / 3.5
    property int ppvbuttomMargin: 5
    property int pixelSize: minimumPixelSize + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))

    property alias label: param_name
    property int alarmMargin: 10
    property int alarmBottomMargin: 10
    property bool longPressed: false

    property color color: ibpchannel === Enumerations.IBP_CHANNEL_1 ? QConst.IBP1_COLOR : QConst.IBP2_COLOR
    property bool bigMode: false


    readonly property int pressureBaseFontSize:
        minimumPixelSize + Math.round(
            Math.sqrt(Math.max(0, width * 0.4 + height * 0.4)))

    readonly property real pressureLeftReserved:
        sys_range.visible
        ? sys_range.x + sys_range.width
        : (bigMode ? 42 : 32)

    readonly property real pressureRightReserved:
        dia_range.visible
        ? width - dia_range.x
        : (bigMode ? 44 : 34)

    readonly property real pressureRowStartX:
        Math.max(
            pressureLeftReserved + 10,
            param_name.x + param_name.width
            + Math.max(0, systolicLabelGap))

    readonly property real pressureAvailableWidth:
        systolicBesideLabel
        ? Math.max(
              1,
              width - pressureRightReserved - 10 - pressureRowStartX)
        : Math.max(
              1,
              width - 2 * (
                  Math.max(pressureLeftReserved, pressureRightReserved) + 10))

    readonly property int fittedPressureFontSize: {
        var padding = sys.leftPadding + sys.rightPadding
                    + dia.leftPadding + dia.rightPadding
                    + 2 * sysDiaRow.spacing + 8

        var available = Math.max(
                    1, pressureFontAvailableWidth - padding)

        var ratio = Math.min(
                    1,
                    available
                    / Math.max(1, pressureTextMeasure.implicitWidth))

        return Math.max(1, Math.floor(
                            pressureBaseFontSize
                            * (ratio < 1 ? ratio * 0.97 : 1)))
    }

    QText {
        id: pressureTextMeasure
        visible: false

        text: root.pressureFontSample
              + " / " + root.pressureFontSample

        font.family: sys.font
        font.pixelSize: root.pressureBaseFontSize
        font.weight: Font.Bold
        font.letterSpacing: 1.2
        font.hintingPreference: Font.PreferFullHinting
    }



    property bool enabledIbp1_sys: dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
    property bool enabledIbp1_dia: dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
    property bool enabledIbp1_mean: dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)
    property bool enabledIbp2_sys: dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
    property bool enabledIbp2_dia: dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
    property bool enabledIbp2_mean: dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)


    property bool sysAlarmHighEnabled: false
    property bool sysAlarmHighBlink: false
    property int sysAlarmHighLevel: -1
    property bool sysAlarmLowEnabled: false
    property bool sysAlarmLowBlink: false
    property int sysAlarmLowLevel: -1

    property bool diaAlarmHighEnabled: false
    property bool diaAlarmHighBlink: false
    property int diaAlarmHighLevel: -1
    property bool diaAlarmLowEnabled: false
    property bool diaAlarmLowBlink: false
    property int diaAlarmLowLevel: -1

    property bool meanAlarmHighEnabled: false
    property bool meanAlarmHighBlink: false
    property int meanAlarmHighLevel: -1
    property bool meanAlarmLowEnabled: false
    property bool meanAlarmLowBlink: false
    property int meanAlarmLowLevel: -1


    property int pressureUnit:
        ibpchannel === Enumerations.IBP_CHANNEL_1
        ? dsIbp.ibp1Setting.unit : dsIbp.ibp2Setting.unit

    property int rawSysMmHg: QConst.T_IBP_BLANK_NUMBER
    property int rawDiaMmHg: QConst.T_IBP_BLANK_NUMBER
    property int rawMeanMmHg: QConst.T_IBP_BLANK_NUMBER

    function pressureText(value) {
        if (value === QConst.T_IBP_BLANK_NUMBER
                || value === QConst.T_IBP_INVALID_NUMBER)
            return "--"

        return QConverter.ibpPressureText(Number(value), pressureUnit)
    }


    Component.onCompleted: {
        root.setting = ibpchannel === Enumerations.IBP_CHANNEL_1 ? Ibp1Setting : Ibp2Setting//resolveSetting(ibpchannel)
    }
    function resolveSetting(channel) {
        return channel === Enumerations.IBP_CHANNEL_1 ? Ibp1Setting : Ibp2Setting
    }
    QMouseArea {
        id: mouseAreaID
        OpenMenu {
            longPressedMode: true
            setting: root.setting
        }
        pressAndHoldInterval: Constants.interval.pressAndHold
        onLongPressedChanged: root.longPressed = longPressed
    }

    QParamLable {
        id: param_name

        minimumPixelSize: root.lablePixelSize
        backgroundColor: root.color

        width: root.fitPressureLayout
               ? Math.max(root.lableWidth, root.pressureLayoutLabelWidth)
               : root.lableWidth

        height: root.lableheight

        font.pixelSize: root.pressureLabelBaseFontSize > 0
                        ? root.pressureLabelBaseFontSize
                        : root.lablePixelSize + Math.round(
                              Math.sqrt(root.width * 0.25 + root.height * 0.25))

        textFormat: Text.RichText

        largText: "IBP<span style='font-size: "
                  + Math.max(1, Math.round(param_name.font.pixelSize * 0.7))
                  + "px;'>"
                  + (root.ibpchannel === Enumerations.IBP_CHANNEL_1
                     ? "1" : "2")
                  + "</span>"

        smallText: QConverter.ibpPressureUnitText(root.pressureUnit)
                   .replace("H2O", "H\u2082O")

        textScale: 0.7
    }
    QIconLabel {
        id: diaOffIcon
        height: param_name.height
        width: bigMode ? 40 : 30
        enabled: true
        icon.icon.name: "/alarm/alarm-off"
        text: ""
        icon.icon.color: "red"
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        padding: 2
        anchors.rightMargin: 4
        iconSize: width
        visible: sysDiaRow.visible
                 && (ibpchannel === Enumerations.IBP_CHANNEL_1
                     ? !enabledIbp1_dia : !enabledIbp2_dia)
    }

    QIconLabel {
        id: sysOffIcon
        height: param_name.height
        width: bigMode ? 40 : 30
        enabled: true
        icon.icon.name: "/alarm/alarm-off"
        text: ""
        icon.icon.color: "red"
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 0
        padding: 2
        anchors.leftMargin: 2
        iconSize: width
        visible: sysDiaRow.visible
                 && (ibpchannel === Enumerations.IBP_CHANNEL_1
                     ? !enabledIbp1_sys : !enabledIbp2_sys)
    }

    AlarmRangeText {
        id: sys_range
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ?
                     [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(dsIbp.ibp1Setting.label) && enabledIbp1_sys :
                     [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(dsIbp.ibp2Setting.label) && enabledIbp2_sys
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        minValue: root.pressureText(
            ibpchannel === Enumerations.IBP_CHANNEL_1
            ? dsAlarm.alarmIbp1Setting.ibpSYSLow
            : dsAlarm.alarmIbp2Setting.ibpSYSLow)

        maxValue: root.pressureText(
            ibpchannel === Enumerations.IBP_CHANNEL_1
            ? dsAlarm.alarmIbp1Setting.ibpSYSHigh
            : dsAlarm.alarmIbp2Setting.ibpSYSHigh)
        color: Qt.darker(root.color, Math.abs(1.5))
    }
    AlarmRangeText {
        id: dia_range
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: bigMode ? -50 : 15
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(
                                                                 dsIbp.ibp1Setting.label) && enabledIbp1_dia : [Enumerations.IBP_LABEL_IBP, Enumerations.IBP_LABEL_ART, Enumerations.IBP_LABEL_PAP, Enumerations.IBP_LABEL_LVP, Enumerations.IBP_LABEL_RVP].includes(
                                                                 dsIbp.ibp2Setting.label) && enabledIbp2_dia

        minValue: root.pressureText(
            ibpchannel === Enumerations.IBP_CHANNEL_1
            ? dsAlarm.alarmIbp1Setting.ibpDIALow
            : dsAlarm.alarmIbp2Setting.ibpDIALow)

        maxValue: root.pressureText(
            ibpchannel === Enumerations.IBP_CHANNEL_1
            ? dsAlarm.alarmIbp1Setting.ibpDIAHigh
            : dsAlarm.alarmIbp2Setting.ibpDIAHigh)

        color: Qt.darker(root.color, Math.abs(1.5))
    }

    Item {
        id: sys_dia_Col

        property int spacing: -25

        implicitWidth: Math.max(
                           sysDiaRow.visible ? sysDiaRow.width : 0,
                           meanRow.width)

        implicitHeight: (sysDiaRow.visible
                         ? sysDiaRow.height + spacing : 0)
                        + meanRow.height

        width: root.fitPressureLayout || root.systolicLabelGap >= 0
               ? parent.width : implicitWidth

        height: root.fitPressureLayout ? parent.height : implicitHeight

        anchors.horizontalCenter:
            root.fitPressureLayout || root.alightmentCenter
            ? undefined : parent.horizontalCenter

        anchors.bottom:
            root.fitPressureLayout || root.alightmentCenter
            ? undefined : parent.bottom

        anchors.centerIn:
            root.fitPressureLayout || root.alightmentCenter
            ? parent : undefined

        anchors.bottomMargin: -5

        Row {
            id: sysDiaRow
            spacing: 1

            x: root.pressurePairEmpty
               ? (root.width - width) / 2 - sys_dia_Col.x
               : root.centerPressureRow
                 ? root.centeredPressureX(width)
                 : root.width - root.pressureFontSideSpace - 10
                   - sys_dia_Col.x - width

            y: root.fitPressureLayout
               ? root.pressureLayoutPairY : 0

            transformOrigin: Item.Left
            scale: 1

            visible: ibpchannel === Enumerations.IBP_CHANNEL_1
                     ? [
                           Enumerations.IBP_LABEL_IBP,
                           Enumerations.IBP_LABEL_ART,
                           Enumerations.IBP_LABEL_PAP,
                           Enumerations.IBP_LABEL_LVP,
                           Enumerations.IBP_LABEL_RVP
                       ].includes(dsIbp.ibp1Setting.label)
                     : [
                           Enumerations.IBP_LABEL_IBP,
                           Enumerations.IBP_LABEL_ART,
                           Enumerations.IBP_LABEL_PAP,
                           Enumerations.IBP_LABEL_LVP,
                           Enumerations.IBP_LABEL_RVP
                       ].includes(dsIbp.ibp2Setting.label)

            enabled: visible

            AlarmText {
                id: sys

                minFontSize: root.fittedPressureFontSize
                text: root.pressureText(root.rawSysMmHg)
                color: root.color

                leftPadding: 5
                rightPadding: 8
                heightPadding: 0.35
                radius: 12

                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }

            QText {
                id: sysDiaSlash

                text: " / "
                font.pixelSize: root.fittedPressureFontSize
                font.family: QConst.T_FONT_ANTON
                color: root.color

                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }

            AlarmText {
                id: dia

                minFontSize: root.fittedPressureFontSize
                text: root.pressureText(root.rawDiaMmHg)
                color: root.color

                leftPadding: 5
                rightPadding: 8
                heightPadding: 0.36
                radius: 12

                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }
        }

        Row {
            id: meanRow
            spacing: 5

            y: root.fitPressureLayout
               ? root.pressureLayoutMeanY
               : sysDiaRow.visible
                 ? sysDiaRow.height + sys_dia_Col.spacing : 0

            x: sysDiaRow.visible
               ? sysDiaRow.x + sysDiaRow.width
                 - dia.rightPadding - width
               : (parent.width - width) / 2

            QText {
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0

                minimumPixelSize: root.minimumPixelSize

                font.pixelSize: root.fitPressureLayout
                                ? root.pressureLayoutMeanFont
                                : sys.enabled
                                  ? root.pixelSize * 0.6 : root.fixedMeanFontSize

                text: "("
                color: root.color
                font.family: QConst.T_FONT_ANTON
                z: 0

                AlarmRangeText {
                    id: mean_range

                    transformOrigin: root.fitPressureLayout
                                     ? Item.Right : Item.Center

                    anchors.right: parent.left

                    anchors.rightMargin:
                        QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                        ? 10
                        : (root.fitPressureLayout ? root.pressureLayoutGap : 25)

                    anchors.verticalCenter: parent.verticalCenter

                    anchors.verticalCenterOffset:
                        root.compactMeanAlarmRange ? 2 : 0

                    visible: ibpchannel === Enumerations.IBP_CHANNEL_1
                             ? enabledIbp1_mean : enabledIbp2_mean

                    spacing: root.compactMeanAlarmRange ? 0 : -1

                    scale: visible
                           ? (root.compactMeanAlarmRange ? 0.85 : 1)
                           : 0.90

                    max.leftPadding: root.compactMeanAlarmRange ? 4 : 5
                    max.rightPadding: root.compactMeanAlarmRange ? 4 : 8
                    max.heightPadding: root.compactMeanAlarmRange ? 0.20 : 0.10

                    min.leftPadding: root.compactMeanAlarmRange ? 4 : 5
                    min.rightPadding: root.compactMeanAlarmRange ? 4 : 8
                    min.heightPadding: root.compactMeanAlarmRange ? 0.20 : 0.10

                    minValue: root.pressureText(
                        ibpchannel === Enumerations.IBP_CHANNEL_1
                        ? dsAlarm.alarmIbp1Setting.ibpMEANLow
                        : dsAlarm.alarmIbp2Setting.ibpMEANLow)

                    maxValue: root.pressureText(
                        ibpchannel === Enumerations.IBP_CHANNEL_1
                        ? dsAlarm.alarmIbp1Setting.ibpMEANHigh
                        : dsAlarm.alarmIbp2Setting.ibpMEANHigh)

                    color: Qt.darker(root.color, Math.abs(1.5))
                }

                QIconLabel {
                    id: meanOffIcon

                    height: param_name.height
                    width: bigMode ? 35 : 25

                    icon.icon.name: "/alarm/alarm-off"
                    icon.icon.color: "red"
                    text: ""
                    z: 1

                    anchors.right: parent.left

                    anchors.rightMargin:
                        root.fitPressureLayout ? root.pressureLayoutGap : 25

                    anchors.verticalCenter: parent.verticalCenter

                    padding: 2

                    visible: ibpchannel === Enumerations.IBP_CHANNEL_1
                             ? !enabledIbp1_mean : !enabledIbp2_mean

                    smooth: true
                    iconSize: width
                }
            }

            AlarmText {
                id: mean

                minFontSize: root.fitPressureLayout
                             ? root.pressureLayoutMeanFont
                             : sys.enabled
                               ? root.pixelSize * 0.6 : root.pixelSize

                text: root.pressureText(root.rawMeanMmHg)
                color: root.color

                leftPadding: 5
                rightPadding: 8
                heightPadding: 0.34
                radius: 10

                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0
            }

            QText {
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: bigMode ? -50 : 0

                minimumPixelSize: root.minimumPixelSize

                font.pixelSize: root.fitPressureLayout
                                ? root.pressureLayoutMeanFont
                                : sys.enabled
                                  ? root.pixelSize * 0.6 : root.pixelSize

                text: ")"
                color: root.color
                font.family: QConst.T_FONT_ANTON
            }
        }
    }


    Row {
        id: ppvRow

        width: Math.round(root.width * 0.20)
        height: mean.height
        spacing: 6

        anchors.left: root.left
        anchors.leftMargin:
            Math.round(root.width * 0.15) + root.ppvHorizontalOffset

        y: sys_dia_Col.y + meanRow.y
           + mean.y + mean.height - height

        transformOrigin: Item.BottomLeft

        visible: ibpchannel === Enumerations.IBP_CHANNEL_1
                 ? dsIbp.ibp1Setting.ppvMeasurement
                   && dsIbp.ibp1Setting.label === Enumerations.IBP_LABEL_ART
                 : dsIbp.ibp2Setting.ppvMeasurement
                   && dsIbp.ibp2Setting.label === Enumerations.IBP_LABEL_ART

        opacity: visible ? 1 : 0
        scale: visible ? 1 : 0.9

        Behavior on opacity {
            NumberAnimation { duration: 100 }
        }

        Behavior on scale {
            NumberAnimation { duration: 100 }
        }

        QtObject {
            id: ppv
            property string text: "--"
        }

        QText {
            width: ppvRow.width
            height: ppvRow.height

            horizontalAlignment: Text.AlignLeft
            verticalAlignment: Text.AlignBottom

            fontSizeMode: Text.FixedSize
            font.pixelSize: root.fixedPpvFontSize

            minimumPixelSize: 10


            font.letterSpacing: 1.2
            font.family: QConst.T_FONT_ANTON

            text: "%PPV  " + ppv.text
            color: root.color
        }
    }

    Row {
        anchors.right: parent.right
        anchors.rightMargin: 15
        anchors.bottom: parent.bottom
        anchors.bottomMargin: ppvbuttomMargin
        spacing: 10
        visible: ibpchannel === Enumerations.IBP_CHANNEL_1 ? dsIbp.ibp1Setting.showPr : dsIbp.ibp2Setting.showPr
        opacity: visible ? 1 : 0
        scale: visible ? 1 : 0.90

        Behavior on opacity {
            NumberAnimation {
                duration: 100
            }
        }
        Behavior on scale {
            NumberAnimation {
                duration: 100
            }
        }

        QText {
            font.pixelSize: root.minimumPixelSize * 0.2 + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
            font.letterSpacing: 1.2
            text: qsTr("PR ")+ mytrans.emptyString
            font.family: QConst.T_FONT_ANTON
            color: root.color
            anchors.bottom: parent.bottom
        }
        QText {
            id: pr
            font.pixelSize: root.minimumPixelSize * 0.45 + Math.round(
                                Math.sqrt(
                                    parent.width * 0.5 + parent.height * 0.5))
            font.letterSpacing: 1.2
            text: "--"
            font.family: QConst.T_FONT_ANTON
            color: root.color
        }
    }

    Image {
        id: heart_icon
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.topMargin: 10
        anchors.rightMargin: 10
        width: 28
        height: 28
        source: "qrc:/icons/iconpack/scalable/heart.svg"
        sourceSize: Qt.size(28, 28)
        smooth: true
        cache: true
        //antialiasing: true
        visible: false

        ColorOverlay {
            //antialiasing: true
            anchors.fill: heart_icon
            source: heart_icon
            color: root.color
        }

        SequentialAnimation {
            id: heart_anim
            running: false

            NumberAnimation {
                target: heart_icon
                property: "scale"
                easing.type: Easing.Linear
                from: 1
                to: 0.5
                duration: 25
                easing.amplitude: 0
                easing.period: 0
            }

            NumberAnimation {
                target: heart_icon
                property: "scale"
                easing.type: Easing.Linear
                from: 0.5
                to: 1
                duration: 25
                easing.amplitude: 0
                easing.period: 0
            }
        }
    }

    Connections {
        target: dsAlarm
      //  enabled: root.enabled
        function onIbp1EnableChanged(){
            if(ibpchannel == Enumerations.IBP_CHANNEL_1){
                enabledIbp1_sys = dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
                enabledIbp1_dia = dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
                enabledIbp1_mean = dsAlarm.getIbp1Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)
            }
        }
        function onIbp2EnableChanged(){
            if(ibpchannel == Enumerations.IBP_CHANNEL_2){
                enabledIbp2_sys = dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_S)
                enabledIbp2_dia = dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_D)
                enabledIbp2_mean = dsAlarm.getIbp2Enable(Enumerations.ALARM_IBP_ITEM_SETTING_M)
            }
        }
        function onActiveAlarmChanged()
        {

            if(ibpchannel == Enumerations.IBP_CHANNEL_1){
                sysAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_SYS_HIGH)
                sysAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_SYS_HIGH)
                sysAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_SYS_HIGH)
                sysAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_SYS_LOW)
                sysAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_SYS_LOW)
                sysAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_SYS_LOW)

                sys.status = (sysAlarmHighEnabled || sysAlarmLowEnabled)
                sys.alarmColor = sysAlarmLowEnabled ? sys.getColor(sysAlarmLowLevel) : sys.getColor(sysAlarmHighLevel)


                sys_range.isMaxAlarm = sysAlarmHighEnabled
                sys_range.isMinAlarm = sysAlarmLowEnabled
                sys_range.isMinfreez = !sysAlarmLowBlink
                sys_range.isMaxfreez = !sysAlarmHighBlink
                sys_range.levelMin = sysAlarmLowLevel
                sys_range.levelMax = sysAlarmHighLevel

                diaAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_DIA_HIGH)
                diaAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_DIA_HIGH)
                diaAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_DIA_HIGH)
                diaAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_DIA_LOW)
                diaAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_DIA_LOW)
                diaAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_DIA_LOW)

                dia.status = (diaAlarmHighEnabled || diaAlarmLowEnabled)
                dia.alarmColor = diaAlarmLowEnabled ? dia.getColor(diaAlarmLowLevel) : dia.getColor(diaAlarmHighLevel)


                dia_range.isMaxAlarm = diaAlarmHighEnabled
                dia_range.isMinAlarm = diaAlarmLowEnabled
                dia_range.isMinfreez = !diaAlarmLowBlink
                dia_range.isMaxfreez = !diaAlarmHighBlink
                dia_range.levelMin = diaAlarmLowLevel
                dia_range.levelMax = diaAlarmHighLevel


                meanAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_MEAN_HIGH)
                meanAlarmHighBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_MEAN_HIGH)
                meanAlarmHighLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_MEAN_HIGH)
                meanAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP1_PHYS_MEAN_LOW)
                meanAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP1_PHYS_MEAN_LOW)
                meanAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP1_PHYS_MEAN_LOW)

                mean.status = (meanAlarmHighEnabled || meanAlarmLowEnabled)
                mean.alarmColor = meanAlarmLowEnabled ? mean.getColor(meanAlarmLowLevel) : mean.getColor(meanAlarmHighLevel)

                mean_range.isMaxAlarm = meanAlarmHighEnabled
                mean_range.isMinAlarm = meanAlarmLowEnabled
                mean_range.isMinfreez = !meanAlarmLowBlink
                mean_range.isMaxfreez = !meanAlarmHighBlink
                mean_range.levelMin = meanAlarmLowLevel
                mean_range.levelMax = meanAlarmHighLevel

            }
            if(ibpchannel == Enumerations.IBP_CHANNEL_2){
                sysAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_SYS_HIGH)
                sysAlarmHighBlink = dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_SYS_HIGH)
                sysAlarmHighLevel = dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_SYS_HIGH)
                sysAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_SYS_LOW)
                sysAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_SYS_LOW)
                sysAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_SYS_LOW)

                sys.status = (sysAlarmHighEnabled || sysAlarmLowEnabled)
                sys.alarmColor = sysAlarmLowEnabled ? sys.getColor(sysAlarmLowLevel) : sys.getColor(sysAlarmHighLevel)


                sys_range.isMaxAlarm = sysAlarmHighEnabled
                sys_range.isMinAlarm = sysAlarmLowEnabled
                sys_range.isMinfreez = !sysAlarmLowBlink
                sys_range.isMaxfreez = !sysAlarmHighBlink
                sys_range.levelMin = sysAlarmLowLevel
                sys_range.levelMax = sysAlarmHighLevel

                diaAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_DIA_HIGH)
                diaAlarmHighBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_DIA_HIGH)
                diaAlarmHighLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_DIA_HIGH)
                diaAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_DIA_LOW)
                diaAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_DIA_LOW)
                diaAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_DIA_LOW)

                dia.status = (diaAlarmHighEnabled || diaAlarmLowEnabled)
                dia.alarmColor = diaAlarmLowEnabled ? dia.getColor(diaAlarmLowLevel) : dia.getColor(diaAlarmHighLevel)


                dia_range.isMaxAlarm = diaAlarmHighEnabled
                dia_range.isMinAlarm = diaAlarmLowEnabled
                dia_range.isMinfreez = !diaAlarmLowBlink
                dia_range.isMaxfreez = !diaAlarmHighBlink
                dia_range.levelMin = diaAlarmLowLevel
                dia_range.levelMax = diaAlarmHighLevel


                meanAlarmHighEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_MEAN_HIGH)
                meanAlarmHighBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_MEAN_HIGH)
                meanAlarmHighLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_MEAN_HIGH)
                meanAlarmLowEnabled = dsAlarm.alarmEnabled(Enumerations.IBP2_PHYS_MEAN_LOW)
                meanAlarmLowBlink= dsAlarm.alarmBlink(Enumerations.IBP2_PHYS_MEAN_LOW)
                meanAlarmLowLevel= dsAlarm.alarmLevel(Enumerations.IBP2_PHYS_MEAN_LOW)

                mean.status = (meanAlarmHighEnabled || meanAlarmLowEnabled)
                mean.alarmColor = meanAlarmLowEnabled ? mean.getColor(meanAlarmLowLevel) : mean.getColor(meanAlarmHighLevel)

                mean_range.isMaxAlarm = meanAlarmHighEnabled
                mean_range.isMinAlarm = meanAlarmLowEnabled
                mean_range.isMinfreez = !meanAlarmLowBlink
                mean_range.isMaxfreez = !meanAlarmHighBlink
                mean_range.levelMin = meanAlarmLowLevel
                mean_range.levelMax = meanAlarmHighLevel
            }
        }

        function onTriggered(isReady) {
            if(ibpchannel == Enumerations.IBP_CHANNEL_1){

                sys.freeze = sysAlarmHighEnabled ? !sysAlarmHighBlink : !sysAlarmLowBlink
                dia.freeze = diaAlarmHighEnabled ? !diaAlarmHighBlink : !diaAlarmLowBlink
                mean.freeze = meanAlarmHighEnabled ? !meanAlarmHighBlink : !meanAlarmLowBlink
                // call blink animations
                sys.triggered(isReady)
                sys_range.triggered(isReady)

                dia.triggered(isReady)
                dia_range.triggered(isReady)

                mean.triggered(isReady)
                mean_range.triggered(isReady)
            }

            if(ibpchannel == Enumerations.IBP_CHANNEL_2){

                sys.freeze = sysAlarmHighEnabled ? !sysAlarmHighBlink : !sysAlarmLowBlink
                dia.freeze = diaAlarmHighEnabled ? !diaAlarmHighBlink : !diaAlarmLowBlink
                mean.freeze = meanAlarmHighEnabled ? !meanAlarmHighBlink : !meanAlarmLowBlink
                // call blink animations
                sys.triggered(isReady)
                sys_range.triggered(isReady)

                dia.triggered(isReady)
                dia_range.triggered(isReady)

                mean.triggered(isReady)
                mean_range.triggered(isReady)
            }

        }
    }

    Connections {
        target: dsIbp
      //  enabled: root.enabled
        function onIbp1ResultChanged(value) {
            if(ibpchannel == Enumerations.IBP_CHANNEL_1){

                root.rawSysMmHg = value.sys
                root.rawDiaMmHg = value.dia
                root.rawMeanMmHg = value.mean


                switch (value.ppv) {
                case QConst.T_IBP_BLANK_NUMBER:
                    ppv.text = "--"
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    ppv.text = "--"
                    break
                default:
                    ppv.text = ("%1".arg(value.ppv))
                    break
                }

                switch (value.rtoR) {
                case QConst.T_IBP_BLANK_NUMBER:
                    pr.text = " "
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    pr.text = "--"
                    break
                default:
                    pr.text = value.rtoR
                    break
                }

                if (value.beatSet && heart_icon.visible)
                    heart_anim.restart()
            }
        }

        function onIbp2ResultChanged(value) {
            if(ibpchannel == Enumerations.IBP_CHANNEL_2){

                root.rawSysMmHg = value.sys
                root.rawDiaMmHg = value.dia
                root.rawMeanMmHg = value.mean


                switch (value.ppv) {
                case QConst.T_IBP_BLANK_NUMBER:
                    ppv.text = "--"
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    ppv.text = "--"
                    break
                default:
                    ppv.text = ("%1".arg(value.ppv))
                    break
                }

                switch (value.rtoR) {
                case QConst.T_IBP_BLANK_NUMBER:
                    pr.text = " "
                    break
                case QConst.T_IBP_INVALID_NUMBER:
                    pr.text = "--"
                    break
                default:
                    pr.text = value.rtoR
                    break
                }

                if (value.beatSet && heart_icon.visible)
                    heart_anim.restart()
            }
        }

    }
}
