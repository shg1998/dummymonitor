import Bedside.Io.Extra 1.15
import QtCharts 2.15
import QtQuick 2.15
//import "qrc:/qml/extra"
//import "qrc:/qml/style"
//import "qrc:/qml/models"
//import "qrc:/setting"



ChartView {
    id: root

    property alias timer: timerID
    //  plotArea: Qt.rect(width, height)
    property bool openGL: false
    property bool bufferCheck: false
    property int counterTest: 0
    property string textColor: "#80ffffff"
    property int minimumPixelSize: 100
    property real textScale: 0.288//0.18*1.6
    property real textDScale: 0.216//0.18*1.2

    property string txtHScale1: "HScale1"
    property string txtHScale2: "HScale2"
    property string txtMScale1: "MScale1"
    property string txtMScale2: "MScale2"
    property string txtLScale1: "LScale1"
    property string txtLScale2: "LScale2"

    anchors.top: parent.top
    anchors.topMargin: 80
    legend.visible: false
    width: dsSignal.layoutChartWidth
    height: dsSignal.layoutChartHeight
    anchors.margins: 0
    backgroundColor: "transparent"
    plotAreaColor:  "transparent"
    antialiasing: true
    margins.top: 100
    margins.bottom: 0
    margins.left: 0
    margins.right: 0
    animationDuration: 200
    animationOptions: ChartView.AllAnimations
    plotArea: Qt.rect(0, 0, width, height)



    onOpenGLChanged: {

    }
    Component.onCompleted: {
        openGL = true
        //signal
        dsSignal.qxySeries(series(0),series(1),series(2),//Pace
                           series(3),series(4),series(5),//Pace
                           series(6),series(7),series(8),//Pace
                           series(9),series(10),series(11),//Pace
                           series(12),series(13),series(14),
                           series(15),series(16),series(17),
                           series(18),series(19),series(20),
                           series(21),series(22),series(23),
                           series(24),series(25),series(26),
                           series(27),series(28),series(29),
                           series(30),series(31),series(32),
                           series(33),series(34),series(35))



    }


    GridIBP{
        id: gridIbp
        visible: false
        chartRef: root
        scaleHeight: dsSignal.layout.boxHeightIBP1
        offsetY: dsSignal.layout.currentPage === Enumerations.PAGE_FULL_PARAMETER?dsSignal.layout.boxHeightIBP1:0
        txtHScale1: dsSignal.ibp1Setting.highScale
        txtHScale2: ""
        txtMScale1: (dsSignal.ibp1Setting.highScale + dsSignal.ibp1Setting.lowScale)/2
        txtMScale2: ""
        txtLScale1: dsSignal.ibp1Setting.lowScale
        txtLScale2: ""
    }
    GridIBP{
        id: gridIbp2
        visible: false
        chartRef: root
        scaleHeight: dsSignal.layout.boxHeightIBP2
        offsetY: 0
        txtHScale1: dsSignal.ibp2Setting.highScale
        txtHScale2: ""
        txtMScale1: (dsSignal.ibp2Setting.highScale + dsSignal.ibp2Setting.lowScale)/2
        txtMScale2: ""
        txtLScale1: dsSignal.ibp2Setting.lowScale
        txtLScale2: ""
    }

    ValueAxis {
        id: axisY1
        min: 0
        max: root.height
        labelsVisible: false
        lineVisible: false
        gridVisible: false
        color: "transparent"
    }

    ValueAxis {
        id: axisX

        min: 0
        max: root.width
        labelsVisible: false
        gridVisible: false
        lineVisible: false
        color: "transparent"
    }

    Text {
        id: buffSizeEcg
        text: ""
        visible: timerID.running
        color: textColor
        font.pointSize: 10
        x: root.width / 2
        y: 30
    }

    Text {
        id: buffSizespo2

        text: ""
        visible: timerID.running
        color: textColor
        font.pointSize: 10
        x: root.width / 3
        y: 30
    }

    Text {
        id: buffSizeResp

        text: ""
        visible: timerID.running
        color: textColor
        font.pointSize: 10
        x: root.width / 4
        y: 30
    }

    Text {
        id: buffSizeIbp

        text: ""
        visible: timerID.running
        color: textColor
        font.pointSize: 10
        x: root.width / 5
        y: 30
    }
    Text {
        id: buffSizeGas

        text: ""
        visible: timerID.running
        color: textColor
        font.pointSize: 10
        x: root.width / 7
        y: 30
    }
    ScatterSeries {
        id: pace
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace1
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace2
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace3
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace4
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace5
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace6
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace7
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace8
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace9
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace10
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }
    ScatterSeries {
        id: pace11
        visible: true
        name: "Pace"

        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
        color:  "#80FF0000"
        markerSize: 8

    }

    LineSeries {
        id: series1

        name: "signal1"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series2

        name: "signal2"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series3

        name: "signal2"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.SPO2_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series4

        name: "signal2"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.SPO2_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series5
        name: "signal2"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.RESP_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series6

        name: "signal2"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.RESP_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series7

        name: "signal2"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.IBP1_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series8

        name: "signal2"
        color: dsSignal.layout.currentPage === 3 ? QConst.ECG_COLOR : QConst.IBP1_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series9

        visible: dsSignal.layout.currentPage === 3  || dsSignal.layout.currentPage === 0 || dsSignal.layout.currentPage === 1
        name: "signal2"
        color: dsSignal.layout.currentPage === 1 ? QConst.IBP1_COLOR : QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series10

        visible: dsSignal.layout.currentPage === 3 || dsSignal.layout.currentPage === 0 || dsSignal.layout.currentPage === 1
        name: "signal2"
        color: dsSignal.layout.currentPage === 1 ? QConst.IBP1_COLOR : QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series11

        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }

    LineSeries {
        id: series12
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series13
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series14
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series15
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series16
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series17
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series18
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series19
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series20
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series21
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series22
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series23
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    LineSeries {
        id: series24
        visible: dsSignal.layout.currentPage === 3
        name: "signal2"
        color: QConst.ECG_COLOR
        width: 2
        axisX: axisX
        axisY: axisY1
        useOpenGL: root.openGL
    }
    //ECG Text
    Text {
        id: textEcgName
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "ECG"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 20
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textEcgLead
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.ecgLeadTypeToString(dsSignal.ecgSetting.lead,dsSignal.ecgSetting.wire)
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 50
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textEcgSweep
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.ecgSweepTypeToString(dsSignal.ecgSetting.sweep)+"mm/s"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 20
            right: parent.right
            rightMargin: 10

        }
    }
    Text {
        id: textEcgGain
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: {
            if (dsSignal.ecgSetting.gain === Enumerations.ECG_GAIN_AUTO)
                return "X" + QConverter.ecgGainTypeToString(dsSignal.currentAutoGain) + "(Auto)"

            return "X" + QConverter.ecgGainTypeToString(dsSignal.ecgSetting.gain)
        }
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 20
            right: textEcgSweep.left
            rightMargin: 20

        }
    }
    Text {
        id: textEcgFilter
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.ecgFilterTypeToString(dsSignal.ecgSetting.filter)
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 160
            right: parent.right
            rightMargin: 10

        }
    }
    //Spo2text
    Text {
        id: textSpo2Name
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "Pleth"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: parent.verticalCenter
            bottomMargin: 110
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textSpo2Sweep
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.spo2SweepTypeToString(dsSignal.spo2Setting.plethSweep)+"mm/s"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: parent.verticalCenter
            bottomMargin: 110
            right: parent.right
            rightMargin: 10

        }
    }
    Text {
        id: textSpo2Sensivity
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.spo2SensivityModeToString(dsSignal.spo2Setting.sensivityMode)
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: parent.verticalCenter
            bottomMargin: -40
            right: parent.right
            rightMargin: 10

        }

    }
    //Resp
    Text {
        id: textRespName
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: dsSignal.isGas?"CO2":"Resp"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: parent.verticalCenter
            bottomMargin: -80
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textRespSweep
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: dsSignal.isGas?QConverter.gasSweepToString(dsSignal.gasSetting.sweep)+"mm/s":QConverter.respSweepTypeToString(dsSignal.respSetting.sweep)+"mm/s"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: parent.verticalCenter
            bottomMargin: -80
            right: parent.right
            rightMargin: 10

        }
    }
    Text {
        id: textRespGain
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: dsSignal.isGas?QConverter.gasGainTypeToString(dsSignal.gasSetting.scale,dsSignal.gasSetting.co2Unit)+" "+ QConverter.gasCO2UnitTypeToString(dsSignal.gasSetting.co2Unit):"X"+QConverter.respGainTypeToString(dsSignal.respSetting.gain)
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: parent.verticalCenter
            bottomMargin: -80
            right: textRespSweep.left
            rightMargin: 20

        }
    }
    Text {
        id: textRespLead
        visible: !dsSignal.isGas
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.respLeadTypeToString(dsSignal.respSetting.lead)
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: parent.verticalCenter
            bottomMargin: -220
            right: parent.right
            rightMargin: 10

        }

    }
    //IBP
    Text {
        id: textIbpName
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: QConverter.ibpLabelTypeToString(dsSignal.ibp1Setting.label)
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: root.bottom
            bottomMargin: 180
            left: root.left
            leftMargin: 10

        }
    }
    Text {
        id: textIbpSweep
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.ibpSweepTypeToString(dsSignal.ibp1Setting.sweep)+"mm/s"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: root.bottom
            bottomMargin: 180
            right: root.right
            rightMargin: 10

        }
    }
    Text {
        id: textIbpHScale
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "HScale"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor

    }
    Text {
        id: textIbpLScale
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "LScale"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor

    }
    Text {
        id: textIbpMScale
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "MScale"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor

    }
    //IBP2
    Text {
        id: textIbp2Name
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: QConverter.ibpLabelTypeToString(dsSignal.ibp2Setting.label)
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: root.bottom
            bottomMargin: 180
            left: root.left
            leftMargin: 10

        }
    }
    Text {
        id: textIbp2Sweep
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: QConverter.ibpSweepTypeToString(dsSignal.ibp2Setting.sweep)+"mm/s"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            bottom: root.bottom
            bottomMargin: 180
            right: root.right
            rightMargin: 10

        }
    }
    Text {
        id: textIbp2HScale
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "HScale"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor

    }
    Text {
        id: textIbp2LScale
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "LScale"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor

    }
    Text {
        id: textIbp2MScale
        visible: false
        font.pixelSize: root.minimumPixelSize * (textScale)
        text: "MScale"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor

    }
    //ecgfullscreen
    Text {
        id: textI
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "I"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 25
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textII
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "II"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 150
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textIII
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "III"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 280
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textavr
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "aVR"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 400
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textavl
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "aVL"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 525
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textavf
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "aVF"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 650
            left: parent.left
            leftMargin: 10

        }
    }
    Text {
        id: textv1
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "V1"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 25
            left: parent.left
            leftMargin: 720

        }
    }
    Text {
        id: textv2
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "V2"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 150
            left: parent.left
            leftMargin: 720

        }
    }
    Text {
        id: textv3
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "V3"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 280
            left: parent.left
            leftMargin: 720

        }
    }
    Text {
        id: textv4
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "V4"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 400
            left: parent.left
            leftMargin: 720

        }
    }
    Text {
        id: textv5
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "V5"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 525
            left: parent.left
            leftMargin: 720

        }
    }
    Text {
        id: textv6
        visible: false
        font.pixelSize: root.minimumPixelSize * (textDScale)
        text: "V6"
        font.family: QConst.T_FONT_DEFAULT
        color: textColor
        anchors{
            top: parent.top
            topMargin: 650
            left: parent.left
            leftMargin: 720

        }
    }



    Timer {
        id: timerID
        interval: 100//Constants.interval.buffSize
        running: false//!isReleaseBuild
        repeat: true
        onTriggered: {

            buffSizeEcg.text = "ECG: " + dsSignal.bufferSizeECG();
            buffSizespo2.text = "SPO2: " + dsSignal.bufferSizeSpo2();
            buffSizeResp.text = "RESP: " + dsSignal.bufferSizeResp();
            buffSizeIbp.text = "IBP: " + dsSignal.bufferSizeIBP();
            buffSizeGas.text = "GAS: " + dsSignal.bufferSizeGAS();
        }
    }
        Connections {
            target: dsSignal
            function onLayoutChanged(){

                switch(dsSignal.layout.currentPage){
                case Enumerations.PAGE_NORMAL:
                    //Ecg
                    textEcgName.visible = true
                    textEcgLead.visible = true
                    textEcgSweep.visible = true
                    textEcgGain.visible = true
                    textEcgFilter.visible = true
                    textEcgName.anchors.topMargin = 20
                    textEcgLead.anchors.topMargin = 50
                    textEcgSweep.anchors.topMargin = 20
                    textEcgGain.anchors.topMargin = 20
                    textEcgFilter.anchors.topMargin = 160

                    textEcgSweep.anchors.left = undefined
                    textEcgSweep.anchors.leftMargin = 0
                    textEcgGain.anchors.left = undefined
                    textEcgGain.anchors.leftMargin = 0

                    textEcgSweep.anchors.right = textEcgSweep.parent.right
                    textEcgSweep.anchors.rightMargin = 10
                    textEcgGain.anchors.right = textEcgSweep.left
                    textEcgGain.anchors.rightMargin = 20

                    //Spo2
                    textSpo2Name.visible = true
                    textSpo2Sweep.visible = true
                    textSpo2Sensivity.visible = true
                    textSpo2Name.anchors.bottomMargin = 110
                    textSpo2Sweep.anchors.bottomMargin = 110
                    textSpo2Sensivity.anchors.bottomMargin = -40
                    //Resp
                    textRespName.visible = true
                    textRespSweep.visible = true
                    textRespGain.visible = true
                    textRespLead.visible = true
                    textRespName.anchors.bottomMargin = -80
                    textRespSweep.anchors.bottomMargin = -80
                    textRespGain.anchors.bottomMargin = -80
                    textRespLead.anchors.bottomMargin = -220
                    //Ibp
                    gridIbp.visible = true
                    textIbpName.visible = true
                    textIbpSweep.visible = true
                    textIbpName.anchors.bottomMargin = 180
                    textIbpSweep.anchors.bottomMargin = 180
                     //Ibp2
                    gridIbp2.visible = false
                    textIbp2Name.visible = false
                    textIbp2Sweep.visible = false
                    //
                    textI.visible = false
                    textII.visible = false
                    textIII.visible = false
                    textavr.visible = false
                    textavl.visible = false
                    textavf.visible = false
                    textv1.visible = false
                    textv2.visible = false
                    textv3.visible = false
                    textv4.visible = false
                    textv5.visible = false
                    textv6.visible = false
                    break;
                case Enumerations.PAGE_FULL_PARAMETER:
                    //Ecg
                    textEcgName.visible = true
                    textEcgLead.visible = true
                    textEcgSweep.visible = true
                    textEcgGain.visible = true
                    textEcgFilter.visible = true
                    textEcgName.anchors.topMargin = 20
                    textEcgLead.anchors.topMargin = 50
                    textEcgSweep.anchors.topMargin = 20
                    textEcgGain.anchors.topMargin = 20
                    textEcgFilter.anchors.topMargin = 120

                    textEcgSweep.anchors.left = undefined
                    textEcgSweep.anchors.leftMargin = 0
                    textEcgGain.anchors.left = undefined
                    textEcgGain.anchors.leftMargin = 0

                    textEcgSweep.anchors.right = textEcgSweep.parent.right
                    textEcgSweep.anchors.rightMargin = 10
                    textEcgGain.anchors.right = textEcgSweep.left
                    textEcgGain.anchors.rightMargin = 20
                    //Spo2
                    textSpo2Name.visible = true
                    textSpo2Sweep.visible = true
                    textSpo2Sensivity.visible = true
                    textSpo2Name.anchors.bottomMargin = 180
                    textSpo2Sweep.anchors.bottomMargin = 180
                    textSpo2Sensivity.anchors.bottomMargin = 70
                    //Resp
                    textRespName.visible = true
                    textRespSweep.visible = true
                    textRespGain.visible = true
                    textRespLead.visible = !dsSignal.isGas
                    textRespName.anchors.bottomMargin = 40
                    textRespSweep.anchors.bottomMargin = 40
                    textRespGain.anchors.bottomMargin = 40
                    textRespLead.anchors.bottomMargin = -80
                    //Ibp1
                    gridIbp.visible = true
                    textIbpName.visible = true
                    textIbpSweep.visible = true
                    textIbpName.anchors.bottomMargin = 260
                    textIbpSweep.anchors.bottomMargin = 260
                    //Ibp2
                    gridIbp2.visible = true
                    textIbp2Name.visible = true
                    textIbp2Sweep.visible = true
                    textIbp2Name.anchors.bottomMargin = 110
                    textIbp2Sweep.anchors.bottomMargin = 110
                    //
                    textI.visible = false
                    textII.visible = false
                    textIII.visible = false
                    textavr.visible = false
                    textavl.visible = false
                    textavf.visible = false
                    textv1.visible = false
                    textv2.visible = false
                    textv3.visible = false
                    textv4.visible = false
                    textv5.visible = false
                    textv6.visible = false
                    break;
                case Enumerations.PAGE_BIG_NUMERIC:
                    //Ecg
                    textEcgName.visible = false
                    textEcgLead.visible = false
                    textEcgSweep.visible = true
                    textEcgGain.visible = true
                    textEcgFilter.visible = false
                    textEcgSweep.anchors.topMargin = 65
                    textEcgGain.anchors.topMargin = 65

                    textEcgSweep.anchors.right = undefined
                    textEcgSweep.anchors.rightMargin = 0
                    textEcgGain.anchors.right = undefined
                    textEcgGain.anchors.rightMargin = 0

                    textEcgSweep.anchors.left = textEcgSweep.parent.left
                    textEcgSweep.anchors.leftMargin = 90
                    textEcgGain.anchors.left = textEcgGain.parent.left
                    textEcgGain.anchors.leftMargin = 10
                    //Spo2
                    textSpo2Name.visible = false
                    textSpo2Sweep.visible = false
                    textSpo2Sensivity.visible = false
                    //Resp
                    textRespName.visible = false
                    textRespSweep.visible = false
                    textRespGain.visible = false
                    textRespLead.visible = false
                    //Ibp
                    gridIbp.visible = false
                    textIbpName.visible = false
                    textIbpSweep.visible = false
                    //Ibp2
                   gridIbp2.visible = false
                   textIbp2Name.visible = false
                   textIbp2Sweep.visible = false
                    //
                    textI.visible = false
                    textII.visible = false
                    textIII.visible = false
                    textavr.visible = false
                    textavl.visible = false
                    textavf.visible = false
                    textv1.visible = false
                    textv2.visible = false
                    textv3.visible = false
                    textv4.visible = false
                    textv5.visible = false
                    textv6.visible = false
                    break;
                case Enumerations.PAGE_ECG_FULLSCREEN:
                    //Ecg
                    textEcgName.visible = false
                    textEcgLead.visible = false
                    textEcgSweep.visible = true
                    textEcgGain.visible = true
                    textEcgFilter.visible = false

                    textEcgSweep.anchors.left = undefined
                    textEcgSweep.anchors.leftMargin = 0
                    textEcgGain.anchors.left = undefined
                    textEcgGain.anchors.leftMargin = 0

                    textEcgSweep.anchors.right = textEcgSweep.parent.right
                    textEcgSweep.anchors.rightMargin = 10
                    textEcgGain.anchors.right = textEcgSweep.left
                    textEcgGain.anchors.rightMargin = 20
                    //Spo2
                    textSpo2Name.visible = false
                    textSpo2Sweep.visible = false
                    textSpo2Sensivity.visible = false
                    //Resp
                    textRespName.visible = false
                    textRespSweep.visible = false
                    textRespGain.visible = false
                    textRespLead.visible = false
                    //Ibp
                    gridIbp.visible = false
                    textIbpName.visible = false
                    textIbpSweep.visible = false
                    //Ibp2
                   gridIbp2.visible = false
                   textIbp2Name.visible = false
                   textIbp2Sweep.visible = false
                    //
                    textI.visible = true
                    textII.visible = true
                    textIII.visible = true
                    textavr.visible = true
                    textavl.visible = true
                    textavf.visible = true
                    textv1.visible = true
                    textv2.visible = true
                    textv3.visible = true
                    textv4.visible = true
                    textv5.visible = true
                    textv6.visible = true

                    break;
                }
            }


        }

}


