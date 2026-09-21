import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import CustomTerminal 1.0

// ========== STEP 3: TERMINAL ==========
Item {
    property string terminalOutput: ""
    property string currentDir: "/home/user"
    property bool sudoMode: false

    visible: showHiddenStep

    function executeCommand(cmd) {
        terminalOutput += "\n$ " + cmd + "\n"
        var parts = cmd.trim().split(" ")
        var command = parts[0].toLowerCase()

        if (cmd.startsWith("sudo ")) {
            terminalOutput += "[sudo] password for user: \n"
            var actualCmd = cmd.substring(5)
            terminalOutput += "Sorry, user is not in the sudoers file. This incident will be reported.\n"
            return
        }

        if (command === "cd") {
            var path = parts[1] || ""
            if (path === "" || path === "~") {
                currentDir = "/home/user"
            } else if (path === "..") {
                var idx = currentDir.lastIndexOf("/")
                if (idx > 0) currentDir = currentDir.substring(0, idx)
                else currentDir = "/"
            } else if (path.startsWith("/")) {
                currentDir = path
            } else {
                currentDir = currentDir + "/" + path
            }
            terminalOutput += currentDir + "\n"
        }
        else if (command === "pwd") {
            terminalOutput += currentDir + "\n"
        }
        else if (command === "ls") {
            terminalOutput += "Desktop  Documents  Downloads  Pictures  Videos\n"
        }
        else if (command === "whoami") {
            terminalOutput += "user\n"
        }
        else if (command === "date") {
            terminalOutput += new Date().toString() + "\n"
        }
        else if (command === "echo") {
            var text = parts.slice(1).join(" ")
            terminalOutput += text + "\n"
        }
        else if (command === "clear") {
            terminalOutput = ""
        }
        else if (command === "ip" && parts[1] === "a") {
            terminalOutput += "1: lo: <LOOPBACK,UP,LOWER_UP> mtu 65536\n    inet 127.0.0.1/8\n"
            terminalOutput += "2: eth0: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500\n    inet 192.168.1.100/24\n"
        }
        else {
            terminalOutput += "Command not found: " + cmd + "\n"
        }
    }


    onVisibleChanged: {
        if (visible && !terminalStarted) {
            term.startShell()
            terminalStarted = true
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 8

        Rectangle {
            Layout.fillWidth: true
            height: 30
            color: darkMode ? "#1e1e1e" : "#f0f0f0"
            radius: 6
            border.color: currentPalette.inputBorder
            border.width: 1

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 12
                spacing: 16

                Text {
                    text: "Terminal • " + currentDir
                    color: currentPalette.textPrimary
                    font.family: "Monospace"
                    font.pixelSize: 12
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: sudoMode ? "🔒 sudo" : "⚡"
                    color: sudoMode ? "orange" : "green"
                    font.pixelSize: 14
                }
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            TextArea {
                implicitWidth: 300
                id: terminalOutputArea
                text: "Welcome to hidden terminal. Type 'help' for available commands.\n" + terminalOutput
                color: currentPalette.textPrimary
                font.family: "Monospace"
                font.pixelSize: 14
                readOnly: true
                selectByMouse: true
                selectByKeyboard: true
                persistentSelection: true
                wrapMode: TextEdit.Wrap
                background: Rectangle {
                    color: darkMode ? "#0a0a0a" : "#fafafa"
                    border.color: currentPalette.inputBorder
                    border.width: 1
                    radius: 8
                }

                onTextChanged: cursorPosition = text.length
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Text {
                text: "$"
                font.family: "Monospace"
                font.pixelSize: 18
                font.bold: true
                color: currentPalette.textAccent
            }

            TextField {
                id: commandInput
                Layout.fillWidth: true
                implicitHeight: 40
                placeholderText: "Enter command..."
                color: currentPalette.textPrimary
                font.family: "Monospace"
                font.pixelSize: 14
                background: Rectangle {
                    radius: 8
                    color: currentPalette.inputBackground
                    border.color: commandInput.activeFocus ? currentPalette.inputBorderFocus : currentPalette.inputBorder
                    border.width: commandInput.activeFocus ? 2 : 1
                }

                Keys.onReturnPressed: {
                    var cmd = commandInput.text.trim()
                    if (cmd.length > 0) {
                        term.writeCommand(cmd)
                        commandInput.clear()
                    }
                }
            }
        }
        TerminalProcess {
            id: term
            onOutputChanged: {
                terminalOutputArea.text = output;
            }
        }
    }
}
