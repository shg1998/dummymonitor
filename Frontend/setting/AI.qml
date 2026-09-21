pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQml.Models 2.1
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/pages/layout"
import "qrc:/qml/style"

QtObject {
    id: aiSetting
    objectName: "AiSetting"
    property string name: "Ai"
    property string icon: "patient-management"
    property var tabs: ["Chat"]
    property int count: tabs.length
    property bool menuState: QDeviceProperty.menuOpened
    property var buttons
    property var model

    property var chatAI

    chatAI: ObjectModel {
        Rectangle {
            id: root
            width: 800
            height: 600
            color: "#f5f5f5"

            // API Configuration
          // readonly property string apiUrl: "https://arvancloudai.ir/gateway/models/GPT-5/2_eh6MegAgR42M-64-LCeW_gp9ODg7s0Ut1maB4AdQ5GTxsEjRg2GOhHnBRD5ZsxPcrJaejFz97JMtZ8uFdcHuoj9_QUlANCX3ofZr_Lj2Qg4lkWkWkEz5KOBr6q1PlZp-JDfMFGzqJutvHw_0uRLuj3aaHN33maFVTWPG4xzVL3KYkbmX2_44kilbMZ3nlPMMh7YeFg2beZy42dcjMQoJwJ2QzT8xqPDV5x3w0unhg/v1/chat/completions"
            readonly property string apiUrl:"https://arvancloudai.ir/gateway/models/Qwen3-30B-A3B/lqUdIUW7O9z5sQ-1-6DP7XlzTB2NHW-uIibwTg0ygdLMulb7aMQ2xWFhv8nbjnc8y-z7-ms1Z8FIO2GEi2ir6op-GMu3ElNsw2-60G5iniPZRCYZaZPeqjbI-54M_PSUOzowlEWZfbX-YvjW5CoTAzktqMGvlc69FP49wepkZecJIq_4AKtw-dR4y3E48AfUiz8VrafFY0gFagiGERWWRb7O5KF68GItn3HXxJLFO2ySZyV0-QjDhfXmUJcHIcOS/v1/chat/completions"
            readonly property string apiKey: "84e4e2b2-807b-56c2-979d-a39c8303b85c"
            readonly property string model: "Qwen3-30B-A3B-ublbv"//"GPT-5-m2d1z"

            property bool isLoading: false
            property var messages: []

            Component.onCompleted: {
                messages = [
                    {
                        role: "assistant",
                        content: "سلام! من دستیار هوش مصنوعی شما هستم. چطور می‌تونم کمکتون کنم؟",
                        timestamp: new Date()
                    }
                ]
            }

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 15

                // Input Area
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 80
                    color: "white"
                    radius: 10
                    border.color: "#bdc3c7"
                    border.width: 1

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 15
                        spacing: 10

                        TextArea {
                            id: messageInput
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            placeholderText: "پیام خود را بنویسید..."
                            font.pixelSize: 14
                           // wrapMode: TextArea.Wrap
                            enabled: !root.isLoading

                            background: Rectangle {
                                color: "transparent"
                            }

                            Keys.onReturnPressed: {
                                if (!(event.modifiers & Qt.ShiftModifier)) {
                                    event.accepted = true
                                    sendButton.clicked()
                                }
                            }
                        }

                        Button {
                            id: sendButton
                            Layout.preferredWidth: 50
                            Layout.preferredHeight: 50
                            enabled: messageInput.text.trim().length > 0 && !root.isLoading

                            background: Rectangle {
                                radius: 25
                                color: sendButton.enabled ? "#3498db" : "#bdc3c7"

                                Behavior on color {
                                    ColorAnimation { duration: 200 }
                                }
                            }

                            contentItem: Text {
                                text: "➤"
                                color: "white"
                                font.pixelSize: 20
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }

                            onClicked: {
                                var userMessage = messageInput.text.trim()
                                if (userMessage.length === 0) return

                                // Add user message
                                var newMsg = {
                                    role: "user",
                                    content: userMessage,
                                    timestamp: new Date()
                                }

                                var tempMessages = root.messages.slice()
                                tempMessages.push(newMsg)
                                root.messages = tempMessages

                             //   console.log("User message added! Total:", root.messages.length)

                                messageInput.text = ""
                                root.isLoading = true

                                // Build message history
                                var messageHistory = []
                                for (var i = 0; i < root.messages.length; i++) {
                                    messageHistory.push({
                                        role: root.messages[i].role,
                                        content: root.messages[i].content
                                    })
                                }

                                // API request
                                var xhr = new XMLHttpRequest()
                                xhr.open("POST", root.apiUrl)
                                xhr.setRequestHeader("Authorization", "Bearer " + root.apiKey)
                                xhr.setRequestHeader("Content-Type", "application/json")

                                xhr.onreadystatechange = function() {
                                    if (xhr.readyState === XMLHttpRequest.DONE) {
                                        root.isLoading = false

                                        if (xhr.status === 200) {
                                            try {
                                                var response = JSON.parse(xhr.responseText)
                                                var aiMessage = response.choices[0].message.content

                                                var aiMsg = {
                                                    role: "assistant",
                                                    content: aiMessage,
                                                    timestamp: new Date()
                                                }

                                                var temp = root.messages.slice()
                                                temp.push(aiMsg)
                                                root.messages = temp

                                             //   console.log("AI message added! Total:", root.messages.length)
                                            } catch (e) {
                                             //   console.log("Error:", e)
                                            }
                                        }
                                    }
                                }

                                xhr.send(JSON.stringify({
                                    model: root.model,
                                    messages: messageHistory,
                                    max_tokens: 3000,
                                    temperature: 0.7
                                }))
                            }
                        }
                    }
                }

                // Chat Area
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#ecf0f1"
                    radius: 10
                    border.color: "#bdc3c7"
                    border.width: 1

                    ListView {
                        id: chatListView
                        anchors.fill: parent
                        anchors.margins: 15
                        spacing: 12
                        clip: true

                        model: root.messages.length

                        delegate: Item {
                            width: chatListView.width
                            height: Math.max(bubble.height, 60)

                            property var msg: root.messages[index]

                            Rectangle {
                                id: bubble
                                width: Math.min(msgText.implicitWidth + 40, chatListView.width * 0.7)
                                height: msgText.implicitHeight + timeText.implicitHeight + 40
                                radius: 12
                                color: msg.role === "user" ? "#3498db" : "#ffffff"
                                border.color: msg.role === "user" ? "#2980b9" : "#bdc3c7"
                                border.width: 1

                                anchors.right: msg.role === "user" ? parent.right : undefined
                                anchors.left: msg.role === "assistant" ? parent.left : undefined

                                Column {
                                    anchors.fill: parent
                                    anchors.margins: 15
                                    spacing: 8

                                    Text {
                                        id: msgText
                                        width: bubble.width - 30
                                        text: msg.content
                                        color: msg.role === "user" ? "white" : "#2c3e50"
                                        font.pixelSize: 14
                                        wrapMode: Text.Wrap
                                    }

                                    Text {
                                        id: timeText
                                        text: Qt.formatTime(msg.timestamp, "hh:mm")
                                        color: msg.role === "user" ? "#ecf0f1" : "#95a5a6"
                                        font.pixelSize: 10
                                    }
                                }
                            }
                        }

                        onCountChanged: positionViewAtEnd()
                    }

                    // Loading indicator
                    Rectangle {
                        anchors.bottom: parent.bottom
                        anchors.left: parent.left
                        anchors.margins: 15
                        width: 60
                        height: 35
                        radius: 12
                        color: "white"
                        border.color: "#bdc3c7"
                        border.width: 1
                        visible: root.isLoading

                        Row {
                            anchors.centerIn: parent
                            spacing: 5

                            Repeater {
                                model: 3
                                Rectangle {
                                    width: 8
                                    height: 8
                                    radius: 4
                                    color: "#3498db"

                                    SequentialAnimation on opacity {
                                        running: root.isLoading
                                        loops: Animation.Infinite
                                        PauseAnimation { duration: index * 200 }
                                        NumberAnimation { to: 0.3; duration: 400 }
                                        NumberAnimation { to: 1.0; duration: 400 }
                                    }
                                }
                            }
                        }
                    }
                }


                // Header
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 60
                    color: "#2c3e50"
                    radius: 10

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 15
                        spacing: 15

                        Rectangle {
                            Layout.preferredWidth: 40
                            Layout.preferredHeight: 40
                            radius: 20
                            color: "#3498db"

                            Text {
                                anchors.centerIn: parent
                                text: "AI"
                                color: "white"
                                font.bold: true
                                font.pixelSize: 16
                            }
                        }

                        Text {
                            Layout.fillWidth: true
                            text: "گفتگو با هوش مصنوعی"
                            color: "white"
                            font.pixelSize: 18
                            font.bold: true
                        }

                        Rectangle {
                            Layout.preferredWidth: 12
                            Layout.preferredHeight: 12
                            radius: 6
                            color: root.isLoading ? "#f39c12" : "#2ecc71"

                            SequentialAnimation on opacity {
                                running: root.isLoading
                                loops: Animation.Infinite
                                NumberAnimation { to: 0.3; duration: 600 }
                                NumberAnimation { to: 1.0; duration: 600 }
                            }
                        }
                    }
                }

            }
        }
    }

    buttons: VisualItemModel {}

    model: VisualItemModel {
        // مستقیماً از chatAI استفاده می‌کنیم بدون TableModel
        Repeater {
            model: chatAI
        }
    }
}
