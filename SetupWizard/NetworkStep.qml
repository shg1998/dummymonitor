import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtGraphicalEffects 1.15
import NetworkModule 1.0

Item {
    id: networkStep
    anchors.fill: parent

    // ── References ────────────────────────────────
    property var interfaces: []
    property bool isLoading: false
    property bool hasError: false
    property string errorMessage: ""
    property int hoveredCard: -1
    property int hoveredFirewallCard: -1

    // Firewall properties
    property var firewallRules: []
    property bool isUpdatingFirewall: false

    // ── Network manager ────────────────────────────
    NetworkManager { id: networkManager }

    // ── Refresh interfaces ─────────────────────────
    function refreshInterfaces() {
        isLoading = true
        hasError  = false
        errorMessage = ""
        networkManager.refreshInterfaces()
        fetchTimeout.restart()
    }

    Timer {
        id: fetchTimeout; interval: 10000; repeat: false
        onTriggered: {
            isLoading = false
            hasError  = true
            errorMessage = "Timeout: Unable to fetch interfaces."
            hideErrorTimer.start()
        }
    }
    Timer { id: hideErrorTimer; interval: 4000; repeat: false; onTriggered: hasError = false }

    // ── Connections to NetworkManager ──────────────
    Connections {
        target: networkManager
        function onInterfacesChanged() {
            fetchTimeout.stop()
            isLoading  = false
            interfaces = networkManager.interfaces
        }
        function onOperationFinished(success, message) {
            if (!success) { hasError = true; errorMessage = message; hideErrorTimer.start() }
        }
        function onFirewallRulesChanged() {
            firewallRules = networkManager.firewallRules.filter(r => r.service !== "Unknown")
        }
        function onIsUpdatingFirewallChanged() {
            isUpdatingFirewall = networkManager.isUpdatingFirewall
        }
    }

    // ── Refresh on visibility ──────────────────────
    onVisibleChanged: {
        if (visible) {
            refreshInterfaces()
            networkManager.refreshFirewallRules()
        }
    }

    // ── Background ──────────────────────────────────
    Rectangle {
        anchors.fill: parent
        color: "transparent"
    }

    // ── Main layout ─────────────────────────────────
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        // ── Toolbar ──────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Rectangle {
                id: refreshBtn
                width: 130; height: 40; radius: 12
                color: refreshMa.pressed
                       ? Qt.darker(currentPalette.headerGradientStart, 1.2)
                       : refreshMa.containsMouse
                         ? Qt.lighter(currentPalette.headerGradientStart, 1.1)
                         : currentPalette.headerGradientStart
                Behavior on color { ColorAnimation { duration: 120 } }

                layer.enabled: true
                layer.effect: DropShadow {
                    horizontalOffset: 0; verticalOffset: 3; radius: 10; samples: 21
                    color: currentPalette.shadowDark
                    transparentBorder: true
                }

                RowLayout {
                    anchors.centerIn: parent
                    spacing: 6
                    Text {
                        text: "⟳"
                        color: "white"; font.pixelSize: 18; font.bold: true
                        RotationAnimation on rotation {
                            running: isLoading || isUpdatingFirewall
                            from: 0; to: 360; duration: 900
                            loops: Animation.Infinite
                        }
                    }
                    Text { text: "Refresh"; color: "white"; font.pixelSize: 13; font.bold: true }
                }
                MouseArea {
                    id: refreshMa; anchors.fill: parent; hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        refreshInterfaces()
                        networkManager.refreshFirewallRules()
                    }
                }
            }

            Rectangle {
                visible: !isLoading && !isUpdatingFirewall && interfaces.length > 0
                height: 28; width: countLabel.implicitWidth + 20; radius: 14
                color: currentPalette.inputBackground
                border.color: currentPalette.inputBorder; border.width: 1
                Text {
                    id: countLabel
                    anchors.centerIn: parent
                    text: interfaces.length + " interface" + (interfaces.length !== 1 ? "s" : "")
                    color: currentPalette.textSecondary; font.pixelSize: 12
                }
            }

            Item { Layout.fillWidth: true }

            Row {
                spacing: 8; visible: isLoading || isUpdatingFirewall
                Text {
                    text: isLoading ? "Fetching…" : "Applying…"
                    color: currentPalette.textSecondary; font.pixelSize: 13
                    anchors.verticalCenter: parent.verticalCenter
                }
                Row {
                    spacing: 4; anchors.verticalCenter: parent.verticalCenter
                    Repeater {
                        model: 3
                        Rectangle {
                            width: 7; height: 7; radius: 4
                            color: currentPalette.headerGradientStart
                            SequentialAnimation on opacity {
                                running: isLoading || isUpdatingFirewall
                                loops: Animation.Infinite
                                PauseAnimation { duration: index * 180 }
                                NumberAnimation { from: 0.2; to: 1.0; duration: 400 }
                                NumberAnimation { from: 1.0; to: 0.2; duration: 400 }
                            }
                        }
                    }
                }
            }
        }

        // ── Error banner ─────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            height: hasError ? 48 : 0
            visible: height > 0
            radius: 12; clip: true
            color: darkMode ? "#3d1a1a" : "#fdecea"
            border.color: "#e74c3c"; border.width: 1
            Behavior on height { NumberAnimation { duration: 220; easing.type: Easing.OutCubic } }

            RowLayout {
                anchors.fill: parent; anchors.margins: 12; spacing: 10
                Text { text: "⚠"; font.pixelSize: 16; color: "#e74c3c" }
                Text {
                    text: errorMessage; color: "#e74c3c"; font.pixelSize: 13
                    Layout.fillWidth: true; elide: Text.ElideRight
                }
                Rectangle {
                    width: 24; height: 24; radius: 12
                    color: dismissMa.containsMouse ? "#e74c3c" : "transparent"
                    Behavior on color { ColorAnimation { duration: 120 } }
                    Text { anchors.centerIn: parent; text: "✕"; font.pixelSize: 11; color: "#e74c3c" }
                    MouseArea {
                        id: dismissMa; anchors.fill: parent; hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: hasError = false
                    }
                }
            }
        }

        // ── Tab Bar ──────────────────────────────────
        TabBar {
            id: tabBar
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            contentHeight: 40
            background: Rectangle {
                color: "transparent"
            }

            TabButton {
                text: "Interfaces"
                width: 140
                font.pixelSize: 14
                font.bold: true
                background: Rectangle {
                    color: tabBar.currentIndex === 0 ? currentPalette.cardBackground : "transparent"
                    radius: 10
                    border.color: tabBar.currentIndex === 0 ? currentPalette.inputBorder : "transparent"
                    border.width: 1
                }
                contentItem: Text {
                    text: parent.text
                    color: tabBar.currentIndex === 0 ? currentPalette.textPrimary : currentPalette.textSecondary
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
            TabButton {
                text: "Firewall"
                width: 140
                font.pixelSize: 14
                font.bold: true
                background: Rectangle {
                    color: tabBar.currentIndex === 1 ? currentPalette.cardBackground : "transparent"
                    radius: 10
                    border.color: tabBar.currentIndex === 1 ? currentPalette.inputBorder : "transparent"
                    border.width: 1
                }
                contentItem: Text {
                    text: parent.text
                    color: tabBar.currentIndex === 1 ? currentPalette.textPrimary : currentPalette.textSecondary
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }

        // ── Tab Content ─────────────────────────────
        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: tabBar.currentIndex

            // ── Interfaces Tab ───────────────────────
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                // Empty state
                ColumnLayout {
                    anchors.centerIn: parent
                    spacing: 16
                    visible: interfaces.length === 0 && !isLoading

                    Rectangle {
                        Layout.alignment: Qt.AlignHCenter
                        width: 72; height: 72; radius: 36
                        color: currentPalette.inputBackground
                        Text { anchors.centerIn: parent; text: "🛰️"; font.pixelSize: 36 }
                    }
                    Text {
                        Layout.alignment: Qt.AlignHCenter
                        text: "No network interfaces found"
                        color: currentPalette.textSecondary; font.pixelSize: 16
                    }
                    Text {
                        Layout.alignment: Qt.AlignHCenter
                        text: "Try refreshing or check your system settings"
                        color: currentPalette.textSecondary; font.pixelSize: 13
                    }
                }

                // GridView
                GridView {
                    id: cardsGrid
                    anchors.fill: parent
                    visible: interfaces.length > 0
                    clip: true

                    model: interfaces
                    cellWidth: Math.max(10, (width - 14) / 2)
                    cellHeight: 214
                    delegate: interfaceCardDelegate

                    ScrollBar.vertical: ScrollBar {
                        policy: ScrollBar.AsNeeded
                    }
                    ScrollBar.horizontal: ScrollBar {
                        policy: ScrollBar.AlwaysOff
                    }
                }
            }

            // ── Firewall Tab ─────────────────────────
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                // Empty state
                ColumnLayout {
                    anchors.centerIn: parent
                    spacing: 16
                    visible: firewallRules.length === 0 && !isUpdatingFirewall

                    Rectangle {
                        Layout.alignment: Qt.AlignHCenter
                        width: 72; height: 72; radius: 36
                        color: currentPalette.inputBackground
                        Text { anchors.centerIn: parent; text: "🛡️"; font.pixelSize: 36 }
                    }
                    Text {
                        Layout.alignment: Qt.AlignHCenter
                        text: "No firewall rules found"
                        color: currentPalette.textSecondary; font.pixelSize: 16
                    }
                    Text {
                        Layout.alignment: Qt.AlignHCenter
                        text: "Make sure the firewall service is active"
                        color: currentPalette.textSecondary; font.pixelSize: 13
                    }
                }

                // Firewall grid
                GridView {
                    id: firewallGrid
                    anchors.fill: parent
                    visible: firewallRules.length > 0
                    clip: true

                    model: firewallRules
                    cellWidth: Math.max(10, (width - 14) / 2)
                    cellHeight: 214
                    delegate: firewallCardDelegate

                    ScrollBar.vertical: ScrollBar {
                        policy: ScrollBar.AsNeeded
                    }
                    ScrollBar.horizontal: ScrollBar {
                        policy: ScrollBar.AlwaysOff
                    }
                }

                // Loading overlay (only for firewall updates)
                Item {
                    id: firewallLoadingOverlay
                    anchors.fill: parent
                    visible: isUpdatingFirewall
                    z: 9999

                    Rectangle {
                        anchors.fill: parent
                        color: darkMode ? "#80000000" : "#80ffffff"
                    }

                    ColumnLayout {
                        anchors.centerIn: parent
                        spacing: 20

                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 50; height: 50; radius: 25
                            color: "transparent"
                            border.width: 3
                            border.color: currentPalette.headerGradientStart
                            Rectangle {
                                width: 3; height: 15
                                color: currentPalette.headerGradientStart
                                anchors.top: parent.top; anchors.topMargin: 3
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            RotationAnimation on rotation {
                                from: 0; to: 360; duration: 1000; loops: Animation.Infinite
                                running: isUpdatingFirewall
                            }
                        }
                        Text {
                            text: "Applying Rules …"
                            color: currentPalette.textPrimary
                            font.pixelSize: 14
                            font.bold: true
                        }
                    }
                }
            }
        }
    }

    // ── Interface Card Delegate ────────────────────
    Component {
        id: interfaceCardDelegate
        Rectangle {
            id: card
            property bool isWifi:      modelData.type === "WIFI"
            property bool isHovered:   networkStep.hoveredCard === index
            property bool isConnected: modelData.connected

            width:  cardsGrid.cellWidth - 7
            height: 200
            radius: 18
            color:  currentPalette.cardBackground
            border.color: isHovered
                          ? currentPalette.headerGradientStart
                          : currentPalette.inputBorder
            border.width: isHovered ? 2 : 1

            Behavior on border.color { ColorAnimation { duration: 150 } }
            Behavior on scale { NumberAnimation { duration: 120; easing.type: Easing.OutBack } }
            scale: isHovered ? 1.015 : 1.0

            layer.enabled: true
            layer.effect: DropShadow {
                horizontalOffset: 0
                verticalOffset: isHovered ? 8 : 4
                radius: isHovered ? 20 : 12
                samples: 25
                color: isHovered ? currentPalette.shadowDark : currentPalette.shadowLight
                transparentBorder: true
                Behavior on verticalOffset { NumberAnimation { duration: 150 } }
                Behavior on radius         { NumberAnimation { duration: 150 } }
            }

            MouseArea {
                anchors.fill: parent; hoverEnabled: true
                onEntered: networkStep.hoveredCard = index
                onExited:  networkStep.hoveredCard = -1
            }

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 0

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Rectangle {
                        width: 48; height: 48; radius: 14
                        gradient: Gradient {
                            GradientStop { position: 0.0; color: card.isWifi ? "#e74c3c" : "#3498db" }
                            GradientStop { position: 1.0; color: card.isWifi ? "#c0392b" : "#2980b9" }
                        }
                        layer.enabled: true
                        layer.effect: DropShadow {
                            horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                            color: card.isWifi ? "#40e74c3c" : "#403498db"
                            transparentBorder: true
                        }
                        Text {
                            anchors.centerIn: parent
                            text: card.isWifi ? "W" : "E"
                            font.pixelSize: 22
                            color: "white"
                        }
                    }

                    ColumnLayout {
                        spacing: 3; Layout.fillWidth: true
                        Text {
                            text: modelData.name
                            font.pixelSize: 17; font.bold: true
                            color: currentPalette.textPrimary
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        Rectangle {
                            width: typeLbl.implicitWidth + 10; height: 18; radius: 9
                            color: card.isWifi
                                   ? (darkMode ? "#3de74c3c" : "#fde8e8")
                                   : (darkMode ? "#3d3498db" : "#e8f4fd")
                            Text {
                                id: typeLbl
                                anchors.centerIn: parent
                                text: card.isWifi ? "Wireless" : "Ethernet"
                                font.pixelSize: 11
                                color: card.isWifi
                                       ? (darkMode ? "#ff8080" : "#e74c3c")
                                       : (darkMode ? "#80c8ff" : "#3498db")
                            }
                        }
                    }

                    ColumnLayout {
                        spacing: 4
                        Layout.alignment: Qt.AlignTop
                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 10; height: 10; radius: 5
                            color: card.isConnected ? "#2ecc71" : "#e74c3c"
                            Rectangle {
                                anchors.centerIn: parent
                                width: 18; height: 18; radius: 9
                                color: card.isConnected ? "#402ecc71" : "#40e74c3c"
                                SequentialAnimation on opacity {
                                    running: card.isConnected; loops: Animation.Infinite
                                    NumberAnimation { from: 1; to: 0; duration: 1200 }
                                    NumberAnimation { from: 0; to: 1; duration: 1200 }
                                }
                            }
                        }
                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: card.isConnected ? "Up" : "Down"
                            font.pixelSize: 10
                            color: card.isConnected ? "#2ecc71" : "#e74c3c"
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true; height: 1
                    color: currentPalette.inputBorder
                    Layout.topMargin: 12; Layout.bottomMargin: 12
                }

                Rectangle {
                    Layout.fillWidth: true; height: 36; radius: 10
                    color: currentPalette.inputBackground
                    border.color: currentPalette.inputBorder; border.width: 1

                    RowLayout {
                        anchors.fill: parent; anchors.margins: 10; spacing: 8
                        Rectangle {
                            width: 28; height: 20; radius: 6
                            color: currentPalette.headerGradientStart
                            Text { anchors.centerIn: parent; text: "IP"; color: "white"; font.pixelSize: 10; font.bold: true }
                        }
                        Text {
                            text: modelData.ip
                            color: currentPalette.textPrimary; font.pixelSize: 13
                            Layout.fillWidth: true; elide: Text.ElideRight
                            font.family: "monospace"
                        }
                        Text {
                            text: "⎘"
                            color: currentPalette.textSecondary; font.pixelSize: 14
                            visible: card.isHovered
                            MouseArea {
                                anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                onClicked: { /* clipboard */ }
                            }
                        }
                    }
                }

                Item { Layout.fillHeight: true }

                Rectangle {
                    Layout.fillWidth: true; height: 36; radius: 10
                    color: configMa.pressed
                           ? currentPalette.inputPressed
                           : configMa.containsMouse
                             ? currentPalette.inputHover
                             : currentPalette.inputBackground
                    border.color: configMa.containsMouse
                                  ? currentPalette.headerGradientStart
                                  : currentPalette.inputBorder
                    border.width: 1
                    Behavior on color       { ColorAnimation { duration: 120 } }
                    Behavior on border.color { ColorAnimation { duration: 120 } }

                    RowLayout {
                        anchors.centerIn: parent; spacing: 6
                        Text { text: "⚙"; font.pixelSize: 14; color: currentPalette.textPrimary }
                        Text {
                            text: "Configure"; font.pixelSize: 13
                            color: currentPalette.textPrimary
                            font.bold: configMa.containsMouse
                        }
                    }
                    MouseArea {
                        id: configMa; anchors.fill: parent
                        hoverEnabled: true; cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            configPopup.interfaceData = modelData
                            configPopup.open()
                        }
                    }
                }
            }
        }
    }

    // ── Firewall Card Delegate ─────────────────────
    Component {
        id: firewallCardDelegate
        Rectangle {
            id: firewallCard
            width: firewallGrid.cellWidth - 7
            height: 200
            radius: 18
            color: currentPalette.cardBackground
            border.color: networkStep.hoveredFirewallCard === index
                          ? currentPalette.headerGradientStart
                          : currentPalette.inputBorder
            border.width: networkStep.hoveredFirewallCard === index ? 2 : 1
            Behavior on border.color { ColorAnimation { duration: 150 } }

            // Drop shadow
            layer.enabled: true
            layer.effect: DropShadow {
                horizontalOffset: 0
                verticalOffset: networkStep.hoveredFirewallCard === index ? 8 : 4
                radius: networkStep.hoveredFirewallCard === index ? 20 : 12
                samples: 25
                color: networkStep.hoveredFirewallCard === index
                       ? currentPalette.shadowDark
                       : currentPalette.shadowLight
                transparentBorder: true
                Behavior on verticalOffset { NumberAnimation { duration: 150 } }
                Behavior on radius         { NumberAnimation { duration: 150 } }
            }

            MouseArea {
                anchors.fill: parent; hoverEnabled: true
                onEntered: networkStep.hoveredFirewallCard = index
                onExited:  networkStep.hoveredFirewallCard = -1
            }

            // Data properties
            property int myPort: parseInt(modelData.port)
            property bool myInbound: modelData.inbound
            property bool myOutbound: modelData.outbound

            // 🔥 تابع toggleRule اضافه شده
            function toggleRule(targetType, isChecked) {
               //  console.log("🚀 toggleRule called: port=" + myPort + " target=" + targetType + " checked=" + isChecked);
                var newInbound = (targetType === "INBOUND") ? isChecked : myInbound
                var newOutbound = (targetType === "OUTBOUND") ? isChecked : myOutbound
                networkManager.setFirewallRule(myPort, newInbound, newOutbound)
            }

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 10

                // Header: port icon + service name
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Rectangle {
                        width: 48; height: 48; radius: 14
                        gradient: Gradient {
                            GradientStop { position: 0.0; color: currentPalette.headerGradientStart }
                            GradientStop { position: 1.0; color: currentPalette.headerGradientEnd }
                        }
                        layer.enabled: true
                        layer.effect: DropShadow {
                            horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                            color: currentPalette.shadowLight
                            transparentBorder: true
                        }
                        Text {
                            anchors.centerIn: parent
                            text: modelData.port
                            font.pixelSize: 18; font.bold: true
                            color: "white"
                        }
                    }

                    ColumnLayout {
                        spacing: 2; Layout.fillWidth: true
                        Text {
                            text: qsTr("Port") + " " + modelData.port
                            font.pixelSize: 17; font.bold: true
                            color: currentPalette.textPrimary
                        }
                        Text {
                            text: modelData.service
                            font.pixelSize: 13
                            color: currentPalette.textSecondary
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true; height: 1
                    color: currentPalette.inputBorder
                }

                // Switches for Inbound / Outbound
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 20

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        Text {
                            text: qsTr("Inbound")
                            font.pixelSize: 13; font.bold: true
                            color: currentPalette.textSecondary
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Switch {
                            id: swInbound
                            Layout.alignment: Qt.AlignHCenter
                            checked: firewallCard.myInbound
                            indicator: Rectangle {
                                implicitWidth: 56; implicitHeight: 28
                                radius: 14
                                color: swInbound.checked ? "#2ecc71" : "#e74c3c"
                                border.color: swInbound.checked ? "#27ae60" : "#c0392b"
                                Rectangle {
                                    x: swInbound.checked ? parent.width - width - 2 : 2
                                    width: 24; height: 24; radius: 12
                                    anchors.verticalCenter: parent.verticalCenter
                                    color: "white"
                                    Behavior on x { NumberAnimation { duration: 200 } }
                                }
                            }
                            contentItem: Text {
                                text: swInbound.checked ? qsTr("ALLOW") : qsTr("DENY")
                                font.pixelSize: 12; font.bold: true
                                color: swInbound.checked ? "#2ecc71" : "#e74c3c"
                                verticalAlignment: Text.AlignVCenter
                                leftPadding: swInbound.indicator.width + 10
                            }
                            onClicked: firewallCard.toggleRule("INBOUND", checked)
                        }
                    }

                    Rectangle { width: 1; Layout.fillHeight: true; color: currentPalette.inputBorder }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        Text {
                            text: qsTr("Outbound")
                            font.pixelSize: 13; font.bold: true
                            color: currentPalette.textSecondary
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Switch {
                            id: swOutbound
                            Layout.alignment: Qt.AlignHCenter
                            checked: firewallCard.myOutbound
                            indicator: Rectangle {
                                implicitWidth: 56; implicitHeight: 28
                                radius: 14
                                color: swOutbound.checked ? "#2ecc71" : "#e74c3c"
                                border.color: swOutbound.checked ? "#27ae60" : "#c0392b"
                                Rectangle {
                                    x: swOutbound.checked ? parent.width - width - 2 : 2
                                    width: 24; height: 24; radius: 12
                                    anchors.verticalCenter: parent.verticalCenter
                                    color: "white"
                                    Behavior on x { NumberAnimation { duration: 200 } }
                                }
                            }
                            contentItem: Text {
                                text: swOutbound.checked ? qsTr("ALLOW") : qsTr("DENY")
                                font.pixelSize: 12; font.bold: true
                                color: swOutbound.checked ? "#2ecc71" : "#e74c3c"
                                verticalAlignment: Text.AlignVCenter
                                leftPadding: swOutbound.indicator.width + 10
                            }
                            onClicked: firewallCard.toggleRule("OUTBOUND", checked)
                        }
                    }
                }
            }
        }
    }

    // ── Config Popup (unchanged) ────────────────────
    Popup {
        id: configPopup
        modal: true; focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        width: 500
        height: popupContent.implicitHeight + 56
        Behavior on height { NumberAnimation { duration: 220; easing.type: Easing.OutCubic } }
        anchors.centerIn: parent

        property var    interfaceData:  null
        property string selectedMethod: "static"
        property string ipAddr:   ""
        property string netmask:  ""
        property string gateway:  ""

        property bool ipValid:      ipAddr.match(/^(\d{1,3}\.){3}\d{1,3}$/) !== null || selectedMethod === "dhcp"
        property bool netmaskValid: netmask.match(/^(\d{1,3}\.){3}\d{1,3}$/) !== null || selectedMethod === "dhcp"
        property bool canApply:     selectedMethod === "dhcp" || (ipValid && netmaskValid)

        onOpened: {
            if (interfaceData) {
                selectedMethod = (interfaceData.ipMethod === "dhcp") ? "dhcp" : "static"
                ipAddr   = (interfaceData.ip !== "Not configured") ? interfaceData.ip : ""
                netmask  = interfaceData.netmask || "255.255.255.0"
                gateway  = interfaceData.gateway || ""
            }
        }

        enter: Transition {
            NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 200 }
            NumberAnimation { property: "scale";   from: 0.92; to: 1; duration: 200; easing.type: Easing.OutBack }
        }
        exit: Transition {
            NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 150 }
            NumberAnimation { property: "scale";   from: 1; to: 0.92; duration: 150 }
        }

        background: Rectangle {
            color: currentPalette.cardBackground
            radius: 22
            border.color: currentPalette.inputBorder; border.width: 1
            layer.enabled: true
            layer.effect: DropShadow {
                horizontalOffset: 0; verticalOffset: 12; radius: 32; samples: 65
                color: currentPalette.shadowDark
                transparentBorder: true
            }
        }

        contentItem: ColumnLayout {
            id: popupContent
            spacing: 20

            // ── popup header ─────────────────
            RowLayout {
                Layout.fillWidth: true; spacing: 14

                Rectangle {
                    width: 44; height: 44; radius: 12
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: currentPalette.headerGradientStart }
                        GradientStop { position: 1.0; color: currentPalette.headerGradientEnd }
                    }
                    Text { anchors.centerIn: parent; text: "⚙"; font.pixelSize: 22; color: "white" }
                }
                ColumnLayout {
                    spacing: 2
                    Text {
                        text: "Configure Interface"
                        font.pixelSize: 20; font.bold: true
                        color: currentPalette.textPrimary
                    }
                    Text {
                        text: configPopup.interfaceData ? configPopup.interfaceData.name : ""
                        font.pixelSize: 13; color: currentPalette.textSecondary
                    }
                }
                Item { Layout.fillWidth: true }

                Rectangle {
                    width: 36; height: 36; radius: 8
                    color: closeMa.pressed
                           ? Qt.darker("#e74c3c", 1.2)
                           : closeMa.containsMouse
                             ? "#e74c3c"
                             : currentPalette.inputBackground
                    border.color: closeMa.containsMouse ? "#e74c3c" : currentPalette.inputBorder
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 120 } }

                    Text {
                        anchors.centerIn: parent
                        text: "✕"
                        font.pixelSize: 14; font.bold: true
                        color: closeMa.containsMouse ? "white" : currentPalette.textSecondary
                        Behavior on color { ColorAnimation { duration: 120 } }
                    }
                    MouseArea {
                        id: closeMa; anchors.fill: parent
                        hoverEnabled: true; cursorShape: Qt.PointingHandCursor
                        onClicked: configPopup.close()
                    }
                }
            }

            Rectangle { Layout.fillWidth: true; height: 1; color: currentPalette.inputBorder }

            // ── method selector ──────────────
            ColumnLayout {
                Layout.fillWidth: true; spacing: 8
                Text {
                    text: "IP Assignment Method"
                    font.pixelSize: 13; font.bold: true
                    color: currentPalette.textAccent
                }
                Rectangle {
                    Layout.fillWidth: true; height: 44; radius: 12
                    color: currentPalette.inputBackground
                    border.color: currentPalette.inputBorder; border.width: 1

                    RowLayout {
                        anchors.fill: parent; anchors.margins: 4; spacing: 4
                        Repeater {
                            model: [
                                { label: "Static IP", value: "static", icon: "⚡" },
                                { label: "DHCP",      value: "dhcp",   icon: "🔃" }
                            ]
                            Rectangle {
                                Layout.fillWidth: true; Layout.fillHeight: true; radius: 9
                                color: configPopup.selectedMethod === modelData.value
                                       ? currentPalette.headerGradientStart
                                       : "transparent"
                                Behavior on color { ColorAnimation { duration: 150 } }

                                layer.enabled: configPopup.selectedMethod === modelData.value
                                layer.effect: DropShadow {
                                    horizontalOffset: 0; verticalOffset: 2; radius: 6; samples: 13
                                    color: "#40000000"; transparentBorder: true
                                }

                                RowLayout {
                                    anchors.centerIn: parent; spacing: 6
                                    Text { text: modelData.icon; font.pixelSize: 14 }
                                    Text {
                                        text: modelData.label; font.pixelSize: 13; font.bold: true
                                        color: configPopup.selectedMethod === modelData.value
                                               ? "white"
                                               : currentPalette.textSecondary
                                        Behavior on color { ColorAnimation { duration: 150 } }
                                    }
                                }
                                MouseArea {
                                    anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                    onClicked: configPopup.selectedMethod = modelData.value
                                }
                            }
                        }
                    }
                }
            }

            // ── static fields ────────────────
            ColumnLayout {
                Layout.fillWidth: true; spacing: 12
                visible: configPopup.selectedMethod === "static"
                opacity: configPopup.selectedMethod === "static" ? 1 : 0
                Behavior on opacity { NumberAnimation { duration: 200 } }

                Repeater {
                    model: [
                        { label: "IP Address",  placeholder: "e.g. 192.168.1.100", prop: "ipAddr",  icon: "🌐" },
                        { label: "Subnet Mask", placeholder: "e.g. 255.255.255.0", prop: "netmask", icon: "🔢" },
                        { label: "Gateway",     placeholder: "e.g. 192.168.1.1",   prop: "gateway", icon: "🚪" }
                    ]
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 6
                        Text {
                            text: modelData.label
                            font.pixelSize: 12; font.bold: true
                            color: currentPalette.textAccent
                        }
                        Rectangle {
                            Layout.fillWidth: true; height: 42; radius: 10
                            color: innerField.activeFocus
                                   ? currentPalette.inputHover
                                   : currentPalette.inputBackground
                            border.color: innerField.activeFocus
                                          ? currentPalette.inputBorderFocus
                                          : currentPalette.inputBorder
                            border.width: innerField.activeFocus ? 2 : 1
                            Behavior on border.color { ColorAnimation { duration: 150 } }
                            Behavior on color        { ColorAnimation { duration: 150 } }

                            RowLayout {
                                anchors.fill: parent; anchors.margins: 10; spacing: 8
                                Text { text: modelData.icon; font.pixelSize: 14 }
                                TextField {
                                    id: innerField
                                    Layout.fillWidth: true
                                    placeholderText: modelData.placeholder
                                    text: {
                                        if (modelData.prop === "ipAddr")  return configPopup.ipAddr
                                        if (modelData.prop === "netmask") return configPopup.netmask
                                        if (modelData.prop === "gateway") return configPopup.gateway
                                        return ""
                                    }
                                    onTextChanged: {
                                        if (modelData.prop === "ipAddr")  configPopup.ipAddr   = text
                                        if (modelData.prop === "netmask") configPopup.netmask  = text
                                        if (modelData.prop === "gateway") configPopup.gateway  = text
                                    }
                                    color: currentPalette.textPrimary
                                    font.pixelSize: 13; font.family: "monospace"
                                    background: Item {}
                                    placeholderTextColor: currentPalette.textSecondary
                                }
                            }
                        }
                    }
                }
            }

            // ── dhcp info ────────────────────
            Rectangle {
                Layout.fillWidth: true; height: 60; radius: 12
                visible: configPopup.selectedMethod === "dhcp"
                color: darkMode ? "#1a3a2a" : "#eafaf1"
                border.color: "#2ecc71"; border.width: 1

                RowLayout {
                    anchors.fill: parent; anchors.margins: 14; spacing: 12
                    Text { text: "✓"; font.pixelSize: 20; color: "#2ecc71"; font.bold: true }
                    ColumnLayout {
                        spacing: 2
                        Text { text: "DHCP will be used"; font.pixelSize: 13; font.bold: true; color: "#2ecc71" }
                        Text { text: "IP address will be assigned automatically"; font.pixelSize: 12; color: currentPalette.textSecondary }
                    }
                }
            }

            // ── action buttons ───────────────
            RowLayout {
                Layout.fillWidth: true; spacing: 12

                Item { Layout.fillWidth: true }

                Rectangle {
                    width: 110; height: 40; radius: 10
                    color: cancelMa.pressed
                           ? currentPalette.inputPressed
                           : cancelMa.containsMouse
                             ? currentPalette.inputHover
                             : currentPalette.inputBackground
                    border.color: cancelMa.containsMouse
                                  ? currentPalette.textSecondary
                                  : currentPalette.inputBorder
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 120 } }

                    Text {
                        anchors.centerIn: parent
                        text: "Cancel"
                        color: currentPalette.textPrimary
                        font.pixelSize: 13
                        font.bold: cancelMa.containsMouse
                    }
                    MouseArea {
                        id: cancelMa; anchors.fill: parent; hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: configPopup.close()
                    }
                }

                Rectangle {
                    width: 110; height: 40; radius: 10
                    color: configPopup.canApply
                           ? (applyMa.pressed
                              ? Qt.darker(currentPalette.headerGradientStart, 1.2)
                              : applyMa.containsMouse
                                ? Qt.lighter(currentPalette.headerGradientStart, 1.1)
                                : currentPalette.headerGradientStart)
                           : currentPalette.stepInactive
                    opacity: configPopup.canApply ? 1.0 : 0.5
                    Behavior on color { ColorAnimation { duration: 120 } }

                    layer.enabled: configPopup.canApply
                    layer.effect: DropShadow {
                        horizontalOffset: 0; verticalOffset: 3; radius: 8; samples: 17
                        color: "#40000000"; transparentBorder: true
                    }

                    RowLayout {
                        anchors.centerIn: parent; spacing: 6
                        Text { text: "✓"; font.pixelSize: 14; color: "white" }
                        Text { text: "Apply"; color: "white"; font.pixelSize: 13; font.bold: true }
                    }
                    MouseArea {
                        id: applyMa;
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: configPopup.canApply ? Qt.PointingHandCursor : Qt.ForbiddenCursor
                        enabled: configPopup.canApply
                        onClicked: {
                            if (configPopup.interfaceData) {
                                var isDhcp = (configPopup.selectedMethod === "dhcp")
                                networkManager.setInterfaceConfig(
                                            configPopup.interfaceData.name,
                                            isDhcp,
                                            isDhcp ? "" : configPopup.ipAddr,
                                            isDhcp ? "" : configPopup.netmask,
                                            isDhcp ? "" : configPopup.gateway
                                            )
                                refreshInterfaces()
                            }
                            configPopup.close()
                        }
                    }
                }
            }
        }
    }
}
