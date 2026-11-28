import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/parameters"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/layout"
import "qrc:/setting"
import "qrc:/qml/views/"

QGridLayout {
    id: root
    anchors.fill: parent
    anchors.top: parent.top
    anchors.topMargin: 5
    anchors.right: parent.right
    anchors.rightMargin: 15
    rows: 200
    columns: 200
    index: 1

    BodyLayout {
        id: chartAreaID
        Layout.rowSpan: 166
        Layout.columnSpan: 148
        color: "transparent"
        QSignalClickArea {
            page: Enumerations.PAGE_FULL_PARAMETER
        }
    }
    BodyLayout {
        id: verticalAreaID
        Layout.rowSpan: 200
        Layout.columnSpan: 52
        radius: 10

        QGridLayout {
            anchors.top: parent.top
            anchors.topMargin: 5
            anchors.right: parent.right
            anchors.rightMargin: 5
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 10
            anchors.left: parent.left
            anchors.leftMargin: 5
            columns: 16
            rows: 100

            columnSpacing: 1
            rowSpacing: 1

            QCard {
                id: view1
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 20
                Layout.columnSpan: 16

                QEcgItem {
                    id: ecgItem
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    property int index: 0
                    minimumPixelSize: 90
                    lableheight: Math.round(spo2Item.height * 0.20)
                    lableWidth: Math.round(width * 0.23)
                  //  lablePixelSize: 12//minimumPixelSize * 0.145
                    alarmMinPixelSize: minimumPixelSize / 4.5
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.ECG_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view2
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 16
                Layout.columnSpan: 16

                QSpo2Item {
                    id: spo2Item
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    lableheight: ecgItem.lableheight
                    minimumPixelSize: 90
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    label.width: ecgItem.label.width
                  //  lablePixelSize: 12//minimumPixelSize * 0.145
                    alarmMinPixelSize: minimumPixelSize / 4.5
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.SPO2_COLOR)
                    property int index: 1
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view3
                visible:!dsGas.isGas
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 16
                Layout.columnSpan: 16

                QRespItem {
                    id: respItem
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    property int index: 2
                    minimumPixelSize: 90
                    lableheight: ecgItem.lableheight
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    label.width: ecgItem.label.width
                 //   lablePixelSize: 12//minimumPixelSize * 0.145
                    alarmMinPixelSize: minimumPixelSize / 4.5
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.RESP_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view4
                visible: dsGas.isGas
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 16
                Layout.columnSpan: 16

                QGasItem {
                    id: gasItem
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    property int index: 2
                    minimumPixelSize: 90
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    label.width: ecgItem.label.width
                    lableheight: ecgItem.lableheight
                 //   lableheight: parent.height * 0.20
                    lablePixelSize: 22//minimumPixelSize * 0.18
                  //  alarmMinPixelSize: minimumPixelSize / 4.5
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.GAS_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view5
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 16
                Layout.columnSpan: 16

                QIbp1Item {
                    id: ibp1Item
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    ibpchannel:Enumerations.IBP_CHANNEL_1
                    pressureFontSideSpace: 50
                    centerPressureRow: true
                    pressurePairSideSpace: 36
                    pixelSize: 92
                    ppvHorizontalOffset: 6
                    ppvFontScale: 1.15
                    property int index: 3
                    minimumPixelSize: 58
                    systolicLabelGap: 8
                    lableheight: ecgItem.lableheight
                    fitPressureLayout: true
                    pressureLabelBaseFontSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    label.width: Math.max(ecgItem.label.width, pressureLayoutLabelWidth)
                //    lablePixelSize: 22//minimumPixelSize * 0.145
                    alarmBottomMargin: 5
                    alarmMinPixelSize: minimumPixelSize / 3
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.IBP1_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                id: view6
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 16
                Layout.columnSpan: 16

                QIbp1Item {
                    id: ibp2Item
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    ibpchannel:Enumerations.IBP_CHANNEL_2
                    pressureFontSideSpace: 50
                    centerPressureRow: true
                    pressurePairSideSpace: 36
                    pixelSize: 92
                    ppvHorizontalOffset: 6
                    ppvFontScale: 1.15
                    property int index: 3
                    minimumPixelSize: 58
                    systolicLabelGap: 8
                    lableheight: ecgItem.lableheight
                    fitPressureLayout: true
                    pressureLabelBaseFontSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    label.width: Math.max(ecgItem.label.width, pressureLayoutLabelWidth)
                    //     lablePixelSize: 22//minimumPixelSize * 0.145
                    alarmBottomMargin: 5
                    alarmMinPixelSize: minimumPixelSize / 3
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.IBP2_COLOR)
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
                Layout.rowSpan: 16
                Layout.columnSpan: 16

                QNibpItem {
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    property int index: 0
                    lableWidth: Math.round(ecgItem.label.width * 1.15)
                    minimumPixelSize: 40
                    lableheight: ecgItem.lableheight
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                  //  lablePixelSize: 18//minimumPixelSize * 0.145
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.NIBP_COLOR)
                }



            }

        }
    }
    BodyLayout {
        id: horizontalAreaID
        Layout.rowSpan: 34
        Layout.columnSpan: 148
        radius: 15
        Layout.leftMargin: 5
        Layout.topMargin: 5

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

                QTimepieceItem{
                    id:timepieceItem
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    minimumPixelSize: 58
                    lableheight: ecgItem.lableheight
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    label.width: Math.round(ecgItem.label.width * 0.8)
                    lablePixelSize: 22//minimumPixelSize * 0.25
                    alarmMinPixelSize: minimumPixelSize / 3
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, color)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }
            QCard {
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 100
                Layout.columnSpan: 40

                QTempItem {
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    property int index: 1
                    lableWidth: parent.width * 0.20
                    lableheight: ecgItem.lableheight
                    lablePixelSize: 22//minimumPixelSize * 0.25
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    label.width: ecgItem.label.width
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
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                    property int index: 1
                    lableWidth: parent.width * 0.20
                    lableheight: ecgItem.lableheight
                    label.width: ecgItem.label.width
                 //   lablePixelSize: minimumPixelSize * 0.145
                    label.font.pixelSize: ecgItem.label.font.pixelSize
                    label.textScale: ecgItem.label.textScale
                    minimumPixelSize: 55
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
                        enabled: QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER
                        width: parent.width //* 0.8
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
        target: QDeviceProperty
        function onCurrentPageChanged() {
            if (QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER) {

                dsEcg.updateParam();
                dsSpo2.updateParam();
                dsResp.updateParam();
                dsIbp.updateParam();

                QDeviceProperty.chartWidth = chartAreaID.width
                QDeviceProperty.chartHeight = chartAreaID.height
                QDeviceProperty.cellWidth = chartAreaID.width
                QDeviceProperty.cellHeight = chartAreaID.height
                QDeviceProperty.currentParameters = [Enumerations.PARAMETER_ECG, Enumerations.PARAMETER_SPO2, Enumerations.PARAMETER_RESP, Enumerations.PARAMETER_IBP1]
                QDeviceProperty.countSignal = QDeviceProperty.currentParameters.length


                QDeviceProperty.boxHeightEcg = ecgItem.height
                QDeviceProperty.boxHeightSpo2 = spo2Item.height
                QDeviceProperty.boxHeightResp = respItem.height > 0 ? respItem.height:gasItem.height
                QDeviceProperty.boxHeightGas = gasItem.height
                QDeviceProperty.boxHeightIBP1 = ibp1Item.height
                QDeviceProperty.boxHeightIBP2 = ibp2Item.height

                dsDB.getParameterList();
            }
        }
        function onDockStateChanged() {

            if (QDeviceProperty.currentPage === Enumerations.PAGE_FULL_PARAMETER) {
                QDeviceProperty.chartWidth = chartAreaID.width
                QDeviceProperty.chartHeight = chartAreaID.height

                QDeviceProperty.boxHeightEcg = ecgItem.height
                QDeviceProperty.boxHeightSpo2 = spo2Item.height
                QDeviceProperty.boxHeightResp = respItem.height
                QDeviceProperty.boxHeightGas = gasItem.height
                QDeviceProperty.boxHeightIBP1 = ibp1Item.height
                QDeviceProperty.boxHeightIBP2 = ibp2Item.height
            }
        }
    }
}
