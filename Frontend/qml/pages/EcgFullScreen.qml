import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/parameters"
import "qrc:/qml/views"
import "qrc:/qml/layout"
import "qrc:/qml/pages/layout"
import "qrc:/setting"
import "qrc:/qml/extra"

QGridLayout {
    id: root
    anchors.fill: parent
    anchors.top: parent.top
    anchors.topMargin: 5
    anchors.right: parent.right
    anchors.rightMargin: 10
    Layout.rightMargin: 0
    columnSpacing: 0
    index: 3
    rows: 100
    columns: 100

    BodyLayout {
        id: chartAreaID
        Layout.rowSpan: 85
        Layout.columnSpan: 74
        color: "transparent"
        QSignalClickArea {
            page: Enumerations.PAGE_ECG_FULLSCREEN
        }
    }

    BodyLayout {
        Layout.rowSpan: 100
        Layout.columnSpan: 26
        radius: 10

        QGridLayout {
            rows: 14
            columns: 16
            anchors {
                top: parent.top
                bottom: parent.bottom
                left: parent.left
                right: parent.right
                topMargin: 5
                bottomMargin: 27
                leftMargin: 5
                rightMargin: 5
            }
            columnSpacing: -2
            rowSpacing: 3

            QCard {
                id: view1
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16

                QEcgItem {
                    id: ecgItem
                 enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                    minimumPixelSize: 90
                //    lablePixelSize: minimumPixelSize * 0.17
                //    lableWidth: width * 0.30
                //    lableheight: height * 0.13
                //    bigMode: false
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.ECG_COLOR)
                }
            }
            QCard {
                id: view2
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16
                QEcgArrt {
                    id: arr
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                  //  visible: !ecgItem.bigMode
                    width:parent.width
                    height:parent.height
                    opacity: visible ? 1 : 0
                    Behavior on opacity {
                        OpacityAnimator {
                            duration: 100
                        }
                    }
                }
            }
            QCard {
                id: view3
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16
           //     visible: (dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_3 ? false : true) && dsEcg.ecgSetting.stAnalyze
                QSTItem {
                    id: stView
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    width: parent.width
                    height: parent.height
                    enabled: root.enabled
                    visible: parent.visible
                    anchors.bottom: parent.bottom
                    opacity: visible ? 1 : 0
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.ECG_COLOR)
                    Behavior on opacity {
                        OpacityAnimator {
                            duration: 100
                        }
                    }
                }
            }
            QCard {
                id: view4
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16

                QSpo2Item {
                   enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                   label.font.pixelSize: ecgItem.label.font.pixelSize
                   label.textScale: ecgItem.label.textScale
                    minimumPixelSize: 90
//                    lablePixelSize: minimumPixelSize * 0.20
//                    lableWidth: width * 0.30
//                    lableheight: height * 0.13
//                    bigMode: false
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.SPO2_COLOR)

                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view5
                visible: !dsGas.isGas
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16

                QRespItem {

                       enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                       label.font.pixelSize: ecgItem.label.font.pixelSize
                       label.textScale: ecgItem.label.textScale
                    minimumPixelSize: 90
//                    lablePixelSize: minimumPixelSize * 0.14
//                    lableWidth: width * 0.30
//                    lableheight: height * 0.14
//                    bigMode: false
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.RESP_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view6
                visible: dsGas.isGas
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16

                QGasItem {

                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    minimumPixelSize: 90
//                    lablePixelSize: minimumPixelSize * 0.14
//                    lableWidth: width * 0.30
//                    lableheight: height * 0.14
//                    bigMode: false
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.RESP_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view7
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16

                QIbp1Item {
                    id: ibpItem1
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                    ibpchannel:Enumerations.IBP_CHANNEL_1
                    ppvHorizontalOffset: 6
                    ppvFontScale: 1.15
                    property int index: 3
                    minimumPixelSize: 50
                    compactMeanAlarmRange: true
                    fitPressureLayout: true
                    pressureLabelBaseFontSize: ecgItem.label.font.pixelSize
                    fixedPressureLabelWidth: true
                    label.textScale: ecgItem.label.textScale
                  //  lableheight: parent.height * 0.20
                  //  lablePixelSize: minimumPixelSize * 0.23
                  //  alarmBottomMargin: 5
                  //  alarmMinPixelSize: minimumPixelSize / 3
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.IBP1_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view8
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 2
                Layout.columnSpan: 16

                QIbp1Item {
                    id: ibpItem2
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                    ibpchannel:Enumerations.IBP_CHANNEL_2
                    ppvHorizontalOffset: 6
                    ppvFontScale: 1.15
                    property int index: 3
                    minimumPixelSize: 50
                    compactMeanAlarmRange: true
                    fitPressureLayout: true
                    pressureLabelBaseFontSize: ecgItem.label.font.pixelSize
                    fixedPressureLabelWidth: true
                    label.textScale: ecgItem.label.textScale
                 //   lableheight: parent.height * 0.20
                 //   lablePixelSize: minimumPixelSize * 0.23
                 //   alarmBottomMargin: 5
                 //   alarmMinPixelSize: minimumPixelSize / 3
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.IBP2_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }

        }
    }
    BodyLayout {
        id: horizontalAreaID
        Layout.rowSpan: 15
        Layout.columnSpan: 74
        radius: 15
        Layout.leftMargin: 5

        QGridLayout {
            rows: 100
            columns: 120
            anchors {
                top: parent.top
                bottom: parent.bottom
                left: parent.left
                right: parent.right
                topMargin: 5
                bottomMargin: 5
                leftMargin: 5
                rightMargin: 8
            }
            columnSpacing: 3
            rowSpacing: -2

            QCard {
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 100
                Layout.columnSpan: 40

                QNibpItem {
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                    property int index: 0
                    lableWidth: width * 0.27
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    minimumPixelSize: 25
                    lableheight: parent.height * 0.20
                    lablePixelSize: minimumPixelSize * 0.20
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.NIBP_COLOR)
                }
            }
            QCard {
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 100
                Layout.columnSpan: 40

                QTempItem {
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                    property int index: 1
                    lableWidth: parent.width * 0.20
                    lableheight: parent.height * 0.20
                    lablePixelSize: minimumPixelSize * 0.48
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    minimumPixelSize: 35
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.TEMP_COLOR)
                }
            }
            QCard {
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 100
                Layout.columnSpan: 40
                border.color: "transparent"

                QBfaItem{
                    visible: dsBfa.isBfa
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                    property int index: 1
                    lableWidth: parent.width * 0.20
                    lableheight: parent.height * 0.20
                    lablePixelSize: minimumPixelSize * 0.38
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    minimumPixelSize: 50
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.TEMP_COLOR)
                }

                // list Parameter
                Item {
                    visible: !dsBfa.isBfa
                    anchors.fill: parent
                    property int index: 2
                    QTabSwicher {
                        id: tabbar
                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 5
                        anchors.leftMargin: 5
                        width: parent.width * 0.2
                        height: parent.height * 0.28
                    }
                    QParameterListView {
                        enabled: QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN
                        width: parent.width //* 0.6
                        height: parent.height
                        anchors.top: parent.top
                        anchors.topMargin: 5
                        perItemSize: 9
                        stackLayout.anchors.topMargin: 10
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }

            }

        }
    }

    Connections {
        enabled: root.enabled
        target: QDeviceProperty
        function onCurrentPageChanged() {

            if (QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN) {

                dsEcg.updateParam();
                dsSpo2.updateParam();
                dsResp.updateParam();
                dsIbp.updateParam();

                QDeviceProperty.chartWidth = chartAreaID.width
                QDeviceProperty.chartHeight = chartAreaID.height
                QDeviceProperty.cellWidth = chartAreaID.width
                QDeviceProperty.cellHeigh = chartAreaID.height
                QDeviceProperty.currentParameters = [Enumerations.PARAMETER_ECG]
                QDeviceProperty.countSignal = QDeviceProperty.currentParameters.length

                QDeviceProperty.boxHeightEcg = chartAreaID.height
                QDeviceProperty.boxHeightSpo2 = 0
                QDeviceProperty.boxHeightResp = 0
                QDeviceProperty.boxHeightGas = 0
                QDeviceProperty.boxHeightIBP1 = 0
                QDeviceProperty.boxHeightIBP2 = 0
            }
            function onDockStateChanged() {

                if (QDeviceProperty.currentPage === Enumerations.PAGE_ECG_FULLSCREEN) {
                    QDeviceProperty.chartWidth = chartAreaID.width
                    QDeviceProperty.chartHeight = chartAreaID.height

                    QDeviceProperty.boxHeightEcg = chartAreaID.height
                    QDeviceProperty.boxHeightSpo2 = 0
                    QDeviceProperty.boxHeightResp = 0
                    QDeviceProperty.boxHeightGas = 0
                    QDeviceProperty.boxHeightIBP1 = 0
                    QDeviceProperty.boxHeightIBP2 = 0
                }
            }
        }
    }
}
