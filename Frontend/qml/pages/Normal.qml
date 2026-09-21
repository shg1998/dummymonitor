import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/parameters"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/layout"
import "qrc:/setting"

QGridLayout {
    id: root
    anchors.fill: parent
    anchors.top: parent.top
    anchors.topMargin: 5
    anchors.right: parent.right
    anchors.rightMargin: 15
    rows: 200
    columns: 200
    index: 0

    BodyLayout {
        id: chartAreaID
        Layout.rowSpan: 200
        Layout.columnSpan: 148
        color: "transparent"
        //this area is null area for show signals
        Component.onCompleted: {
            QDeviceProperty.chartWidth = width
            QDeviceProperty.chartHeight = height
        }
        //        onWidthChanged: {
        //            if (width > 0 && QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
        //                QDeviceProperty.chartWidth = height
        //            }
        //        }

        //        onHeightChanged: {
        //            if (height > 0 && QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
        //                QDeviceProperty.chartHeight = height
        //            }
        //        }
    }
    BodyLayout {
        Layout.rowSpan: 200
        Layout.columnSpan: 52
        radius: 10

        QGridLayout {
            anchors.top: parent.top
            anchors.topMargin: 5
            anchors.right: parent.right
            anchors.rightMargin: 5
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            anchors.left: parent.left
            anchors.leftMargin: 5
            rows: 100
            columns: 100
            columnSpacing: 1
            rowSpacing: 2

            QCard {
                id: view1
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: view3.visible ? 17:25
                Layout.columnSpan: 100

                QEcgItem {
                    id: ecgItem
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                    minimumPixelSize: view3.visible ?  90 :100
                    property int index: 0
                    onLongPressedChanged: {parent.setBorderColor(
                                               longPressed, QConst.ECG_COLOR)
                    }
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
                Layout.rowSpan: 12
                Layout.columnSpan: 100
                QEcgArrt {
                    id: arr
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                    visible: !ecgItem.bigMode
                    minimumPixelSize: view3.visible ?  70 :70
                    width:parent.width
                    height:parent.height
                    onLongPressedChanged: {parent.setBorderColor(
                                               longPressed, QConst.ECG_COLOR)
                    }
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                }
            }

            QCard {
                id: view3
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: 16
                Layout.columnSpan: 100
                visible: (dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_3 ? false : true)
                         && dsEcg.ecgSetting.stAnalyze

                onVisibleChanged: {
                    if (QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
                        updateEcgHeightTimer.restart()
                    }
                }

                QSTItem {
                    id: stView
                    width: parent.width
                    height: parent.height
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                    visible: parent.visible
                    minimumPixelSize: view3.visible ?  70 :70
                    anchors.bottom: parent.bottom
                    opacity: visible ? 1 : 0
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.ECG_COLOR)

                }
            }
            QCard {
                id: view4
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: view3.visible ? 17:18
                Layout.columnSpan: 100
                QSpo2Item {
                    id: spo2Item
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                    minimumPixelSize:  view3.visible ?  90 :100
                    property int index: 1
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
                Layout.rowSpan: view3.visible ? 18:21
                Layout.columnSpan:100

                onVisibleChanged: {
                    if (QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
                        updateEcgHeightTimer.restart()
                    }
                }

                QRespItem {
                    id: respItem
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                    minimumPixelSize:  view3.visible ?  90 :100
                    property int index: 2
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.RESP_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                    onHeightChanged: {
                        if (height > 0 && QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
                            QDeviceProperty.boxHeightResp = height
                        }
                    }

                }
            }
            QCard {
                id: view6
                visible: dsGas.isGas
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: view3.visible ? 18:21
                Layout.columnSpan:100

                onVisibleChanged: {
                    if (QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
                        updateEcgHeightTimer.restart()
                    }
                }

                QGasItem {
                    id: gasItem
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                    minimumPixelSize:  view3.visible ?  90 :100
                    property int index: 2
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.GAS_COLOR)
                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }
                    onHeightChanged: {
                        if (height > 0 && QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
                            QDeviceProperty.boxHeightGas = height
                        }
                    }
                }
            }

            QCard {
                id: view7
                Layout.preferredWidth: parent.prefWidth(this)
                Layout.preferredHeight: parent.prefHeight(this)
                Layout.rowSpan: view3.visible ?  21 :25
                Layout.columnSpan: 100

                QIbp1Item {
                    id: ibp1Item
                    enabled: QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL
                    minimumPixelSize: 65
                    property int index: 3
                    onLongPressedChanged: parent.setBorderColor(
                                              longPressed, QConst.IBP1_COLOR)

                    onColorChanged: {
                        if (parent)
                            parent.itemColor = color
                    }

                }
            }

        }
    }

    Timer {
        id: updateEcgHeightTimer
        interval: 100
        repeat: false

        onTriggered: {
            if (QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {


                QDeviceProperty.boxHeightEcg =
                        ecgItem.height
                        + arr.height
                        + (view3.visible ? stView.height : 0)

                QDeviceProperty.boxHeightSpo2 = spo2Item.height
                QDeviceProperty.boxHeightResp = respItem.height > 0 ? respItem.height:gasItem.height
                QDeviceProperty.boxHeightGas = gasItem.height > 0 ? gasItem.height:respItem.height
                QDeviceProperty.boxHeightIBP1 = ibp1Item.height
                QDeviceProperty.boxHeightIBP2 = 0
            }
        }
    }

    Connections {
        target: QDeviceProperty
        function onCurrentPageChanged() {
            if (QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {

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

                QDeviceProperty.boxHeightEcg = ecgItem.height + arr.height + (view3.visible ? stView.height : 0)
                QDeviceProperty.boxHeightSpo2 = spo2Item.height
                QDeviceProperty.boxHeightResp = respItem.height > 0 ? respItem.height:gasItem.height
                QDeviceProperty.boxHeightGas = gasItem.height > 0 ? gasItem.height:respItem.height
                QDeviceProperty.boxHeightIBP1 = ibp1Item.height
                QDeviceProperty.boxHeightIBP2 = 0

            }
        }
        function onDockStateChanged() {
            if (QDeviceProperty.currentPage === Enumerations.PAGE_NORMAL) {
                QDeviceProperty.chartWidth = chartAreaID.width
                QDeviceProperty.chartHeight = chartAreaID.height
                QDeviceProperty.cellWidth = chartAreaID.width
                QDeviceProperty.cellHeight = chartAreaID.height
                QDeviceProperty.currentParameters = [Enumerations.PARAMETER_ECG, Enumerations.PARAMETER_SPO2, Enumerations.PARAMETER_RESP, Enumerations.PARAMETER_IBP1]

                QDeviceProperty.boxHeightEcg = ecgItem.height + arr.height + stView.height
                QDeviceProperty.boxHeightSpo2 = spo2Item.height
                QDeviceProperty.boxHeightResp = respItem.height
                QDeviceProperty.boxHeightGas = gasItem.height
                QDeviceProperty.boxHeightIBP1 = ibp1Item.height
                QDeviceProperty.boxHeightIBP2 = 0
            }
        }
    }
}
