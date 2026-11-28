import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/models/parameters"
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/views"
import "qrc:/qml/layout"
import "qrc:/setting"

QGridLayout {
    id: root
    columnSpacing: -4
    rowSpacing: 2
    anchors {
        top: parent.top
        topMargin: 5
        right: parent.right
        rightMargin: 10
        left: parent.left
        leftMargin: 5
        bottom: parent.bottom
        bottomMargin: 10
    }
    width: parent.width
    height: parent.height
    rows: 205
    columns: 205
    index: 2
    //antialiasing: true
    flow: GridLayout.TopToBottom
    layoutDirection: Qt.LeftToRight
    smooth: true

  //  property int gridMode: Setting.page.bigNumericGridMode
    property int rowCellCount: 2
    property int colCellCountt: 3

    QCard {
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true
        QEcgItem {
            id: ecgItem
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            width: parent.width
            height: parent.height //* 0.8
            z: 1
            bigMode: true
            minimumPixelSize: 180
            lableheight: height * 0.12
            lablePixelSize: minimumPixelSize * 0.13
            lableWidth: width * 0.23
            onColorChanged: if (parent)
                                parent.itemColor = color

            onParentChanged: {
                if (parent) {
                    parent.setting = setting
                    parent.itemColor = color
                }
            }
            onLongPressedChanged: parent.setBorderColor(longPressed, color)
            Component.onCompleted: parent.itemColor = color
        }
    }

    QCard {
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true

        QSpo2Item {
            id: spo2Item
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            width: parent.width
            height: parent.height //* 0.8
            z: 1
            bigMode: true
            minimumPixelSize: 190
            paramScale: 0.13
            lableheight: height * 0.12
            lablePixelSize: minimumPixelSize * 0.18
            lableWidth: width * 0.23
            label.font.pixelSize: ecgItem.label.font.pixelSize
            label.textScale: ecgItem.label.textScale
            onColorChanged: if (parent)
                                parent.itemColor = color
            onParentChanged: {
                if (parent) {
                    parent.setting = setting
                    parent.itemColor = color
                }
            }
            onLongPressedChanged: parent.setBorderColor(longPressed, color)
            Component.onCompleted: parent.itemColor = color
        }

        QCard {
            Layout.rowSpan: root.rows / root.rowCellCount
            Layout.columnSpan: root.columns / root.colCellCountt
            Layout.preferredWidth: root.prefWidth(this)
            Layout.preferredHeight: root.prefHeight(this)
            color: "red"
        }
    }

    QCard {
        visible: !dsGas.isGas
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true

        QRespItem {
            id: respItem
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            width: parent.width
            height: parent.height //* 0.8
            z: 1
            minimumPixelSize: 180
            bigMode: true
            lableheight: height * 0.12
            lablePixelSize: minimumPixelSize * 0.115
            lableWidth: width * 0.23
            label.font.pixelSize: ecgItem.label.font.pixelSize
            label.textScale: ecgItem.label.textScale
            onColorChanged: if (parent)
                                parent.itemColor = color
            onParentChanged: {
                if (parent) {
                    parent.setting = setting
                    parent.itemColor = color
                }
            }
            onLongPressedChanged: parent.setBorderColor(longPressed, color)
            Component.onCompleted: parent.itemColor = color
        }

        QCard {
            Layout.rowSpan: root.rows / root.rowCellCount
            Layout.columnSpan: root.columns / root.colCellCountt
            Layout.preferredWidth: root.prefWidth(this)
            Layout.preferredHeight: root.prefHeight(this)
            color: "red"
        }
    }
    QCard {
        visible: dsGas.isGas
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true

        QGasItem {
            id: gasItem
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            width: parent.width
            height: parent.height //* 0.8
            z: 1
            minimumPixelSize: 180
            bigMode: true
            lableheight: height * 0.12
            lablePixelSize: minimumPixelSize * 0.09
            lableWidth: width * 0.23
            label.font.pixelSize: ecgItem.label.font.pixelSize
            label.textScale: ecgItem.label.textScale
            onColorChanged: if (parent)
                                parent.itemColor = color
            onParentChanged: {
                if (parent) {
                    parent.setting = setting
                    parent.itemColor = color
                }
            }
            onLongPressedChanged: parent.setBorderColor(longPressed, color)
            Component.onCompleted: parent.itemColor = color
        }

        QCard {
            Layout.rowSpan: root.rows / root.rowCellCount
            Layout.columnSpan: root.columns / root.colCellCountt
            Layout.preferredWidth: root.prefWidth(this)
            Layout.preferredHeight: root.prefHeight(this)
            color: "red"
        }
    }

    QCard {
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true

        QIbp1Item {
            id: ibp1Item
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            pressureFontSideSpace: 50
            centerPressureRow: true
            pixelSize: 92
            width: parent.width
            height: parent.height //* 0.8
            z: 1
            minimumPixelSize: 100
            alightmentCenter: true
            bigMode: true
            lableheight: height * 0.12
            lablePixelSize: minimumPixelSize * 0.18
            lableWidth: width * 0.23
            label.font.pixelSize: ecgItem.label.font.pixelSize
            label.textScale: ecgItem.label.textScale
            ppvbuttomMargin: 60
            onColorChanged: if (parent)
                                parent.itemColor = color
            onParentChanged: {
                if (parent) {
                    parent.setting = setting
                    parent.itemColor = color
                }
            }

            onLongPressedChanged: parent.setBorderColor(longPressed, color)
            Component.onCompleted: parent.itemColor = color
        }

        QCard {
            Layout.rowSpan: root.rows / root.rowCellCount
            Layout.columnSpan: root.columns / root.colCellCountt
            Layout.preferredWidth: root.prefWidth(this)
            Layout.preferredHeight: root.prefHeight(this)
            color: "red"
        }
    }
    QCard {
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true

        QNibpItem {
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            width: parent.width
            height: parent.height
            z: 1
            bigMode: true
            minimumPixelSize: 100
            lableheight: ecgItem.lableheight
            lablePixelSize: minimumPixelSize * 0.12
            lableWidth: width * 0.27
            label.font.pixelSize: ecgItem.label.font.pixelSize
            label.textScale: ecgItem.label.textScale
            onColorChanged: if (parent)
                                parent.itemColor = color
            onParentChanged: {
                if (parent) {
                    parent.setting = setting
                    parent.itemColor = color
                }
            }
            onLongPressedChanged: parent.setBorderColor(longPressed, color)
        }

        QCard {
            Layout.rowSpan: root.rows / root.rowCellCount
            Layout.columnSpan: root.columns / root.colCellCountt
            Layout.preferredWidth: root.prefWidth(this)
            Layout.preferredHeight: root.prefHeight(this)
            color: "red"
        }
    }

    QCard {
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true

        QTempItem {
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            width: parent.width
            height: parent.height
            bigMode: true
            lableheight: height * 0.12
            minimumPixelSize: 60
            lablePixelSize: minimumPixelSize * 0.40
            lableWidth: width * 0.23
            label.font.pixelSize: ecgItem.label.font.pixelSize
            label.textScale: ecgItem.label.textScale
            onLongPressedChanged: parent.setBorderColor(longPressed,
                                                        QConst.TEMP_COLOR)
        }

        QCard {
            Layout.rowSpan: root.rows / root.rowCellCount
            Layout.columnSpan: root.columns / root.colCellCountt
            Layout.preferredWidth: root.prefWidth(this)
            Layout.preferredHeight: root.prefHeight(this)
            color: "red"
        }
    }
    QCard {
        Layout.rowSpan: root.rows / root.rowCellCount
        Layout.columnSpan: root.columns / root.colCellCountt
        Layout.preferredWidth: root.prefWidth(this)
        Layout.preferredHeight: root.prefHeight(this)
        radius: 15
        defaultBorderColor: Colors.theme.foreground
        border.width: 2
        border.color: defaultBorderColor
        color: "transparent"
        clip: true
        visible: false
        enabled: false

        QParameterListView {
            enabled: QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC
            width: parent.width
            height: parent.height
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 5
            stackLayout.anchors.top: tabbar.bottom
            stackLayout.anchors.topMargin: 0
            minimumPixelSize: 22
            QTabSwicher {
                id: tabbar
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }

        QCard {
            Layout.rowSpan: root.rows / root.rowCellCount
            Layout.columnSpan: root.columns / root.colCellCountt
            Layout.preferredWidth: root.prefWidth(this)
            Layout.preferredHeight: root.prefHeight(this)
            color: "red"
        }
    }
    Connections {
        target: QDeviceProperty
        function onCurrentPageChanged() {
            if (QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC) {

                dsEcg.updateParam();
                dsSpo2.updateParam();
                dsResp.updateParam();
                dsIbp.updateParam();

                QDeviceProperty.chartWidth = root.width
                QDeviceProperty.chartHeight = root.height
                QDeviceProperty.cellWidth = (root.width / colCellCountt) - 10
                QDeviceProperty.cellHeigh = (root.height / rowCellCount) - 10
                QDeviceProperty.currentParameters = [Enumerations.PARAMETER_ECG, Enumerations.PARAMETER_RESP, Enumerations.PARAMETER_NIBP, Enumerations.PARAMETER_SPO2, Enumerations.PARAMETER_IBP1, Enumerations.PARAMETER_TEMP]
                QDeviceProperty.countSignal = QDeviceProperty.currentParameters.length

                QDeviceProperty.boxHeightEcg = (ecgItem.height / colCellCountt) + 15
                QDeviceProperty.boxHeightSpo2 = (spo2Item.height / colCellCountt) - 10
                QDeviceProperty.boxHeightResp = (respItem.height / colCellCountt) - 10
                QDeviceProperty.boxHeightGas = (gasItem.height / colCellCountt) - 10
                QDeviceProperty.boxHeightIBP1 = (ibp1Item.height / colCellCountt) - 10
                QDeviceProperty.boxHeightIBP2 = 0
            }
            function onDockStateChanged() {
                if (QDeviceProperty.currentPage === Enumerations.PAGE_BIG_NUMERIC) {
                    QDeviceProperty.chartWidth = root.width
                    QDeviceProperty.chartHeight = root.height
                    QDeviceProperty.cellWidth = (root.width / colCellCountt) - 10
                    QDeviceProperty.cellHeigh = (root.height / rowCellCount) - 10

                    QDeviceProperty.boxHeightEcg = (ecgItem.height / colCellCountt) - 10
                    QDeviceProperty.boxHeightSpo2 = (spo2Item.height / colCellCountt) - 10
                    QDeviceProperty.boxHeightResp = (respItem.height / colCellCountt) - 10
                    QDeviceProperty.boxHeightGas = (gasItem.height / colCellCountt) - 10
                    QDeviceProperty.boxHeightIBP1 = (ibp1Item.height / colCellCountt) - 10
                    QDeviceProperty.boxHeightIBP2 = 0
                }
            }
        }
    }
}
