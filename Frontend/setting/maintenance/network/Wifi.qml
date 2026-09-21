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
    width: parent.width
    height: 400

    property bool isFetchingWifi: false
    property bool showLoading: isFetchingWifi
    property var wifiList: []

    Component.onCompleted: {
        parentModel.isFetchingWifi = true
      //  dsNetwork.discoverWifiNetworks()
    }

    onVisibleChanged: {
        if(visible){
            dsNetwork.wifiSetting.ssid = "refresh";
            dsNetwork.wifiSetting.password = "";
            dsNetwork.wifiSetting.timestamp = new Date().getTime();
            dsNetwork.emit_wifiSetting();
        }else {
            isFetchingWifi = true
        }
    }


    Connections {
        target: dsNetwork
        function onNetworkResultChanged(value) {

            if (!value || !value.iwlist)
                return

            var list = value.iwlist.slice()


            list.sort(function (a, b) {

                if (a.connected !== b.connected) {
                    return a.connected ? -1 : 1
                }

                var sa = Number(a.signal) || 0
                var sb = Number(b.signal) || 0

                return sb - sa
            })

            parentModel.wifiList = list
            parentModel.isFetchingWifi = false
        }
    }

    property Item currentPopup: wifiActionPopup
    property var currentCard: null

    function closeCurrentPopup() {
        if (currentPopup && currentPopup.visible) {
            currentPopup.hidePopup()
        }
    }

    function showPopupFor(card, data) {
        if (currentPopup.visible && currentCard !== card) {
            closeCurrentPopup();
        }
        if (!data) return;

        currentCard = card;
        currentPopup = wifiActionPopup;
        wifiActionPopup.setModelData(data);
        wifiActionPopup.calculateAndShow();
    }

    Rectangle {
        id: rootRect
        width: parent.width
        height: 500
        color: "transparent"

        Item {
            id: loadingContainer
            anchors.fill: parent
            visible: parentModel.showLoading
            anchors.topMargin: -15
            height: 500
            z: 9999

            Rectangle {
                anchors.fill: parent
                color: "#80000000"
                MouseArea { anchors.fill: parent }
            }

            Column {
                anchors.centerIn: parent; spacing: 20
                Rectangle {
                    width: 50; height: 50; radius: 25
                    color: "transparent"; border.width: 3; border.color: Colors.theme.primary
                    anchors.horizontalCenter: parent.horizontalCenter

                    Rectangle {
                        width: 3; height: 15; color: Colors.theme.primary;
                        anchors.top: parent.top; anchors.topMargin: 3;
                        anchors.horizontalCenter: parent.horizontalCenter
                    }

                    RotationAnimation on rotation {
                        from: 0; to: 360; duration: 1000;
                        loops: Animation.Infinite; running: parentModel.showLoading
                    }
                }
                QText {
                    text: qsTr("Scanning Networks")+ mytrans.emptyString + "... ";
                    font.pixelSize: 14;
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }

        Rectangle {
            id: modalOverlay
            anchors.fill: parent
            color: "#80000000"
            visible: wifiActionPopup.visible
            anchors.topMargin: -15
            z: 999

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    parentModel.closeCurrentPopup()
                }
            }
        }

        Flickable {
            id: scrollView
            anchors.fill: parent
            anchors.margins: 0
            anchors.topMargin: -15
            contentWidth: width
            contentHeight: wifiContent.height * 1.1
            clip: true
            boundsBehavior: Flickable.StopAtBounds

            ScrollBar.vertical: ScrollBar {
                id: scrollBar
                policy: ScrollBar.AsNeeded
                active: true
                width: 12
                contentItem: Rectangle { implicitWidth: 8; radius: 4; color: scrollBar.pressed ? Colors.theme.primary : Colors.theme.secondary; opacity: scrollBar.pressed ? 1.0 : 0.8 }
                background: Rectangle { implicitWidth: 12; radius: 6; color: Colors.theme.action; opacity: 0.4 }
            }

            Column {
                id: wifiContent
                width: parent.width
                spacing: 10
                anchors.horizontalCenter: parent.horizontalCenter

                Repeater {
                    model: parentModel.wifiList

                    Rectangle {
                        id: wifiCard
                        width: wifiContent.width - 30
                        height: 80
                        radius: 15

                        property var wifiData: modelData

                        color: wifiCard.wifiData.connected ?
                                   (cardMouseArea.containsMouse ? Qt.lighter(Colors.theme.foreground, 1.2) : Colors.theme.foreground) :
                                   (cardMouseArea.containsMouse ? Qt.lighter(Colors.theme.foreground, 1.1) : Colors.theme.foreground)
                        border.color: wifiCard.wifiData.connected ?
                                          (cardMouseArea.containsMouse ? Colors.success : Colors.success) :
                                          (cardMouseArea.containsMouse ? Colors.theme.primary : Colors.theme.primary)
                        border.width: cardMouseArea.containsMouse ? 3 : 2

                        MouseArea {
                            id: cardMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                if (!wifiCard.wifiData.connected) {
                                    parentModel.showPopupFor(wifiCard, wifiCard.wifiData)
                                }
                            }
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 15
                            spacing: 15

                            ColumnLayout {
                                spacing: 5
                                Layout.fillWidth: true

                                RowLayout {
                                    Layout.fillWidth: true

                                    QText {
                                        text: wifiCard.wifiData.ssid
                                        font.pixelSize: 16
                                        Layout.fillWidth: true
                                        elide: Text.ElideRight
                                    }

                                    QText {
                                        text: wifiCard.wifiData.connected ? qsTr("Connected")+ mytrans.emptyString :
                                                                            (wifiCard.wifiData.security === "None" ? qsTr("Open")+ mytrans.emptyString : wifiCard.wifiData.security)
                                        font.pixelSize: 12
                                        color: wifiCard.wifiData.connected ? Colors.success :
                                                                             (wifiCard.wifiData.security === "None" ? Colors.warning : Colors.danger)
                                    }
                                }

                                RowLayout {
                                    spacing: 15
                                    Layout.fillWidth: true

                                    QText {
                                        text: qsTr("Signal")+ mytrans.emptyString + ": " + (wifiCard.wifiData.signal >= 3 ? qsTr("Strong")+ mytrans.emptyString : wifiCard.wifiData.signal >= 2 ? qsTr("Medium")+ mytrans.emptyString : qsTr("Weak")+ mytrans.emptyString)
                                        font.pixelSize: 12
                                        color: wifiCard.wifiData.signal >= 3 ? Colors.success : wifiCard.wifiData.signal >= 2 ? Colors.warning : Colors.danger
                                    }

                                    QText {
                                        text: wifiCard.wifiData["Signal level"]
                                        font.pixelSize: 12
                                        color: Colors.light
                                        opacity: 0.7
                                    }

                                    QText {
                                        text: wifiCard.wifiData.MAC
                                        font.pixelSize: 10
                                        color: Colors.light
                                        opacity: 0.7
                                        Layout.fillWidth: true
                                        horizontalAlignment: Text.AlignRight
                                        elide: Text.ElideLeft
                                    }
                                }
                            }

                            RowLayout {
                                spacing: 2
                                Layout.alignment: Qt.AlignVCenter
                                Layout.rightMargin: 10

                                Repeater {
                                    model: 4
                                    Rectangle {
                                        width: 4 + (index * 2)
                                        height: 10 + (index * 5)
                                        radius: 2
                                        Layout.alignment: Qt.AlignBottom

                                        color: {
                                            var level = Number(wifiCard.wifiData.signal);
                                            var isConnected = wifiCard.wifiData.connected;

                                            if (index < level) {
                                                if (isConnected) return Colors.success;
                                                if (level >= 3) return Colors.success;
                                                if (level === 2) return Colors.warning;
                                                return Colors.danger;
                                            }
                                            return Colors.theme.mute;
                                        }

                                        SequentialAnimation on opacity {
                                            running: wifiCard.wifiData.connected && index < Number(wifiCard.wifiData.signal)
                                            loops: Animation.Infinite
                                            NumberAnimation { from: 0.5; to: 1.0; duration: 600 }
                                            NumberAnimation { from: 1.0; to: 0.5; duration: 600 }
                                        }
                                    }
                                }
                            }

                            Rectangle {
                                width: 45
                                height: 45
                                radius: 22
                                color: wifiCard.wifiData.connected ? Colors.success : Colors.theme.primary
                                Layout.alignment: Qt.AlignVCenter

                                QText {
                                    anchors.centerIn: parent
                                    text: wifiCard.wifiData.connected ? "✓" : "→"
                                    font.pixelSize: 20
                                }

                                MouseArea {
                                    anchors.fill: parent
                                    onClicked: {
                                        if (!wifiCard.wifiData.connected) {
                                            parentModel.showPopupFor(wifiCard, wifiCard.wifiData)
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

            }
        }
    }

    Rectangle {
        id: wifiActionPopup
        width: 350
        height: popupContent.implicitHeight + 40
        radius: 15
        color: Colors.theme.foreground
        border.color: Colors.theme.primary
        border.width: 2
        opacity: 0
        visible: false
        z: 1000

        property Item sourceCard: null
        property var currentModel: null

        function setModelData(modelData) {
            currentModel = modelData
            passwordField.text = ""
        }

        ColumnLayout {
            id: popupContent
            anchors.fill: parent
            anchors.margins: 20
            spacing: 15

            RowLayout {
                Layout.fillWidth: true

                QText {
                    id: popupTitle
                    text: qsTr("Connect to")+ mytrans.emptyString + " " + (wifiActionPopup.currentModel ? wifiActionPopup.currentModel.ssid : "")
                    font.pixelSize: 16
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                    verticalAlignment: Text.AlignVCenter
                }

                Rectangle {
                    width: 45; height: 40; radius: 10
                    color: connectBtnMouseArea.containsMouse ? Qt.lighter(Colors.success, 1.2) : Colors.success
                    border.color: Colors.success; border.width: 2

                    QText {
                        text: "✓"
                        font.pixelSize: 16
                        anchors.centerIn: parent
                    }

                    MouseArea {
                        id: connectBtnMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            if (!wifiActionPopup.currentModel) return;

                            var ssid = wifiActionPopup.currentModel.ssid;
                            var pass = passwordField.text;

                          //  console.log("🔌 Connecting to:", ssid);

                            dsNetwork.wifiSetting.ssid = ssid;
                            dsNetwork.wifiSetting.password = pass;
                            dsNetwork.wifiSetting.timestamp = new Date().getTime();

                            dsNetwork.emit_wifiSetting();

                            wifiActionPopup.hidePopup();

                            parentModel.isFetchingWifi = true;
                        }
                    }
                }

                Rectangle {
                    width: 45; height: 40; radius: 10
                    color: closeBtnMouseArea.containsMouse ? Colors.danger : "transparent"
                    border.color: Colors.danger
                    border.width: 2

                    QText {
                        text: "✕"
                        font.pixelSize: 22
                        color: closeBtnMouseArea.containsMouse ? Colors.white : Colors.danger
                        anchors.centerIn: parent
                    }

                    MouseArea {
                        id: closeBtnMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: wifiActionPopup.hidePopup()
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: Colors.theme.mute
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 8
                visible: wifiActionPopup.currentModel && wifiActionPopup.currentModel.security !== "None"

                QText {
                    text: "Password (" + (wifiActionPopup.currentModel ? wifiActionPopup.currentModel.security : "") + "):"
                    font.pixelSize: 14
                    color: Colors.light
                }

                TextField {
                    id: passwordField
                    Layout.fillWidth: true
                    echoMode: TextInput.Password
                    placeholderText: "Enter network password"
                    font.pixelSize: 14
                    color: Colors.white
                    selectByMouse: true

                    background: Rectangle {
                        radius: 8
                        color: Colors.theme.action
                        border.color: passwordField.activeFocus ? Colors.theme.primary : Colors.theme.mute
                        border.width: passwordField.activeFocus ? 2 : 1
                    }
                }
            }
        }

        function calculateAndShow() {
            var card = parentModel.currentCard;
            if (!card) return;
            wifiActionPopup.x = (parentModel.width - wifiActionPopup.width) / 2
            wifiActionPopup.y = 50
            wifiActionPopup.opacity = 1
            wifiActionPopup.visible = true
            if(passwordField.visible) passwordField.forceActiveFocus()
        }

        function hidePopup() {
            wifiActionPopup.opacity = 0
            wifiActionPopup.visible = false
            parentModel.currentCard = null
            wifiActionPopup.currentModel = null
            passwordField.text = ""
        }

        Behavior on opacity { NumberAnimation { duration: 200 } }
        Behavior on x { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }
        Behavior on y { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }
    }

}
