pragma Singleton


import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.1

import "qrc:/qml/models"
import "qrc:/qml/style"


QtObject {
    id: root
    objectName: "AboutSetting"
    property string name: qsTr("About")+ mytrans.emptyString
    property string icon: "info"
    property var tabs: [qsTr("Softwareinfo")+ mytrans.emptyString, qsTr("Contactus")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex: 1
    property var buttons
    property var limits
    property bool isInitMode: false
    property var model
    //item
    property var initialize
    property var softwareinfo
    property var contactus

    property var serviceData: ({})
    property var versionData

    Component.onCompleted: {
        dsDevice.getVersion();
    }

    buttons: VisualItemModel {}

    softwareinfo: ObjectModel {
        Item{
            id: conection
            Connections {
                target: dsDevice
                function onStatusServiceChanged(serviceMap){
                    //  console.log(JSON.stringify(serviceMap))
                    serviceData = serviceMap

                }
                function onStatusVersionChanged(versionMap){
                    // console.log(JSON.stringify(versionMap))
                    versionData = versionMap
                    versionTextBedAB.text =  versionData["AnalogBoards"]|| "N/A";
                    versionTextBedSP.text =  versionData["SignalProc"]|| "N/A";
                    versionTextBedALM.text = versionData["Alarm"]|| "N/A";
                    versionTextBedREC.text = versionData["Recorder"]|| "N/A";
                    versionTextBedNET.text = versionData["Network"]|| "N/A";
                    versionTextBedUI.text =  versionData["UI"]|| "N/A";
                    versionTextBedOS.text =  versionData["OS"]|| "N/A";

                }

            }
            Timer {
                interval: 1000  // هر ثانیه یک‌بار آپدیت شود
                running: true
                repeat: true
                onTriggered: {
                    if (!serviceData) return;
                    uptimeTextBedAB.text = conection.getUptime(serviceData["BEDAB"])
                    uptimeTextBedSP.text = conection.getUptime(serviceData["BEDSP"])
                    uptimeTextBedALM.text = conection.getUptime(serviceData["BEDALM"])
                    uptimeTextBedREC.text = conection.getUptime(serviceData["BEDREC"])
                    uptimeTextBedNET.text = conection.getUptime(serviceData["BEDNET"])
                    uptimeTextBedUI.text = conection.getUptime(serviceData["BEDUI"])
                    uptimeTextOS.text = conection.getUptime(serviceData["OS"])
                }
            }
            function getUptime(startTime) {
                if (!startTime) return "UpTime:--";

                let startDate = new Date(startTime);
                let now = new Date();

                let diff = Math.floor((now - startDate) / 1000);

                let days = Math.floor(diff / 86400);
                let hours = Math.floor((diff % 86400) / 3600);
                let minutes = Math.floor((diff % 3600) / 60);
                let seconds = diff % 60;

                let uptimeStr = "UpTime: ";
                if (days > 0) uptimeStr += `${days}d `;
                if (hours > 0) uptimeStr += `${hours}h `;
                if (minutes > 0) uptimeStr += `${minutes}m `;
                uptimeStr += ` ${seconds}s `;

                return uptimeStr;
            }


        }
        RowLayout {
            id: gridView
            width: parent.width - 30
            height: 100
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item { Layout.fillWidth: true }

            RShape {
                Layout.preferredWidth: 800
                Layout.preferredHeight: 100
                Layout.alignment: Qt.AlignHCenter
                tlRadius: 10
                trRadius: 10
                brRadius: 10
                blRadius: 10
                color: Color.dark

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 5
                    spacing: 5
                    RowLayout{
                        StatusIndicator {
                            id: siUI
                            Layout.preferredWidth: 20
                            Layout.preferredHeight: 20
                            isOnline: serviceData["BEDAB"] !== undefined
                        }

                        QText {
                            Layout.fillWidth: true
                            color: Color.warning
                            font.pixelSize: 28
                            text: qsTr("Analog Boards")+ mytrans.emptyString
                        }
                    }
                    RowLayout{
                        width: parent.width
                        spacing: 10
                        QText {
                            id: uptimeTextBedAB
                            Layout.alignment: Qt.AlignLeft
                            color: Color.white
                            font.pixelSize: 18
                            text: qsTr("UpTime")+ mytrans.emptyString + ":--"
                        }
                        Item { Layout.fillWidth: true }
                        QText {
                            id: versionTextBedAB
                            Layout.alignment: Qt.AlignRight
                            Layout.rightMargin:  250
                            color: Color.white
                            font.pixelSize: 24
                            text: qsTr("Version")+ mytrans.emptyString
                        }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        RowLayout {
            //  id: gridView
            width: parent.width - 30
            height: 100
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item { Layout.fillWidth: true }

            RShape {
                Layout.preferredWidth: 800
                Layout.preferredHeight: 100
                Layout.alignment: Qt.AlignHCenter
                tlRadius: 10
                trRadius: 10
                brRadius: 10
                blRadius: 10
                color: Color.dark

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 5
                    spacing: 5
                    RowLayout{
                        StatusIndicator {
                            //  id: siUI
                            Layout.preferredWidth: 20
                            Layout.preferredHeight: 20
                            isOnline: serviceData["BEDSP"] !== undefined
                        }

                        QText {
                            Layout.fillWidth: true
                            color: Color.warning
                            font.pixelSize: 28
                            text: qsTr("Signal Processing")+ mytrans.emptyString
                        }
                    }
                    RowLayout{
                        width: parent.width
                        spacing: 10
                        QText {
                            id: uptimeTextBedSP
                            Layout.alignment: Qt.AlignLeft
                            color: Color.white
                            font.pixelSize: 18
                            text: qsTr("UpTime")+ mytrans.emptyString + ":--"
                        }
                        Item { Layout.fillWidth: true }
                        QText {
                            id: versionTextBedSP
                            Layout.alignment: Qt.AlignRight
                            Layout.rightMargin:  250
                            color: Color.white
                            font.pixelSize: 24
                            text: qsTr("Version")+ mytrans.emptyString + ":--"
                        }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        RowLayout {
            //  id: gridView
            width: parent.width - 30
            height: 100
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item { Layout.fillWidth: true }

            RShape {
                Layout.preferredWidth: 800
                Layout.preferredHeight: 100
                Layout.alignment: Qt.AlignHCenter
                tlRadius: 10
                trRadius: 10
                brRadius: 10
                blRadius: 10
                color: Color.dark

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 5
                    spacing: 5
                    RowLayout{
                        StatusIndicator {
                            //  id: siUI
                            Layout.preferredWidth: 20
                            Layout.preferredHeight: 20
                            isOnline: serviceData["BEDALM"] !== undefined
                        }

                        QText {
                            Layout.fillWidth: true
                            color: Color.warning
                            font.pixelSize: 28
                            text: qsTr("Alarm")+ mytrans.emptyString + " "
                        }
                    }
                    RowLayout{
                        width: parent.width
                        spacing: 10
                        QText {
                            id: uptimeTextBedALM
                            Layout.alignment: Qt.AlignLeft
                            color: Color.white
                            font.pixelSize: 18
                            text: qsTr("UpTime")+ mytrans.emptyString
                        }
                        Item { Layout.fillWidth: true }
                        QText {
                            id: versionTextBedALM
                            Layout.alignment: Qt.AlignRight
                            Layout.rightMargin:  250
                            color: Color.white
                            font.pixelSize: 24
                            text: qsTr("Version")+ mytrans.emptyString
                        }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        RowLayout {
            //  id: gridView
            width: parent?parent.width - 30:0
            height: 100
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item { Layout.fillWidth: true }

            RShape {
                Layout.preferredWidth: 800
                Layout.preferredHeight: 100
                Layout.alignment: Qt.AlignHCenter
                tlRadius: 10
                trRadius: 10
                brRadius: 10
                blRadius: 10
                color: Color.dark

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 5
                    spacing: 5
                    RowLayout{
                        StatusIndicator {
                            //  id: siUI
                            Layout.preferredWidth: 20
                            Layout.preferredHeight: 20
                            isOnline: serviceData["BEDREC"] !== undefined
                        }

                        QText {
                            Layout.fillWidth: true
                            color: Color.warning
                            font.pixelSize: 28
                            text: qsTr("Recorder")+ mytrans.emptyString + " "
                        }
                    }
                    RowLayout{
                        width: parent.width
                        spacing: 10
                        QText {
                            id: uptimeTextBedREC
                            Layout.alignment: Qt.AlignLeft
                            color: Color.white
                            font.pixelSize: 18
                            text: qsTr("UpTime")+ mytrans.emptyString
                        }
                        Item { Layout.fillWidth: true }
                        QText {
                            id: versionTextBedREC
                            Layout.alignment: Qt.AlignRight
                            Layout.rightMargin:  250
                            color: Color.white
                            font.pixelSize: 24
                            text: qsTr("Version")+ mytrans.emptyString
                        }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        RowLayout {
            //  id: gridView
            width: parent?parent.width - 30:0
            height: 100
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item { Layout.fillWidth: true }

            RShape {
                Layout.preferredWidth: 800
                Layout.preferredHeight: 100
                Layout.alignment: Qt.AlignHCenter
                tlRadius: 10
                trRadius: 10
                brRadius: 10
                blRadius: 10
                color: Color.dark

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 5
                    spacing: 5
                    RowLayout{
                        StatusIndicator {
                            //  id: siUI
                            Layout.preferredWidth: 20
                            Layout.preferredHeight: 20
                            isOnline: serviceData["OS"] !== undefined
                        }

                        QText {
                            Layout.fillWidth: true
                            color: Color.warning
                            font.pixelSize: 28
                            text: qsTr("OS")+ mytrans.emptyString + " "
                        }
                    }
                    RowLayout{
                        width: parent.width
                        spacing: 10
                        QText {
                            id: uptimeTextOS
                            Layout.alignment: Qt.AlignLeft
                            color: Color.white
                            font.pixelSize: 18
                            text: qsTr("UpTime")+ mytrans.emptyString
                        }
                        Item { Layout.fillWidth: true }
                        QText {
                            id: versionTextBedOS
                            Layout.alignment: Qt.AlignRight
                            Layout.rightMargin:  250
                            color: Color.white
                            font.pixelSize: 24
                            text: qsTr("Version")+ mytrans.emptyString
                        }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        RowLayout {
            //  id: gridView
            width: parent?parent.width - 30:0
            height: 100
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item { Layout.fillWidth: true }

            RShape {
                Layout.preferredWidth: 800
                Layout.preferredHeight: 100
                Layout.alignment: Qt.AlignHCenter
                tlRadius: 10
                trRadius: 10
                brRadius: 10
                blRadius: 10
                color: Color.dark

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 5
                    spacing: 5
                    RowLayout{
                        StatusIndicator {
                            //  id: siUI
                            Layout.preferredWidth: 20
                            Layout.preferredHeight: 20
                            isOnline: serviceData["BEDNET"] !== undefined
                        }

                        QText {
                            Layout.fillWidth: true
                            color: Color.warning
                            font.pixelSize: 28
                            text: qsTr("Network")+ mytrans.emptyString + " "
                        }
                    }
                    RowLayout{
                        width: parent.width
                        spacing: 10
                        QText {
                            id: uptimeTextBedNET
                            Layout.alignment: Qt.AlignLeft
                            color: Color.white
                            font.pixelSize: 18
                            text: qsTr("UpTime")+ mytrans.emptyString
                        }
                        Item { Layout.fillWidth: true }
                        QText {
                            id: versionTextBedNET
                            Layout.alignment: Qt.AlignRight
                            Layout.rightMargin:  250
                            color: Color.white
                            font.pixelSize: 24
                            text: qsTr("Version")+ mytrans.emptyString
                        }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        RowLayout {
            //  id: gridView
            width: parent?parent.width - 30:0
            height: 100
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item { Layout.fillWidth: true }

            RShape {
                Layout.preferredWidth: 800
                Layout.preferredHeight: 100
                Layout.alignment: Qt.AlignHCenter
                tlRadius: 10
                trRadius: 10
                brRadius: 10
                blRadius: 10
                color: Color.dark

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 5
                    spacing: 5
                    RowLayout{
                        StatusIndicator {
                            //  id: siUI
                            Layout.preferredWidth: 20
                            Layout.preferredHeight: 20
                            isOnline: serviceData["BEDUI"] !== undefined
                        }

                        QText {
                            Layout.fillWidth: true
                            color: Color.warning
                            font.pixelSize: 28
                            text: qsTr("UI")+ mytrans.emptyString
                        }
                    }
                    RowLayout{
                        width: parent.width
                        spacing: 10
                        QText {
                            id: uptimeTextBedUI
                            Layout.alignment: Qt.AlignLeft
                            color: Color.white
                            font.pixelSize: 18
                            text: qsTr("UpTime")+ mytrans.emptyString
                        }
                        Item { Layout.fillWidth: true }
                        QText {
                            id: versionTextBedUI
                            Layout.alignment: Qt.AlignRight
                            Layout.rightMargin: 250
                            color: Color.white
                            font.pixelSize: 24
                            text: qsTr("Version")+ mytrans.emptyString
                        }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        //  }

    }

    contactus: ObjectModel {
        RShape{
            width: parent.width/2 + 20
            height: 450
            anchors.top: parent.top
            anchors.left: parent.left

            tlRadius: 10
            trRadius: 0
            brRadius: 0
            blRadius: 10

            color: "#c2e2ef"
            Image {
                cache: true
                width: 256
                height: 256
                //antialiasing: true
                anchors.verticalCenter: parent.verticalCenter
                anchors.horizontalCenter: parent.horizontalCenter
                source: "qrc:/icons/iconpack/about/about.jpg"

            }


        }
        RShape{
            width: parent?parent.width/2 + 20:0
            height: 450
            anchors.top: parent ? parent.top : undefined
            anchors.right: parent ? parent.right : undefined

            tlRadius: 0
            trRadius: 10
            brRadius: 10
            blRadius: 0

            color: "#ffffff"
            ColumnLayout {
                anchors.fill: parent
                spacing: 5
                RowLayout {
                    // ROW 1
                    width: parent.width
                    z: 0
                    Layout.alignment: Qt.AlignHCenter

                    Item {
                        width: 210
                        height: parent.height

                        QText {
                            Image {
                                asynchronous: false
                                cache: true
                                width: 32
                                height: 32
                                anchors {
                                    right: parent.left
                                    rightMargin: 10
                                }
                                source: "qrc:/icons/iconpack/about/telephone (1).png"
                            }
                            anchors.verticalCenter: parent.verticalCenter
                            text: "+98 21 7309 8000"
                            color: Color.dark
                        }
                    }
                }
                RowLayout {
                    // ROW 1
                    width: parent.width
                    z: 0
                    Layout.alignment: Qt.AlignHCenter

                    Item {
                        width: 210
                        height: parent.height
                        QText {
                            Image {
                                asynchronous: false
                                cache: true
                                width: 32
                                height: 32
                                anchors {
                                    right: parent.left
                                    rightMargin: 10
                                }
                                source: "qrc:/icons/iconpack/about/fax.png"
                            }
                            anchors.verticalCenter: parent.verticalCenter
                            color: Color.dark
                            text: "+98 21 7796 0761"
                        }
                    }
                }
                RowLayout {
                    // ROW 1
                    width: parent.width
                    z: 0
                    Layout.alignment: Qt.AlignHCenter

                    Item {
                        width: 210
                        height: parent.height
                        QText {
                            Image {
                                asynchronous: false
                                cache: true
                                width: 32
                                height: 32
                                anchors {
                                    right: parent.left
                                    rightMargin: 10
                                }
                                source: "qrc:/icons/iconpack/about/mail.png"
                            }
                            anchors.verticalCenter: parent.verticalCenter
                            color: Color.dark
                            text: "info@saadatco.com"
                        }
                    }
                }
                RowLayout {
                    // ROW 1
                    width: parent.width
                    z: 0
                    Layout.alignment: Qt.AlignHCenter

                    Item {
                        width: 210
                        height: parent.height
                        QText {
                            Image {
                                asynchronous: false
                                cache: true
                                width: 32
                                height: 32
                                anchors {
                                    right: parent.left
                                    rightMargin: 10
                                }
                                source: "qrc:/icons/iconpack/about/internet.png"
                            }
                            anchors.verticalCenter: parent.verticalCenter
                            color: Color.dark
                            text: "saadatco.com"
                        }
                    }
                }

            }
        }
    }

    model: VisualItemModel {
        TableModel {
            model: softwareinfo
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 10
        }
        TableModel {
            model: contactus
            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }

    }

}
