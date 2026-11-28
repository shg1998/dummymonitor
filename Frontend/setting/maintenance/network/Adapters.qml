import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/qml/style/template" as Template

Item {
    id: parentModel
    anchors.fill: parent
    width: 800
    height: 450
    property bool isFetchingInterfaces: false
    property bool showLoading: isFetchingInterfaces
    property bool fetchTimedOut: false
    property var interfaces: []
    property var expandedCard: null
    property bool isCardExpanded: false

    Connections{
        target: dsPatient
        function onGetPatientSettingChanged(value){

            if(bedNo !== value.bedNo){
                bedNo = value.bedNo
                var bedNum = value.bedNo

                if (bedNum > 0)
                    portTCP = parseInt(bedNum) + 51
                else
                    portTCP = 51

                if(ip.trim() === ""){
                    ip = "192.168.1.102";
                    ipCentral = "192.168.1.200";
                }

                let ipParts = ip.split(".")

                if (bedNum > 0)
                    ipParts[3] = 101 + parseInt(bedNum) + 1
                else
                    ipParts[3] = 102
                ip = ipParts.join(".")



                dsNetwork.networkSetting.timestamp = new Date().getTime()
                dsNetwork.networkSetting.ipMethod = 0
                dsNetwork.networkSetting.portUDP = portUDP
                dsNetwork.networkSetting.portTCP = portTCP
                dsNetwork.networkSetting.ip = ip
                dsNetwork.networkSetting.subnetMask = ""
                dsNetwork.networkSetting.gateway = ""
                dsNetwork.networkSetting.ipCentral = ipCentral
                dsNetwork.networkSetting.isCentral = false
                dsNetwork.emit_networkSetting()

                Qt.callLater(save);
            }


        }
    }

    Connections {
        target: dsNetwork

        function onNetworkResultChanged(value) {
            fetchTimeout.stop()
            hideErrorTimer.stop()
            parentModel.isFetchingInterfaces = false
            parentModel.fetchTimedOut = false
            if (!value || !value.interface) {
                console.warn("⚠️ No interface data found!")
                return
            }

            var ipv4Interfaces = []

            for (var i = 0; i < value.interface.length; i++) {
                var iface = value.interface[i]

                if (iface.IpV4 && iface.IpV4 !== "") {
                    ipv4Interfaces.push({
                                            name: iface.Name,
                                            type: iface.type === "WIFI" ? "WIFI" : "WIRE",
                                            ip: iface.IpV4,
                                            status: "up",
                                            connected: true,
                                            ipMethod: "static",
                                            gateway: iface.gateway || "",
                                            broadcast: iface.broadcast || "",
                                            onLink: true,
                                            mac: iface.MAC,
                                            vendor: "Select Vendor"
                                        })
                }
            }

            parentModel.interfaces = ipv4Interfaces
        }
    }

    onVisibleChanged: {
        if(visible){
            parentModel.fetchTimedOut = false
            dsNetwork.networkSetting.timestamp = new Date().getTime()
            dsNetwork.networkSetting.name = ""
            dsNetwork.networkSetting.ipMethod = ""
            dsNetwork.networkSetting.portocol = 0
            dsNetwork.networkSetting.type = 0
            dsNetwork.networkSetting.portUDP = ""
            dsNetwork.networkSetting.portTCP = ""
            dsNetwork.networkSetting.ip = ""
            dsNetwork.networkSetting.gateway = ""
            dsNetwork.networkSetting.mac = ""
            dsNetwork.networkSetting.subnetMask = ""
            dsNetwork.networkSetting.onLink = false
            dsNetwork.networkSetting.ipCentral = "1"
            dsNetwork.networkSetting.isCentral = false
            dsNetwork.emit_networkSetting()

            fetchTimeout.start()
        }else {
            isFetchingInterfaces = true
            fetchTimeout.stop()
            hideErrorTimer.stop()
        }
    }

    function save(){
        if(vendor === "Central"){
            SettingsManager.setValue("Network/portUDP", parseInt(portUDP), "NETWORK")
            SettingsManager.setValue("Network/portTCP", parseInt(portTCP), "NETWORK")
            SettingsManager.setValue("Network/ip",ip,"NETWORK")
            SettingsManager.setValue("Network/ipCentral",ipCentral,"NETWORK")
            SettingsManager.setValue("Network/vendor",vendor,"NETWORK")
        }
    }

    function expandCard(card, modelData) {
        if (isCardExpanded) return;

        if (!modelData) {
            console.error("❌ No model data available!");
            return;
        }

        isCardExpanded = true;
        expandedCard = card;
        cardEditor.showEditor(card, modelData);
    }

    Timer {
        id: fetchTimeout
        interval: 15000
        repeat: false
        onTriggered: {
            console.warn("⏰ Fetch timeout reached!")
            parentModel.isFetchingInterfaces = false
            parentModel.fetchTimedOut = true
            hideErrorTimer.start()
        }
    }

    Timer {
        id: hideErrorTimer
        interval: 5000
        repeat: false
        onTriggered: {
            parentModel.fetchTimedOut = false
        }
    }

    Rectangle {
        id: rootRect
        width: parent.width
        height: Math.max(parent.height, Math.ceil(parentModel.interfaces.length / 2) * 180 + 60)
        color: "transparent"

        Component.onDestruction: {
            confirmDeletePopup.visible = false
            cardEditor.visible = false
        }

        Item {
            id: loadingContainer
            anchors.fill: parent
            visible: parentModel.showLoading
            z: 9999

            Rectangle {
                anchors.fill: parent
                color: "#80000000"
                MouseArea { anchors.fill: parent; onClicked: {} }
            }

            Column {
                anchors.centerIn: parent; spacing: 20
                Rectangle {
                    width: 50; height: 50; radius: 25
                    color: "transparent"; border.width: 3; border.color: Colors.theme.primary
                    anchors.horizontalCenter: parent.horizontalCenter

                    Rectangle {
                        width: 3; height: 15; color: Colors.theme.primary;
                        anchors.top: parent.top; anchors.topMargin: 3; anchors.horizontalCenter: parent.horizontalCenter
                    }

                    RotationAnimation on rotation {
                        from: 0; to: 360; duration: 1000;
                        loops: Animation.Infinite; running: parentModel.showLoading
                    }
                }
                QText {
                    text: qsTr("Fetching Interfaces") + mytrans.emptyString + " ... ";
                    font.pixelSize: 14;
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }

        Item {
            id: errorPopup
            anchors.fill: parent
            visible: parentModel.fetchTimedOut
            z: 10000

            Rectangle {
                anchors.fill: parent
                color: "#90000000"

                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        parentModel.fetchTimedOut = false
                    }
                }
            }

            Rectangle {
                id: errorCard
                width: 400
                height: 250
                anchors.centerIn: parent
                radius: 15
                color: Colors.theme.foreground
                border.color: Colors.danger
                border.width: 3

                layer.enabled: true

                Column {
                    anchors.fill: parent
                    anchors.margins: 25
                    spacing: 20

                    Rectangle {
                        width: 70
                        height: 70
                        radius: 35
                        color: Colors.danger
                        anchors.horizontalCenter: parent.horizontalCenter

                        QText {
                            text: "⚠"
                            font.pixelSize: 40
                            anchors.centerIn: parent
                        }
                    }

                    QText {
                        text: qsTr("Connection Timeout") + mytrans.emptyString
                        font.pixelSize: 20
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    QText {
                        text: qsTr("Failed to retrieve network interfaces.")+ mytrans.emptyString +"\n" +
                              qsTr("Please check your connection and try again.")+ mytrans.emptyString
                        font.pixelSize: 14
                        color: Colors.light
                        opacity: 0.7
                        horizontalAlignment: Text.AlignHCenter
                        anchors.horizontalCenter: parent.horizontalCenter
                        wrapMode: Text.WordWrap
                    }

                }
            }
        }

        GridLayout {
            id: cardGrid
            anchors.fill: parent
            anchors.topMargin: 10
            anchors.leftMargin: 10
            anchors.rightMargin: 10
            anchors.bottomMargin: 1
            columns: 2
            columnSpacing: 15
            rowSpacing: 15
            z: 1

            opacity: parentModel.showLoading ? 0.5 : 1.0
            Behavior on opacity { NumberAnimation { duration: 200 } }

            Repeater {
                model: parentModel.interfaces

                Rectangle {
                    id: networkCard
                    Layout.fillWidth: true
                    Layout.preferredHeight: 180
                    Layout.alignment: Qt.AlignTop
                    radius: 20
                    color: modelData.connected ?
                               (cardMouseArea.containsMouse ? Qt.lighter(Colors.theme.foreground, 1.2) : Colors.theme.foreground) :
                               (cardMouseArea.containsMouse ? Qt.lighter(Colors.theme.mute, 1.2) : Colors.theme.mute)
                    border.color: modelData.connected ?
                                      (cardMouseArea.containsMouse ? Colors.theme.primary : Colors.theme.primary) :
                                      (cardMouseArea.containsMouse ? Colors.danger : Colors.danger)
                    border.width: cardMouseArea.containsMouse ? 3 : 2

                    property string interfaceName: modelData.name

                    Rectangle {
                        anchors.fill: parent
                        radius: parent.radius
                        color: "transparent"
                        border.color: "#10000000"
                        border.width: cardMouseArea.containsMouse ? 8 : 4
                        z: -1
                    }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 15

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 15

                            Rectangle {
                                width: 50; height: 50; radius: 25
                                color: modelData.type === "WIFI" ? (modelData.connected ? Colors.danger : Colors.theme.mute) : (modelData.connected ? Colors.theme.primary : Colors.theme.mute)
                                Rectangle {
                                    anchors.fill: parent;
                                    radius: parent.radius;
                                    color: "#40000000";
                                    z: -1
                                }
                                QText {
                                    anchors.centerIn: parent;
                                    text: modelData.type === "WIFI" ? "W" : "E";
                                    font.pixelSize: 20
                                }
                            }

                            ColumnLayout {
                                spacing: 5;
                                Layout.fillWidth: true
                                QText {
                                    text: modelData.name;
                                    font.pixelSize: 20
                                }
                                QText {
                                    text: modelData.type === "WIFI" ? qsTr("Wireless Network")+ mytrans.emptyString : qsTr("Ethernet Cable")+ mytrans.emptyString;
                                    font.pixelSize: 12;
                                    color: Colors.light
                                    opacity: 0.7
                                }
                            }

                            Rectangle {
                                id: statusDot; width: 18; height: 18; radius: 9
                                color: modelData.connected ? Colors.success : Colors.danger
                                SequentialAnimation on opacity {
                                    running: statusDot.visible; loops: Animation.Infinite
                                    NumberAnimation {
                                        from: modelData.connected ? 0.7 : 0.5;
                                        to: 1.0;
                                        duration: modelData.connected ? 800 : 1200
                                    }
                                    NumberAnimation {
                                        from: 1.0;
                                        to: modelData.connected ? 0.7 : 0.5;
                                        duration: modelData.connected ? 800 : 1200
                                    }
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true;
                            Layout.preferredHeight: 45
                            radius: 10;
                            color: Colors.theme.action;
                            border.color: Colors.theme.mute;
                            border.width: 1
                            RowLayout {
                                anchors.fill: parent;
                                anchors.margins: 12;
                                spacing: 10
                                QText {
                                    text: qsTr("IP")+ mytrans.emptyString + ":";
                                    font.pixelSize: 14;
                                    color: Colors.theme.primary
                                }
                                QText {
                                    text: modelData.ip;
                                    font.pixelSize: 15;
                                    font.family: "Monospace"
                                    color: modelData.ip === "Not configured" ? Colors.danger : Colors.white
                                    Layout.fillWidth: true;
                                    elide: Text.ElideRight
                                }
                            }
                        }
                    }

                    // دکمه Edit که فقط با hover نمایش داده می‌شه
                    Rectangle {
                        id: editButton
                        width: 50
                        height: 50
                        radius: 25
                        anchors.top: parent.top
                        anchors.right: parent.right
                        anchors.topMargin: 10
                        anchors.rightMargin: 10
                        color: editButtonMouseArea.containsMouse ? Colors.theme.primary : Colors.theme.action
                        border.color: Colors.theme.primary
                        border.width: 2
                        opacity: 1                   // همیشه قابل مشاهده
                        visible: true                // همیشه نمایش داده شود
                        scale: 1                     // دیگر به هاور کارت وابسته نیست
                        z: 10

                        Behavior on opacity {
                            NumberAnimation { duration: 200; easing.type: Easing.OutCubic }
                        }
                        Behavior on scale {
                            NumberAnimation { duration: 200; easing.type: Easing.OutBack }
                        }
                        Behavior on color {
                            ColorAnimation { duration: 150 }
                        }

                        QText {
                            text: "✏️"
                            font.pixelSize: 22
                            anchors.centerIn: parent
                        }

                        MouseArea {
                            id: editButtonMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                var data = parentModel.interfaces[index];
                                parentModel.expandCard(networkCard, data);
                            }
                        }

                        // Shadow effect
                        Rectangle {
                            anchors.fill: parent
                            radius: parent.radius
                            color: "#40000000"
                            z: -1
                            anchors.margins: -3
                        }
                    }

                    MouseArea {
                        id: cardMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        onEntered: networkCard.scale = 1.02
                        onExited: networkCard.scale = 1.0
                        // حذف کردیم onPressed و onReleased را چون دیگر نیازی به long press نیست
                    }

                    Behavior on scale {
                        NumberAnimation { duration: 200; easing.type: Easing.OutCubic }
                    }
                    Behavior on color {
                        ColorAnimation { duration: 300 }
                    }
                    Behavior on border.color {
                        ColorAnimation { duration: 300 }
                    }
                }
            }
        }

        MouseArea {
            id: overlayMouseArea
            anchors.fill: parent
            z: 999
            visible: cardEditor.visible
            enabled: cardEditor.visible
            onClicked: {
                // فقط برای بستن editor
            }
        }
    }

    Item {
        id: cardEditor
        width: parent.width
        height: 420
        z: 1000
        visible: false
        opacity: 0
        property var currentModel: null
        // property string ipMethod: "static"
        property var sourceCard: null
        property rect sourceRect: Qt.rect(0, 0, 0, 0)

        function showEditor(card, modelData) {
            if (!modelData) {
                console.error("❌ showEditor: modelData is null!");
                return;
            }
            currentModel = interfaces.filter(s=>s.ip === modelData.ip)[0];

            sourceCard = card;

            ipMethod = currentModel.ipMethod
            interfaceNameField.text = currentModel.name || ""
            typeCombo.currentIndex = currentModel.type === "WIFI" ? 1 : 0
            ipMethodCombo.currentIndex = ipMethod === "static" ? 0 : 1
            ipAddressField.text = (currentModel.ip !== "Not configured" && currentModel.ip !== "DHCP") ? currentModel.ip : ""
            gatewayField.text = currentModel.gateway || ""
            broadcastField.text = currentModel.broadcast || ""
            onLinkCheckbox.checked = currentModel.onLink !== undefined ? currentModel.onLink : true

            vendorCombo.currentIndex = 0

            if (vendor === "Central" && ip === ipAddressField.text) {
                centralFields.visible = true
                tcpPortField.text = portTCP.toString()
                udpPortField.text = portUDP.toString()
                centralIpField.text = ipCentral
                vendorCombo.currentIndex = 1

                editorBackground.updateInterfaceIpFromCentral()
                editorBackground.updateTcpPortFromBed()
            } else {
                centralFields.visible = false
            }


            visible = true;
            fullScreenExpandAnimation.start();
            Qt.callLater(() => scrollContainer.contentY = 0)
        }

        function hideEditor() {
            fullScreenCollapseAnimation.start();
        }

        function completeHide() {
            visible = false;
            parentModel.isCardExpanded = false;
            parentModel.expandedCard = null;
        }

        Rectangle {
            id: overlayBackground
            anchors.fill: parent
            color: "transparent"
            opacity: cardEditor.opacity
            z: 1

            MouseArea {
                anchors.fill: parent
                onClicked: {}
            }
        }

        Rectangle {
            id: editorBackground
            width: parent.width
            height: parent.height
            anchors.centerIn: parent
            anchors.topMargin: -10
            anchors.bottomMargin: 100
            radius: 20
            color: Colors.theme.foreground
            border.color: Colors.theme.primary
            border.width: 1
            z: 2

            layer.enabled: true

            function updateTcpPortFromBed() {
                var bedNum = dsPatient.patientSetting.bedNo

                if (bedNum > 0)
                    portTCP = parseInt(bedNum) + 51
                else
                    portTCP = 51
            }

            function updateInterfaceIpFromCentral() {
                if (vendorCombo.currentText !== "Central")
                    return

                var bedNum = dsPatient.patientSetting.bedNo
                var ipParts = centralIpField.text.split(".")

                if (ipParts.length !== 4)
                    return

                if (bedNum > 0)
                    ipParts[3] = 101 + parseInt(bedNum) + 1
                else
                    ipParts[3] = 102

                ipAddressField.text = ipParts.join(".")
                if(vendorCombo.currentIndex === 1) // isCentral
                {
                    ip = ipAddressField.text
                }
            }

            RowLayout {
                id: headerLayout
                anchors.top: parent.top
                anchors.left: parent.left
                anchors.right: parent.right
                height: 50
                anchors.topMargin: 8
                anchors.leftMargin: 15
                anchors.rightMargin: 15
                spacing: 10

                QText {
                    text: (cardEditor.currentModel && cardEditor.currentModel.name)
                          ? (cardEditor.currentModel.name !== 'NEW_IF'
                             ? qsTr("Edit Interface") + mytrans.emptyString + " - " +
                               cardEditor.currentModel.name + "(" + cardEditor.currentModel.mac + ")"
                             : qsTr("Add New Interface") + mytrans.emptyString)
                          : qsTr("Loading Interface Info...")
                    font.pixelSize: 18
                    Layout.fillWidth: true
                }

                Rectangle {
                    width: 120; height: 40; radius: 10
                    color: editorSaveBtnMouseArea.containsMouse ? Qt.lighter(Colors.success, 1.2) : Colors.success
                    border.color: Colors.success; border.width: 2

                    QText {
                        text: "✓ " + qsTr("Save")+ mytrans.emptyString
                        font.pixelSize: 16
                        anchors.centerIn: parent
                    }

                    MouseArea {
                        id: editorSaveBtnMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            parentModel.isFetchingInterfaces = true
                            var interfaceIndex = -1
                            for (var i = 0; i < parentModel.interfaces.length; i++) {
                                if (parentModel.interfaces[i].name === cardEditor.currentModel.name) {
                                    interfaceIndex = i
                                    break
                                }
                            }
                            dsNetwork.networkSetting.timestamp = new Date().getTime()
                            dsNetwork.networkSetting.name = interfaceNameField.text
                            dsNetwork.networkSetting.ipMethod = ipMethodCombo.currentIndex
                            dsNetwork.networkSetting.portocol = 0
                            dsNetwork.networkSetting.type = 0
                            dsNetwork.networkSetting.portUDP = portUDP
                            dsNetwork.networkSetting.portTCP = tcpPortField.text
                            dsNetwork.networkSetting.ip = ipAddressField.text
                            dsNetwork.networkSetting.gateway = gatewayField.text
                            dsNetwork.networkSetting.mac = interfaces[interfaceIndex].mac
                            dsNetwork.networkSetting.subnetMask = ""
                            dsNetwork.networkSetting.onLink = onLinkCheckbox.checked
                            dsNetwork.networkSetting.ipCentral = centralIpField.text
                            dsNetwork.networkSetting.isCentral = false
                            dsNetwork.emit_networkSetting()
                            cardEditor.hideEditor()
                            fetchTimeout.start()

                            Qt.callLater(save);
                        }
                    }
                }

                Rectangle {
                    width: 45; height: 45; radius: 10
                    color: editorCloseBtnMouseArea.containsMouse ? Colors.danger : "transparent"
                    border.color: Colors.danger
                    border.width: 2

                    QText {
                        text: "✕"
                        font.pixelSize: 22
                        color: editorCloseBtnMouseArea.containsMouse ? Colors.white : Colors.danger
                        anchors.centerIn: parent
                    }

                    MouseArea {
                        id: editorCloseBtnMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: cardEditor.hideEditor()
                    }
                }
            }


            Rectangle {
                id: divider
                anchors.top: headerLayout.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: Colors.theme.mute
                anchors.topMargin: 10
                anchors.leftMargin: 30
                anchors.rightMargin: 30
            }


            Flickable {
                id: scrollContainer
                anchors.top: divider.bottom
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.topMargin: 10
                anchors.bottomMargin: 10
                anchors.leftMargin: 20
                anchors.rightMargin: 20
                clip: true

                contentWidth: width
                contentHeight: formLayout.implicitHeight

                flickableDirection: Flickable.VerticalFlick
                boundsBehavior: Flickable.StopAtBounds

                ScrollBar.vertical: ScrollBar {
                    id: scrollBar
                    policy: ScrollBar.AsNeeded
                    active: true
                    width: 12

                    contentItem: Rectangle {
                        implicitWidth: 8
                        radius: 4
                        color: scrollBar.pressed ? Colors.theme.primary : Colors.theme.secondary
                        opacity: scrollBar.pressed ? 1.0 : 0.8
                    }

                    background: Rectangle {
                        implicitWidth: 12
                        radius: 6
                        color: Colors.theme.action
                        opacity: 0.4
                    }
                }

                GridLayout {
                    id: formLayout
                    width: scrollContainer.width - 20
                    columns: 3
                    columnSpacing: 15
                    rowSpacing: 20

                    // Interface Name - Column 1
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        QText {
                            text: qsTr("Interface Name")+ mytrans.emptyString
                            font.pixelSize: 16
                            color: Colors.theme.primary
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 50
                            radius: 10
                            color: Colors.theme.action
                            border.color: interfaceNameField.focus ? Colors.theme.primary : Colors.theme.mute
                            border.width: 2

                            TextField {
                                id: interfaceNameField
                                anchors.fill: parent
                                anchors.margins: 12
                                text: ""
                                font.pixelSize: 16
                                color: Colors.white
                                verticalAlignment: TextInput.AlignVCenter
                                placeholderText: "Enter interface name..."
                                placeholderTextColor: Colors.light
                                background: Rectangle {
                                    radius: 8
                                    color: Colors.theme.action
                                    border.color: Colors.theme.mute
                                    border.width: 1
                                }
                                enabled: false
                            }
                        }
                    }

                    // Interface Type - Column 2
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        QText {
                            text: qsTr("Interface Type")+ mytrans.emptyString
                            font.pixelSize: 16
                            color: Colors.theme.primary
                        }

                        Template.ComboBox {
                            id: typeCombo
                            enabled: false
                            Layout.fillWidth: true
                            implicitHeight: 50
                            model: ["WIRE", "WIFI"]
                            currentIndex: 0
                            font.pixelSize: 16
                        }
                    }

                    // IP Configuration - Column 3
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        QText {
                            text: qsTr("IP Configuration")+ mytrans.emptyString
                            font.pixelSize: 16
                            color: Colors.theme.primary
                        }

                        Template.ComboBox {
                            id: ipMethodCombo
                            Layout.fillWidth: true
                            implicitHeight: 50
                            model: ["Static", "DHCP"]
                            currentIndex: ipMethod === "dhcp" ? 1 : 0
                            font.pixelSize: 16
                            onCurrentTextChanged: {

                                ipMethod = currentText.toLowerCase();
                                ipStaticFields.visible = (ipMethod === "static");

                                SettingsManager.setValue("Network/ipMethod",ipMethod,"NETWORK")
                            }
                        }
                    }

                    // Static IP Fields - spans all 3 columns when visible
                    ColumnLayout {
                        id: ipStaticFields
                        Layout.columnSpan: 3
                        Layout.fillWidth: true
                        visible: ipMethod === "static"
                        spacing: 12

                        GridLayout {
                            Layout.fillWidth: true
                            columns: 3
                            columnSpacing: 15
                            rowSpacing: 12

                            // IP Address - Column 1
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 6

                                QText {
                                    text: qsTr("IP Address")+ mytrans.emptyString
                                    font.pixelSize: 14
                                    color: Colors.theme.primary
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 45
                                    radius: 10
                                    color: Colors.theme.action
                                    border.color: ipAddressField.focus ? Colors.theme.primary : Colors.theme.mute
                                    border.width: 2

                                    TextField {
                                        id: ipAddressField
                                        anchors.fill: parent
                                        anchors.margins: 12
                                        text: ""
                                        font.pixelSize: 16
                                        color: Colors.white
                                        enabled: vendorCombo.currentText !== "Central"
                                        verticalAlignment: TextInput.AlignVCenter
                                        placeholderText: "192.168.1.100"
                                        placeholderTextColor: Colors.light
                                        inputMethodHints: Qt.ImhDigitsOnly
                                        validator: RegExpValidator {
                                            regExp: /^(([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))\.){3}([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))$/
                                        }
                                        background: Rectangle {
                                            radius: 10
                                            color: Colors.theme.action
                                            border.color: Colors.theme.mute
                                            border.width: 1
                                        }
                                    }
                                }
                            }

                            // Gateway - Column 2
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 6

                                QText {
                                    text: qsTr("Gateway")+ mytrans.emptyString
                                    font.pixelSize: 14
                                    color: Colors.theme.primary
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 45
                                    radius: 10
                                    color: Colors.theme.action
                                    border.color: gatewayField.focus ? Colors.theme.primary : Colors.theme.mute
                                    border.width: 2

                                    TextField {
                                        id: gatewayField
                                        anchors.fill: parent
                                        anchors.margins: 12
                                        text: ""
                                        font.pixelSize: 16
                                        color: Colors.white
                                        verticalAlignment: TextInput.AlignVCenter
                                        placeholderText: "192.168.1.1"
                                        placeholderTextColor: Colors.light
                                        inputMethodHints: Qt.ImhDigitsOnly
                                        validator: RegExpValidator {
                                            regExp: /^(([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))\.){3}([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))$/
                                        }
                                        background: Rectangle {
                                            radius: 10
                                            color: Colors.theme.action
                                            border.color: Colors.theme.mute
                                            border.width: 1
                                        }
                                    }
                                }
                            }

                            // Broadcast - Column 3
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 6

                                QText {
                                    text: qsTr("Broadcast")+ mytrans.emptyString
                                    font.pixelSize: 14
                                    color: Colors.theme.primary
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 45
                                    radius: 10
                                    color: Colors.theme.action
                                    border.color: broadcastField.focus ? Colors.theme.primary : Colors.theme.mute
                                    border.width: 2

                                    TextField {
                                        id: broadcastField
                                        anchors.fill: parent
                                        anchors.margins: 12
                                        text: ""
                                        font.pixelSize: 16
                                        color: Colors.white
                                        verticalAlignment: TextInput.AlignVCenter
                                        placeholderText: "192.168.1.255"
                                        placeholderTextColor: Colors.light
                                        inputMethodHints: Qt.ImhDigitsOnly
                                        validator: RegExpValidator {
                                            regExp: /^(([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))\.){3}([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))$/
                                        }
                                        background: Rectangle {
                                            radius: 10
                                            color: Colors.theme.action
                                            border.color: Colors.theme.mute
                                            border.width: 1
                                        }
                                    }
                                }
                            }
                        }
                    }

                    // Central Vendor Fields - spans all 3 columns when Central is selected
                    ColumnLayout {
                        id: centralFields
                        Layout.columnSpan: 3
                        Layout.fillWidth: true
                        visible: false
                        spacing: 12

                        GridLayout {
                            Layout.fillWidth: true
                            columns: 3
                            columnSpacing: 15
                            rowSpacing: 12

                            // TCP Port - Column 1
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 6

                                QText {
                                    text: qsTr("TCP Port")+ mytrans.emptyString
                                    font.pixelSize: 14
                                    color: Colors.theme.primary
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 45
                                    radius: 10
                                    color: Colors.theme.action
                                    border.color: tcpPortField.focus ? Colors.theme.primary : Colors.theme.mute
                                    border.width: 2

                                    TextField {
                                        id: tcpPortField
                                        anchors.fill: parent
                                        enabled: false
                                        anchors.margins: 12
                                        text: portTCP
                                        font.pixelSize: 16
                                        color: Colors.white
                                        verticalAlignment: TextInput.AlignVCenter
                                        placeholderText: "51"
                                        placeholderTextColor: Colors.light
                                        inputMethodHints: Qt.ImhDigitsOnly
                                        validator: RegExpValidator {
                                            regExp: /^[1-9][0-9]*$/
                                        }
                                        background: Rectangle {
                                            radius: 10
                                            color: Colors.theme.action
                                            border.color: Colors.theme.mute
                                            border.width: 1
                                        }

                                    }
                                }
                            }

                            // UDP Port - Column 2
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 6

                                QText {
                                    text: qsTr("UDP Port")+ mytrans.emptyString
                                    font.pixelSize: 14
                                    color: Colors.theme.primary
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 45
                                    radius: 10
                                    color: Colors.theme.action
                                    border.color: udpPortField.focus ? Colors.theme.primary : Colors.theme.mute
                                    border.width: 2

                                    TextField {
                                        id: udpPortField
                                        anchors.fill: parent
                                        anchors.margins: 12
                                        text: portUDP
                                        font.pixelSize: 16
                                        color: Colors.white
                                        verticalAlignment: TextInput.AlignVCenter
                                        placeholderText: "40"
                                        placeholderTextColor: Colors.light
                                        inputMethodHints: Qt.ImhDigitsOnly
                                        validator: RegExpValidator {
                                            regExp: /^[1-9][0-9]*$/
                                        }
                                        background: Rectangle {
                                            radius: 10
                                            color: Colors.theme.action
                                            border.color: Colors.theme.mute
                                            border.width: 1
                                        }
                                        onTextChanged: {
                                            portUDP = udpPortField.text
                                        }
                                    }
                                }
                            }

                            // Central IP - Column 3
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 6

                                QText {
                                    text: qsTr("Central IP")+ mytrans.emptyString
                                    font.pixelSize: 14
                                    color: Colors.theme.primary
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 45
                                    radius: 10
                                    color: Colors.theme.action
                                    border.color: centralIpField.focus ? Colors.theme.primary : Colors.theme.mute
                                    border.width: 2

                                    TextField {
                                        id: centralIpField
                                        anchors.fill: parent
                                        anchors.margins: 12
                                        text: "192.168.4.200"
                                        font.pixelSize: 16
                                        color: Colors.white
                                        verticalAlignment: TextInput.AlignVCenter
                                        placeholderText: "192.168.4.200"
                                        placeholderTextColor: Colors.light
                                        inputMethodHints: Qt.ImhDigitsOnly
                                        validator: RegExpValidator {
                                            regExp: /^(([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))\.){3}([01]?[0-9]?[0-9]|2([0-4][0-9]|5[0-5]))$/
                                        }
                                        onTextChanged: {
                                            ipCentral = centralIpField.text
                                            editorBackground.updateInterfaceIpFromCentral()
                                        }
                                        background: Rectangle {
                                            radius: 10
                                            color: Colors.theme.action
                                            border.color: Colors.theme.mute
                                            border.width: 1
                                        }
                                    }
                                }
                            }
                        }
                    }


                    // Vendor - spans 2 columns
                    ColumnLayout {
                        Layout.columnSpan: 2
                        Layout.fillWidth: true
                        spacing: 10

                        QText {
                            text: qsTr("Vendor")+ mytrans.emptyString
                            font.pixelSize: 16
                            color: Colors.theme.primary
                        }

                        Template.ComboBox {
                            id: vendorCombo
                            Layout.fillWidth: true
                            implicitHeight: 55
                            model: [qsTr("Select Vendor")+ mytrans.emptyString, "Central", "PACS"]
                            currentIndex: 0
                            font.pixelSize: 18

                            onCurrentTextChanged: {
                                centralFields.visible = (currentText === "Central")


                                if (currentText === "Central") {
                                    vendor = currentText
                                    editorBackground.updateTcpPortFromBed()
                                    editorBackground.updateInterfaceIpFromCentral()
                                }
                            }
                        }

                    }

                    // On-Link Checkbox - Column 3
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 10

                        QText {
                            text: qsTr("Options")+ mytrans.emptyString
                            font.pixelSize: 16
                            color: Colors.theme.primary
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 15

                            Template.CheckBox {
                                id: onLinkCheckbox
                                checked: false
                                Layout.alignment: Qt.AlignLeft
                                text: qsTr("On-Link")+ mytrans.emptyString
                            }
                        }
                    }


                    // Spacer at bottom
                    Item {
                        Layout.columnSpan: 3
                        Layout.fillHeight: true
                        Layout.minimumHeight: 20
                    }
                }
            }

        }

        ParallelAnimation {
            id: fullScreenExpandAnimation
            PropertyAnimation {
                target: cardEditor
                property: "opacity"
                from: 0
                to: 1
                duration: 400
            }
            PropertyAnimation {
                target: editorBackground
                property: "scale"
                from: 0.8
                to: 1.0
                duration: 500
                easing.type: Easing.OutBack
            }
            PropertyAnimation {
                target: editorBackground
                property: "opacity"
                from: 0
                to: 1
                duration: 400
            }
        }

        ParallelAnimation {
            id: fullScreenCollapseAnimation
            PropertyAnimation {
                target: cardEditor
                property: "opacity"
                from: 1
                to: 0
                duration: 300
            }
            PropertyAnimation {
                target: editorBackground
                property: "scale"
                from: 1.0
                to: 0.8
                duration: 300
                easing.type: Easing.InBack
            }
            PropertyAnimation {
                target: editorBackground
                property: "opacity"
                from: 1
                to: 0
                duration: 300
            }
            onFinished: cardEditor.completeHide()
        }
    }

    Rectangle {
        id: confirmDeletePopup
        width: 340
        height: 180
        radius: 15
        color: Colors.theme.foreground
        border.color: Colors.danger
        border.width: 2
        opacity: 0
        visible: false
        z: 2000
        anchors.centerIn: parent

        property string interfaceName: ""

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 25
            spacing: 25
            QText {
                text: qsTr("Delete interface")+ mytrans.emptyString +  " \"" + confirmDeletePopup.interfaceName + "\"?"
                wrapMode: Text.WordWrap
                font.pixelSize: 18
                horizontalAlignment: Text.AlignHCenter
            }

            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 25

                Rectangle {
                    width: 120; height: 45; radius: 10
                    color: Colors.success; border.color: Colors.success; border.width: 2
                    QText {
                        text: qsTr("Cancel")+ mytrans.emptyString; font.pixelSize: 16; anchors.centerIn: parent
                    }
                    MouseArea {
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            confirmDeletePopup.opacity = 0
                            confirmDeletePopup.visible = false
                        }
                    }
                }

                Rectangle {
                    width: 120; height: 45; radius: 10
                    color: Colors.danger; border.color: Colors.danger; border.width: 2
                    QText {
                        text: qsTr("Delete")+ mytrans.emptyString; font.pixelSize: 16; anchors.centerIn: parent
                    }
                    MouseArea {
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            var indexToDelete = -1
                            for (var i = 0; i < parentModel.interfaces.length; i++) {
                                if (parentModel.interfaces[i].name === confirmDeletePopup.interfaceName) {
                                    indexToDelete = i
                                    break
                                }
                            }

                            if (indexToDelete >= 0) {
                                parentModel.interfaces.splice(indexToDelete, 1)
                                parentModel.interfaces = parentModel.interfaces
                            } else {
                                console.error("❌ Interface not found in list:", confirmDeletePopup.interfaceName)
                            }

                            confirmDeletePopup.opacity = 0
                            confirmDeletePopup.visible = false
                        }
                    }
                }
            }
        }

        Behavior on opacity { NumberAnimation { duration: 200 } }
    }
}
