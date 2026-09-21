import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/qml/style/template" as Template

Item {
    id: rootFirewallItem
    width: parent.width
    height: Math.ceil(firewallModel.length / 2) * 180 + 60

    property var firewallRules: []

    property alias firewallModel: rootFirewallItem.firewallRules

    property bool isUpdatingFirewall: false

    Connections {
        target: dsNetwork

        function onNetworkResultChanged(value) {
            if (value && value.firewall) {
                rootFirewallItem.firewallRules = value.firewall.filter(s => s.service !== "Unknown");
            }
            rootFirewallItem.isUpdatingFirewall = false
        }
    }

    Item {
        id: loadingContainer
        anchors.centerIn: parent
        width: 200; height: 120
        visible: rootFirewallItem.isUpdatingFirewall
        z: 9999

        Rectangle {
            anchors.centerIn: parent
            width: rootFirewallItem.width
            height: rootFirewallItem.height
            color: "#80000000"
            MouseArea { anchors.fill: parent }
        }

        Column {
            anchors.centerIn: parent; spacing: 20
            Rectangle {
                width: 50; height: 50; radius: 25
                color: "transparent"; border.width: 3; border.color: Colors.theme.primary
                anchors.horizontalCenter: parent.horizontalCenter
                Rectangle { width: 3; height: 15; color: Colors.theme.primary; anchors.top: parent.top; anchors.topMargin: 3; anchors.horizontalCenter: parent.horizontalCenter }
                RotationAnimation on rotation { from: 0; to: 360; duration: 1000; loops: Animation.Infinite; running: rootFirewallItem.isUpdatingFirewall }
            }
            QText { text: qsTr("Applying Rules")+ mytrans.emptyString + "... "; font.pixelSize: 14; anchors.horizontalCenter: parent.horizontalCenter }
        }
    }

    GridLayout {
        anchors.fill: parent
        anchors.margins: 1
        columns: 2
        columnSpacing: 15
        rowSpacing: 15

        opacity: rootFirewallItem.isUpdatingFirewall ? 0.5 : 1.0
        Behavior on opacity { NumberAnimation { duration: 200 } }

        Repeater {
            model: rootFirewallItem.firewallRules

            Rectangle {
                id: firewallCard
                Layout.fillWidth: true
                Layout.preferredHeight: 200
                Layout.alignment: Qt.AlignTop
                radius: 20
                color: Colors.theme.foreground
                border.color: Colors.theme.primary
                border.width: 2

                property int myPort: parseInt(modelData.port)
                property bool myInbound: modelData.inbound
                property bool myOutbound: modelData.outbound

                function toggleRule(targetType, isChecked) {
                    rootFirewallItem.isUpdatingFirewall = true

                    var newInbound = (targetType === "INBOUND") ? isChecked : myInbound
                    var newOutbound = (targetType === "OUTBOUND") ? isChecked : myOutbound

                  //  console.log("📤 Emitting Firewall Change -> Port:", myPort, "In:", newInbound, "Out:", newOutbound)

                    dsNetwork.firewallSetting.port = myPort
                    dsNetwork.firewallSetting.isInbound = newInbound
                    dsNetwork.firewallSetting.isOutbound = newOutbound
                    dsNetwork.firewallSetting.timestamp = new Date().getTime()

                    dsNetwork.emit_firewallSetting()
                }

                ColumnLayout {
                    anchors.fill: parent; anchors.margins: 20; spacing: 15

                    RowLayout {
                        Layout.fillWidth: true; spacing: 15
                        Rectangle {
                            width: 50; height: 50; radius: 25; color: Colors.theme.primary
                            QText { anchors.centerIn: parent; text: modelData.port; font.pixelSize: 18 }
                        }
                        ColumnLayout {
                            spacing: 5; Layout.fillWidth: true
                            QText { text: qsTr("Port")+ mytrans.emptyString + " " + modelData.port; font.pixelSize: 18 }
                            QText { text: modelData.service; font.pixelSize: 12; color: Colors.light; opacity: 0.7 }
                        }
                    }

                    Rectangle { Layout.fillWidth: true; height: 1; color: Colors.theme.mute }

                    RowLayout {
                        Layout.fillWidth: true; spacing: 40;

                        ColumnLayout {
                            Layout.fillWidth: true; spacing: 10
                            QText { text: qsTr("Inbound")+ mytrans.emptyString; font.pixelSize: 14; color: Colors.light; Layout.alignment: Qt.AlignHCenter }

                            Template.Switch {
                                id: swInbound
                                Layout.alignment: Qt.AlignHCenter
                                checked: myInbound
                                checkedColor: Colors.success
                                switchColor: swInbound.checked ? Colors.success : Colors.danger
                                borderColor: swInbound.checked ? Colors.success : Colors.danger

                                onClicked: {
                                    firewallCard.toggleRule("INBOUND", checked)
                                }
                            }
                        }

                        Rectangle { width: 1; Layout.fillHeight: true; color: Colors.theme.mute }

                        ColumnLayout {
                            Layout.fillWidth: true; spacing: 10
                            QText { text: qsTr("Outbound")+ mytrans.emptyString; font.pixelSize: 14; color: Colors.light; Layout.alignment: Qt.AlignHCenter }

                            Template.Switch {
                                id: swOutbound
                                Layout.alignment: Qt.AlignHCenter
                                checked: myOutbound
                                checkedColor: Colors.success
                                switchColor: swOutbound.checked ? Colors.success : Colors.danger
                                borderColor: swOutbound.checked ? Colors.success : Colors.danger

                                onClicked: {
                                    firewallCard.toggleRule("OUTBOUND", checked)
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
