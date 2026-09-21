import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"

ObjectModel {
    id: parent
    //    property string name: "Network"
    //    property string icon: "devices"
    //    property var tabs: ["Central", "Setup", "More"]
    //    property int count: tabs.length
    //    property var buttons
    //    property var model


    function portCallback(portocol) {
        if (portocolID.currentIndex === 0) {
            var bedNum = dsPatient.patientSetting.bedNo
            if (bedNum > 0)
                tcpID.text = parseInt(bedNum) + parseInt("50")
            else
                tcpID.text = 1 + parseInt("50")
        }
    }

    function ipCallback(portocol) {
        if (portocolID.currentIndex === 0) {
            var bedNum = dsPatient.patientSetting.bedNo
            let ip = ipCentralID.text.split(".")
            if (bedNum > 0) {
                ip[3] = parseInt(ip[3]) + "101"
                let new_ip = ip.join(".")
                ipV4ID.text = new_ip
            } else {
                ip[3] = "102"
                let new_ip = ip.join(".")
                ipV4ID.text = new_ip
            }
        }
    }

    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Portocol")
            }
        }
        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: portocolID

                model: ["SMN", "H22"]
                width: 120
                onCurrentValueChanged: {
                    dsNetwork.networkSetting.portocol = currentIndex
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("type")
            }
        }
        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: typeID

                model: dsNetwork.isWifi ? ["WIRE", "WIFI"] : ["WIRE"]
                width: 120
                onCurrentValueChanged: {
                    dsNetwork.networkSetting.type = currentIndex
                }
            }
        }
    }
    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Interface")
            }
        }
        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: interfaceID
                model: typeID.currentText == "WIFI" ? dsNetwork.wlans : dsNetwork.eths
                width: 120
                onCurrentTextChanged: {
                    var info = dsNetwork.getInterface(currentText)

                    if (currentText) {
                        subnetMaskID.text = info["netmask"]
                        macID.text = info["MAC"]
                        ipV4ID.text = info["IpV4"]
                    } else {
                        subnetMaskID.text = ""
                        macID.text = ""
                        ipV4ID.text = ""
                    }
                }
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("udp port")
            }
        }
        Item {
            width: 210
            height: parent.height
            TextField {
                id: udpID
                validator: RegExpValidator {
                    regExp: /^[1-9][0-9]*$/
                }
                font.family: "Ubuntu Condensed"
                font.pixelSize: 25
                width: 120
                text: "40"
                activeFocusOnTab: true
                placeholderText: ""
                inputMethodHints: Qt.ImhDigitsOnly
                verticalAlignment: Qt.AlignVCenter
                onTextChanged: {
                    dsNetwork.networkSetting.portUDP = parseInt(text)
                }
                ToolTip {
                    text: qsTr("Valid Range") + ": 1024-65535"
                    visible: !tcpID.acceptableInput
                    font.pixelSize: 15
                    color: Qt.darker("#DC3545", 1.2)
                    textColor: Colors.dark
                }
                QUndoButton {
                    id: undoUdpID
                }
                Component.onCompleted: dsNetwork.networkSetting.portUDP = parseInt(
                                           text)
            }
        }

    }
    RowLayout {
        // ROW 3
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        spacing: (parent.width / 4) * 0.1

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "tcp port"
            }
        }
        Item {
            width: 210
            height: parent.height
            TextField {
                id: tcpID
                validator: RegExpValidator {
                    regExp: /^[1-9][0-9]*$/
                }
                font.family: "Ubuntu Condensed"
                font.pixelSize: 25
                width: 150
                text: "51"
                activeFocusOnTab: true
                placeholderText: ""
                inputMethodHints: Qt.ImhDigitsOnly
                verticalAlignment: Qt.AlignVCenter
                enabled: portocolID.currentIndex === 1 ? true : false
                opacity: enabled ? 1 : 0.5
                onTextChanged: {

                    dsNetwork.networkSetting.portTCP = parseInt(text)
                }

                QUndoButton {
                    id: undoTcpID
                }

                ToolTip {
                    text: qsTr("Valid Range") + ": 1024-65535"
                    visible: !tcpID.acceptableInput
                    font.pixelSize: 15
                    color: Qt.darker("#DC3545", 1.2)
                    textColor: Colors.dark
                }
                Component.onCompleted: dsNetwork.networkSetting.portTCP = parseInt(
                                           text)
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: "subnet mask"
            }
        }
        Item {
            width: 210
            height: parent.height
            TextField {
                id: subnetMaskID

                font.family: "Ubuntu Condensed"
                font.pixelSize: 25
                width: 160
                activeFocusOnTab: true
                placeholderText: ""
                verticalAlignment: Qt.AlignVCenter
                inputMethodHints: Qt.ImhDigitsOnly
                onTextChanged: {

                    dsNetwork.networkSetting.subnetMask = text
                }
                validator: RegExpValidator {
                    regExp: /^(([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))\.){3}([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))$/
                }
                QUndoButton {
                    id: undoSubnetID
                }
                //                        ToolTip {
                //                            text: "format is not valid"
                //                            visible: !subnetMaskID.acceptableInput
                //                            font.pixelSize: 15
                //                            color: Qt.darker("#DC3545", 1.2)
                //                            textColor: Colors.dark
                //                        }
            }
        }
    }
    RowLayout {
        // ROW 4
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        spacing: (parent.width / 4) * 0.1
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("mac address")
            }
        }
        Item {
            width: 210
            height: parent.height
            TextField {
                id: macID

                font.family: "Ubuntu Condensed"
                font.pixelSize: 25
                width: 200
                activeFocusOnTab: true
                placeholderText: ""
                onTextChanged: {
                    dsNetwork.networkSetting.mac = text
                }
                validator: RegExpValidator {
                    regExp: /^([0-9A-Fa-f]{2}[:-]){5}([0-9A-Fa-f]{2})$/
                }

                QUndoButton {
                    id: undomacID
                    visible: true
                }

                //                        ToolTip {
                //                            text: "format is not valid"
                //                            visible: !macID.acceptableInput
                //                            font.pixelSize: 15
                //                            color: Colors.theme.foreground
                //                            textColor: Colors.dark
                //                        }
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("bed ipV4")
            }
        }
        Item {
            width: 210
            height: parent.height
            TextField {
                id: ipV4ID

                font.family: "Ubuntu Condensed"
                font.pixelSize: 25
                width: 200
                text: ""
                activeFocusOnTab: true
                placeholderText: ""
                verticalAlignment: Qt.AlignVCenter
                enabled: portocolID.currentIndex === 1 ? true : false
                opacity: enabled ? 1 : 0.5
                inputMethodHints: Qt.ImhDigitsOnly
                onTextChanged: {
                    dsNetwork.networkSetting.ip = text
                }
                validator: RegExpValidator {
                    regExp: /^(([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))\.){3}([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))$/
                }
                QUndoButton {
                    id: ipV4UndoID
                }
//                ToolTip {
//                    text: qsTr("Ip is not valid")
//                    visible: !ipV4ID.acceptableInput
//                    font.pixelSize: 15
//                    color: Qt.darker("#DC3545", 1.2)
//                    textColor: Colors.dark
//                }
                Component.onCompleted: dsNetwork.networkSetting.ip = text
            }
        }
    }
    RowLayout {
        // ROW 5
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        spacing: (parent.width / 4) * 0.1
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("central ip")
            }
        }
        Item {
            width: 210
            height: parent.height
            TextField {
                id: ipCentralID

                font.family: "Ubuntu Condensed"
                font.pixelSize: 25
                width: 200
                text: "192.168.4.200"
                activeFocusOnTab: true
                placeholderText: ""
                verticalAlignment: Qt.AlignVCenter
                inputMethodHints: Qt.ImhDigitsOnly
                onTextChanged: {
                    portCallback()
                    ipCallback()
                    dsNetwork.networkSetting.ipCentral = text
                }
                onTextEdited: {
                    portCallback()
                    ipCallback()
                }
                validator: RegExpValidator {
                    regExp: /^(([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))\.){3}([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))$/
                }
                QUndoButton {
                    id: centralUndoID
                }
                ToolTip {
                    text: qsTr("Ip is not valid")
                    visible: !ipCentralID.acceptableInput
                    font.pixelSize: 15
                    color: Qt.darker("#DC3545", 1.2)
                    textColor: Colors.dark
                }
                Component.onCompleted: dsNetwork.networkSetting.ipCentral = text
            }
        }

    }





    //    buttons: VisualItemModel {
    //        QWaitButton {
    //            id: testID
    //            width: BaseSize.menu.footer.buttonWidth
    //            height: BaseSize.menu.footer.buttonHeight
    //            font.pixelSize: 20
    //            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
    //            opacity: enabled ? 1 : 0.5
    //            text: checked ? "Testing" : "Test"
    //            visible: false //!GeneralSetting.menu.isMainMenu

    //            ToolTip {
    //                id: zeroTipID
    //                visible: text !== "" ? true : false
    //                timeout: 2000
    //                font.pixelSize: 15
    //                textColor: Colors.dark
    //                color: Qt.darker("#DC3545", 1.2)
    //            }
    //        }

    //        QWaitButton {
    //            id: saveID

    //            width: BaseSize.menu.footer.buttonWidth
    //            height: BaseSize.menu.footer.buttonHeight
    //            font.pixelSize: 20
    //            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
    //            opacity: enabled ? 1 : 0.5
    //            text: "Save"
    //            visible: !GeneralSetting.menu.isMainMenu

    //            onClicked: {
    //                enabled = false
    //                dsNetwork.networkSetting.portocol = portocolID.currentIndex
    //                dsNetwork.networkSetting.type = typeID.currentIndex
    //                dsNetwork.networkSetting.portUDP = parseInt(udpID.text)
    //                dsNetwork.networkSetting.portTCP = parseInt(tcpID.text)
    //                dsNetwork.networkSetting.ip = ipV4ID.text
    //                dsNetwork.networkSetting.mac = macID.text
    //                dsNetwork.networkSetting.subnetMask = subnetMaskID.text
    //                dsNetwork.networkSetting.ipCentral = ipCentralID.text
    //                portCallback()
    //                ipCallback()
    //                dsNetwork.emit_networkSetting()
    //            }

    //            Connections {
    //                function onNetworkResultChanged() {
    //                    saveID.enabled = true
    //                    saveID.checked = false
    //                }
    //                target: dsNetwork
    //            }
    //        }

    //        QDRButton {
    //            id: refreshID
    //            objectName: "refreshID"
    //            defaultColor: Colors.theme.secondary
    //            width: BaseSize.menu.footer.buttonWidth
    //            height: BaseSize.menu.footer.buttonHeight
    //            text: enabled ? "refresh" : "waiting"
    //            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
    //            visible: !GeneralSetting.menu.isMainMenu
    //            duration: 1000
    //            onClicked: {
    //                refreshID.start()
    //                dsNetwork.sendNetworkRequest()
    //            }
    //            onFinished: {

    //            }
    //        }
    //    }


}
