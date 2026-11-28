import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Bedside.Io.Extra 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/setting"

Item {
    id: root
    width: parent.width
    height: parent.height * 0.95
    clip: true
    property int minimumPixelSize: 15
    property alias stackLayout: stacklayout
    property int perItemSize: 11

    // باز کردن منوی Review روی تب "NIBP List" (index 3). همان مراحل OpenMenu.openMenu() است،
    // ولی Review.currentTabIndex (تب پیش‌فرض ورود عادی به Review) را عمداً تغییر نمی‌دهد.
    function openNibpListReview() {
        dsDevice.playeSound(3) // SOUND_TARGET_TOUCH
        GeneralSetting.menu.opened = true
        GeneralSetting.menu.name = Review.name
        GeneralSetting.menu.tabs = Review.tabs
        GeneralSetting.menu.currentTabIndex = 3
        GeneralSetting.menu.icon = Review.icon
        GeneralSetting.menu.model.children = Review.model.children ? Review.model.children : []
        GeneralSetting.menu.buttons = Review.buttons.children ? Review.buttons.children : []
        if (GeneralSetting.menu.isMainMenu)
            GeneralSetting.menu.isMainMenu = false
        if (!QDeviceProperty.menuOpened)
            QDeviceProperty.menuState = QConst.MENU_STATE_OPEN
    }

    ListModel {
        id: nibpModels
    }
    ListModel {
        id: paramModels
    }



    StackLayout {
        id: stacklayout
        width: parent.width
        height: parent.height * 0.85
        //antialiasing: true
        currentIndex: tabbar.currentIndex

        // TAP 1 ***********************************************************
        Rectangle {
            color: "transparent"
            Layout.alignment: Layout.Center
            width: parent.width
            height: parent.height
            radius: 10
            clip: true
            anchors.topMargin: 5
            // header and list are placed with anchors (a Column ignores anchored children)
            Item {
                anchors.fill: parent
                Rectangle {
                    id: header
                    // = 10% of the list height (list = parent - header), without the height binding loop
                    height: parent.height / 11
                    radius: 5
                    anchors.top: parent.top
                    anchors.topMargin: -5
                    width: particleList1.width * 0.95
                    anchors.horizontalCenter: parent.horizontalCenter
                    color: Colors.theme.background

                    z: 2

                    // ضربه روی هدر کارت -> باز شدن منوی Review روی تب "NIBP List" (index 3).
                    // عمداً فقط روی هدر (نه روی خود ListView) گذاشته شده تا اسکرول لیست مختل نشود.
                    MouseArea {
                        anchors.fill: parent
                        onClicked: root.openNibpListReview()
                    }

                    Row {
                        id: headerRow1
                        anchors.fill: parent
                        anchors.topMargin: 5
                        anchors.leftMargin: 4
                        // فقط ۴ ستون: DATE | TIME | NIBP | PR  (مجموع سهم‌ها = ۱)
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow1.width * 0.22
                            text: qsTr("DATE")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: (minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))) * 0.75
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: "white"
                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0

                            background: Rectangle {
                                anchors.fill: parent
                                color: Qt.darker(
                                           Colors.theme.foreground,
                                           1.2)
                                radius: 5
                            }
                        }
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow1.width * 0.16
                            text: qsTr("TIME")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: (minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))) * 0.75
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: "white"
                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0

                            background: Rectangle {
                                anchors.fill: parent
                                color: Qt.darker(
                                           Colors.theme.foreground,
                                           1.2)
                                radius: 5
                            }
                        }
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow1.width * 0.38
                            text: qsTr("NIBP")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: Qt.darker(
                                       Colors.theme.foreground,
                                       1.2)
                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0
                            background: Rectangle {
                                anchors.fill: parent
                                color: QConst.NIBP_COLOR
                                radius: 5
                            }
                        }
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow1.width * 0.24
                            text: qsTr("PR")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: Qt.darker(
                                       Colors.theme.foreground,
                                       1.2)
                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0
                            background: Rectangle {
                                anchors.fill: parent
                                color: QConst.NIBP_COLOR
                                radius: 5
                            }
                        }
                    }
                }

                ListView {
                    id: particleList1

                    width: parent.width
                    height: parent.height - header.height

                    anchors.top: header.bottom
                    anchors.topMargin: 15

                    interactive: true
                    model: paramModels
                    //  headerPositioning: ListView.OverlayHeader
                    clip: true
                    spacing: -2

                    populate: Transition {
                        NumberAnimation {
                            properties: "x,y"
                            duration: 100
                        }
                        NumberAnimation {
                            property: "opacity"
                            easing.type: Easing.InQuart
                            from: 0
                            to: 1
                            duration: 100
                        }
                    }
                    addDisplaced: Transition {
                        NumberAnimation {
                            properties: "x,y"
                            duration: 100
                        }
                    }
                    moveDisplaced: Transition {
                        NumberAnimation {
                            properties: "x,y"
                            duration: 100
                        }
                    }
                    remove: Transition {
                        ParallelAnimation {
                            NumberAnimation {
                                property: "opacity"
                                to: 0
                                duration: 100
                            }
                            NumberAnimation {
                                properties: "x,y"
                                to: 100
                                duration: 100
                            }
                        }
                    }

                    delegate: Item {
                        height:  25
                        width: particleList1.width * 0.95
                        anchors.horizontalCenter: parent.horizontalCenter
                        z: 0
                        clip: true
                        Rectangle {
                            anchors.fill: parent
                            anchors.margins: 1
                            radius: 4
                            color: index % 2 === 0 ? "transparent" : Qt.rgba(1, 1, 1, 0.04)
                        }
                        // تپ روی هر ردیف هم منوی Review > NIBP List را باز می‌کند؛ درگ همچنان اسکرول لیست است
                        MouseArea {
                            anchors.fill: parent
                            onClicked: root.openNibpListReview()
                        }
                        Row {
                            id: dataRow1
                            anchors.fill: parent
                            spacing: -2
                            anchors.leftMargin: 4
                            QText {
                                anchors.verticalCenter: parent.verticalCenter
                                width: dataRow1.width * 0.22
                                text: model.date
                                color: "white"
                                minimumPixelSize: root.minimumPixelSize
                                font.pixelSize: minimumPixelSize + Math.round(
                                                    Math.sqrt(
                                                        parent.width * 0.1 + parent.height * 0.1))
                                horizontalAlignment: Text.AlignHCenter
                            }
                            QText {
                                anchors.verticalCenter: parent.verticalCenter
                                width: dataRow1.width * 0.16
                                text: model.time
                                color: "white"
                                minimumPixelSize: root.minimumPixelSize
                                font.pixelSize: minimumPixelSize + Math.round(
                                                    Math.sqrt(
                                                        parent.width * 0.1 + parent.height * 0.1))
                                horizontalAlignment: Text.AlignHCenter
                            }
                            QText {
                                anchors.verticalCenter: parent.verticalCenter
                                width: dataRow1.width * 0.38
                                text: model.NIBP
                                color: model.nibpHasError ? "#e74c3c" : QConst.NIBP_COLOR
                                font.bold: model.nibpHasError
                                minimumPixelSize: model.nibpHasError ? root.minimumPixelSize * 0.7 : root.minimumPixelSize
                                font.pixelSize: (minimumPixelSize + Math.round(
                                                    Math.sqrt(
                                                        parent.width * 0.1 + parent.height * 0.1))) * (model.nibpHasError ? 0.7 : 1)
                                wrapMode: Text.WordWrap
                                horizontalAlignment: Text.AlignHCenter
                            }
                            QText {
                                anchors.verticalCenter: parent.verticalCenter
                                width: dataRow1.width * 0.24
                                text: model.pr
                                color: QConst.NIBP_COLOR
                                minimumPixelSize: root.minimumPixelSize
                                font.pixelSize: minimumPixelSize + Math.round(
                                                    Math.sqrt(
                                                        parent.width * 0.1 + parent.height * 0.1))
                                horizontalAlignment: Text.AlignHCenter
                            }
                        }
                    }
                }
            }
        }

        // TAP 2 ***********************************************************
        Rectangle {
            color: "transparent"
            Layout.alignment: Layout.Center
            width: parent.width
            height: parent.height
            radius: 10
            clip: true
            anchors.topMargin: 5
            ListView {
                id: particleList2
                anchors.fill: parent
                interactive: true
                model: nibpModels
                headerPositioning: ListView.OverlayHeader
                clip: true
                header: Rectangle {
                    height: particleList2.height * 0.1
                    radius: 5
                    z: 2
                    anchors.topMargin: 2
                    width: particleList1.width * 0.95
                    anchors.horizontalCenter: parent.horizontalCenter
                    color: Colors.theme.background
                    Row {
                        id: headerRow2
                        anchors.fill: parent
                        anchors.topMargin: 5
                        spacing: 5
                        anchors.leftMargin: 4
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow2.width / 6
                            text: qsTr("TIME")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: (minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))) * 0.75
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: "white"

                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0

                            background: Rectangle {
                                anchors.fill: parent
                                color: Qt.darker(
                                           Colors.theme.foreground,
                                           1.2)
                                radius: 5
                            }
                        }
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow2.width / 6
                            text: qsTr("SYS")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: Qt.darker(
                                       Colors.theme.foreground,
                                       1.2)

                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0

                            background: Rectangle {
                                anchors.fill: parent
                                color: QConst.NIBP_COLOR
                                radius: 5
                            }
                        }
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow2.width / 6
                            text: qsTr("DIA")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: Qt.darker(
                                       Colors.theme.foreground,
                                       1.2)

                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0

                            background: Rectangle {
                                anchors.fill: parent
                                color: QConst.NIBP_COLOR
                                radius: 5
                            }
                        }
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow2.width / 6
                            text: qsTr("MAP")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: Qt.darker(
                                       Colors.theme.foreground,
                                       1.2)

                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0

                            background: Rectangle {
                                anchors.fill: parent
                                color: QConst.NIBP_COLOR
                                radius: 5
                            }
                        }
                        Label {
                            horizontalAlignment: Text.AlignHCenter
                            width: headerRow2.width / 6 * 2
                            text: qsTr("NIBP")+ mytrans.emptyString
                            minimumPixelSize: root.minimumPixelSize
                            font {
                                pixelSize: minimumPixelSize + Math.round(
                                               Math.sqrt(
                                                   parent.width * 0.1 + parent.height * 0.1))
                                bold: true
                                family: "Ubuntu Condensed"
                            }
                            color: Qt.darker(
                                       Colors.theme.foreground,
                                       1.2)

                            rightInset: 0
                            leftInset: 0
                            bottomInset: 0
                            topInset: 0

                            background: Rectangle {
                                anchors.fill: parent
                                color: QConst.NIBP_COLOR
                                radius: 5
                            }
                        }
                    }
                }

                delegate: Item {
                    z: 0
                    height: (root.width / root.perItemSize) - 2
                    width: particleList1.width * 0.95
                    anchors.horizontalCenter: parent == null ? undefined : parent.horizontalCenter
                    clip: true
                    Row {
                        id: dataRow2
                        anchors.fill: parent
                        spacing: 5
                        anchors.leftMargin: 4
                        QText {
                            anchors.verticalCenter: parent.verticalCenter
                            width: dataRow2.width / 6
                            text: model.time
                            minimumPixelSize: root.minimumPixelSize
                            font.pixelSize: minimumPixelSize + Math.round(
                                                Math.sqrt(
                                                    parent.width * 0.1 + parent.height * 0.1))
                            horizontalAlignment: Text.AlignHCenter
                        }
                        QText {
                            anchors.verticalCenter: parent.verticalCenter
                            width: dataRow2.width / 6
                            text: model.sys
                            minimumPixelSize: root.minimumPixelSize
                            font.pixelSize: minimumPixelSize + Math.round(
                                                Math.sqrt(
                                                    parent.width * 0.1 + parent.height * 0.1))
                            horizontalAlignment: Text.AlignHCenter
                        }
                        QText {
                            anchors.verticalCenter: parent.verticalCenter
                            width: dataRow2.width / 6
                            text: model.dia
                            minimumPixelSize: root.minimumPixelSize
                            font.pixelSize: minimumPixelSize + Math.round(
                                                Math.sqrt(
                                                    parent.width * 0.1 + parent.height * 0.1))
                            horizontalAlignment: Text.AlignHCenter
                        }
                        QText {
                            anchors.verticalCenter: parent.verticalCenter
                            width: dataRow2.width / 6
                            text: model.map
                            minimumPixelSize: root.minimumPixelSize
                            font.pixelSize: minimumPixelSize + Math.round(
                                                Math.sqrt(
                                                    parent.width * 0.1 + parent.height * 0.1))
                            horizontalAlignment: Text.AlignHCenter
                        }
                        QText {
                            anchors.verticalCenter: parent.verticalCenter
                            width: dataRow2.width / 6 * 2
                            text: model.nibp
                            color: model.nibpHasError ? "#e74c3c" : QConst.NIBP_COLOR
                            font.bold: model.nibpHasError
                            minimumPixelSize: model.nibpHasError ? root.minimumPixelSize * 0.7 : root.minimumPixelSize
                            font.pixelSize: (minimumPixelSize + Math.round(
                                                Math.sqrt(
                                                    parent.width * 0.1 + parent.height * 0.1))) * (model.nibpHasError ? 0.7 : 1)
                            wrapMode: Text.WordWrap
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }
                }
                populate: Transition {
                    NumberAnimation {
                        properties: "x,y"
                        duration: 200
                    }
                    NumberAnimation {
                        property: "opacity"
                        easing.type: Easing.InQuart
                        from: 0
                        to: 1
                        duration: 200
                    }
                }
                addDisplaced: Transition {
                    NumberAnimation {
                        properties: "x,y"
                        duration: 1000
                    }
                }
                moveDisplaced: Transition {
                    NumberAnimation {
                        properties: "x,y"
                        duration: 1000
                    }
                }
                remove: Transition {
                    ParallelAnimation {
                        NumberAnimation {
                            property: "opacity"
                            to: 0
                            duration: 1000
                        }
                        NumberAnimation {
                            properties: "x,y"
                            to: 100
                            duration: 1000
                        }
                    }
                }
            }
        }
    }

    Connections {
        target: dsDB
        function onParameterListDataChanged(data) {
           // console.log("Data received:", data.model.length, "records")

            paramModels.clear()
            nibpModels.clear()

            for (var i = 0; i < data.model.length; ++i) {

                var item = data.model[i]

                var hasError = (item.nibpMsgError || 0) !== Enumerations.NIBP_ERROR_MESSAGE_N0_ERROR
                var nibpText = hasError
                        ? QConverter.nibpErrorMessageToString(item.nibpMsgError)
                        : (item.nibp !== null && item.nibp !== undefined ? String(item.nibp) : "--")

                // nibpTime = زمان واقعی قرائت NIBP (همون چیزی که NIBPList.qml هم استفاده می‌کنه)،
                // نه timestamp ردیف ttrend که فقط زمان ذخیره‌ی دوره‌ای batch است
                var itemDate = Qt.formatDate(new Date(item.nibpTime), "yyyy-MM-dd")
                var itemTime = Qt.formatTime(new Date(item.nibpTime), "hh:mm")

                paramModels.append({
                                       date: itemDate,

                                       time: itemTime,

                                       ecg: item.hr !== null
                                            ? String(item.hr)
                                            : "--",

                                       spo2: item.spo2 !== null
                                             ? String(item.spo2)
                                             : "--",

                                       resp: item.rr !== null
                                             ? String(item.rr)
                                             : "--",

                                       NIBP: nibpText,
                                       nibpHasError: hasError,

                                       pr: item.pr !== null && item.pr !== undefined
                                           ? String(item.pr)
                                           : "--"
                                   })

                // تب دوم (SYS/DIA/MAP) قبلا اصلا پر نمی‌شد - این حلقه همان داده را برای هر دو تب می‌فرستد
                nibpModels.append({
                                       date: itemDate,
                                       time: itemTime,
                                       sys: (!hasError && item.nibpSys > 0) ? String(item.nibpSys) : "--",
                                       dia: (!hasError && item.nibpDia > 0) ? String(item.nibpDia) : "--",
                                       map: (!hasError && item.nibpMean > 0) ? String(item.nibpMean) : "--",
                                       nibp: nibpText,
                                       nibpHasError: hasError
                                   })
            }

           // console.log("Parameter model count:",paramModels.count)

        }
    }
}
