import QtGraphicalEffects 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    visible: true
    width: 1024
    height: 768
    color: "transparent"

    property bool terminalStarted: false
    property string hiddenTerminalPassword: "admin"
    property bool passwordError: false
    property bool passwordVisible: false

    // Theme property
    property bool darkMode: false

    // Light palette
    property var lightPalette: ({
                                    backgroundStart: "#e8ecf0",
                                    backgroundEnd: "#d4dce5",
                                    cardBackground: "#ffffff",
                                    headerGradientStart: "#4A90E2",
                                    headerGradientEnd: "#357ABD",
                                    textPrimary: "#1a2332",
                                    textSecondary: "#6b7785",
                                    textAccent: "#2c3e50",
                                    textMuted: "#95a5a6",
                                    inputBackground: "#fafbfc",
                                    inputHover: "#f4f8fc",
                                    inputPressed: "#eaf2f8",
                                    inputBorder: "#dce3e9",
                                    inputBorderFocus: "#5FA3E8",
                                    separatorStart: "transparent",
                                    separatorMiddle: "#e1e8ed",
                                    shadowLight: "#20000000",
                                    shadowDark: "#30000000",
                                    stepInactive: "#d0d4d9"
                                })

    // Dark palette
    property var darkPalette: ({
                                   backgroundStart: "#121212",
                                   backgroundEnd: "#1e1e1e",
                                   cardBackground: "#2d2d2d",
                                   headerGradientStart: "#2c3e50",
                                   headerGradientEnd: "#1a2632",
                                   textPrimary: "#ffffff",
                                   textSecondary: "#b0b0b0",
                                   textAccent: "#e0e0e0",
                                   textMuted: "#808080",
                                   inputBackground: "#3d3d3d",
                                   inputHover: "#4d4d4d",
                                   inputPressed: "#5d5d5d",
                                   inputBorder: "#555555",
                                   inputBorderFocus: "#5FA3E8",
                                   separatorStart: "transparent",
                                   separatorMiddle: "#404040",
                                   shadowLight: "#40ffffff",
                                   shadowDark: "#60ffffff",
                                   stepInactive: "#3a3a3c"
                               })

    // Active palette
    property var currentPalette: darkMode ? darkPalette : lightPalette

    // Step management
    property int currentStep: 0
    property bool showHiddenStep: false
    property int stepCount: showHiddenStep ? 6 : 5

    // Step info (دو استپ جدید اضافه شد)
    property var stepInfo: {
        var info = [
                    { title: "Date and Time Settings", icon: "🕒", subtitle: "Configure system date, time and locale" },
                    { title: "General Settings",       icon: "⚙",  subtitle: "Provide extra details for setup" },
                    { title: "Test Settings",          icon: "⚗️", subtitle: "Run diagnostic tests and validations" },
                    { title: "Network Settings",       icon: "🛰️", subtitle: "Configure network interfaces" },
                    { title: "System Info",            icon: "📊", subtitle: "View system hardware & OS details" }
                ];
        if (showHiddenStep) {
            info.push({ title: "Terminal", icon: "🖥️", subtitle: "Execute commands" });
        }
        return info;
    }

    function goToNext() {
        if (currentStep < stepCount - 1) {
            currentStep++
        } else {
            if (infoStep.ramTotalMB < infoStep.min_ram) {
                lowRamPopup.open()
                return
            }
            usbConfirmPopup.open()
        }
    }

    function goToPrevious() {
        if (currentStep > 0) {
            currentStep--
        }
    }

    function skipStep() {
        if (currentStep < stepCount - 1) {
            currentStep++
        } else {
           // console.log("Skip on last step")
        }
    }

    Item {
        anchors.fill: parent
        focus: true

        Keys.onPressed: (event) => {
                            if (event.modifiers & Qt.ControlModifier &&
                                event.modifiers & Qt.AltModifier &&
                                event.modifiers & Qt.ShiftModifier) {
                                if (!showHiddenStep) {
                                    passwordPopup.open();
                                    passwordField.text = "";
                                    passwordError = false;
                                }
                                event.accepted = true;
                            }
                        }

        Rectangle {
            anchors.fill: parent
            gradient: Gradient {
                GradientStop { position: 0.0; color: currentPalette.backgroundStart }
                GradientStop { position: 1.0; color: currentPalette.backgroundEnd }
            }

            ColumnLayout {
                anchors.centerIn: parent
                width: parent.width * 0.75
                spacing: 20

                // ========== STEP INDICATOR (اکنون ۴ یا ۵ مرحله) ==========
                RowLayout {
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 0

                    // Step 1: Date & Time
                    ColumnLayout {
                        spacing: 8
                        Layout.alignment: Qt.AlignVCenter
                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 44; height: 44; radius: 22
                            color: {
                                if (currentStep > 0) return currentPalette.headerGradientStart
                                else if (currentStep === 0) return currentPalette.headerGradientStart
                                else return currentPalette.stepInactive
                            }
                            Text {
                                anchors.centerIn: parent
                                text: "1"
                                color: "white"
                                font.pixelSize: 16; font.bold: currentStep === 0
                            }
                            MouseArea { anchors.fill: parent; onClicked: currentStep = 0 }
                        }
                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: "Date & Time"
                            color: currentStep === 0 ? currentPalette.textAccent : currentPalette.textMuted
                            font.pixelSize: 13; font.bold: currentStep === 0
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true; Layout.preferredHeight: 2
                        Layout.alignment: Qt.AlignVCenter
                        color: currentStep >= 1 ? currentPalette.headerGradientStart : currentPalette.separatorMiddle
                    }

                    // Step 2: General
                    ColumnLayout {
                        spacing: 8
                        Layout.alignment: Qt.AlignVCenter
                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 44; height: 44; radius: 22
                            color: {
                                if (currentStep > 1) return currentPalette.headerGradientStart
                                else if (currentStep === 1) return currentPalette.headerGradientStart
                                else return currentPalette.stepInactive
                            }
                            Text {
                                anchors.centerIn: parent
                                text: "2"
                                color: "white"
                                font.pixelSize: 16; font.bold: currentStep === 1
                            }
                            MouseArea { anchors.fill: parent; onClicked: currentStep = 1 }
                        }
                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: "General"
                            color: currentStep === 1 ? currentPalette.textAccent : currentPalette.textMuted
                            font.pixelSize: 13; font.bold: currentStep === 1
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true; Layout.preferredHeight: 2
                        Layout.alignment: Qt.AlignVCenter
                        color: currentStep >= 2 ? currentPalette.headerGradientStart : currentPalette.separatorMiddle
                    }

                    // Step 3: Test
                    ColumnLayout {
                        spacing: 8
                        Layout.alignment: Qt.AlignVCenter
                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 44; height: 44; radius: 22
                            color: {
                                if (currentStep > 2) return currentPalette.headerGradientStart
                                else if (currentStep === 2) return currentPalette.headerGradientStart
                                else return currentPalette.stepInactive
                            }
                            Text {
                                anchors.centerIn: parent
                                text: "3"
                                color: "white"
                                font.pixelSize: 16; font.bold: currentStep === 2
                            }
                            MouseArea { anchors.fill: parent; onClicked: currentStep = 2 }
                        }
                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: "Test"
                            color: currentStep === 2 ? currentPalette.textAccent : currentPalette.textMuted
                            font.pixelSize: 13; font.bold: currentStep === 2
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true; Layout.preferredHeight: 2
                        Layout.alignment: Qt.AlignVCenter
                        color: currentStep >= 3 ? currentPalette.headerGradientStart : currentPalette.separatorMiddle
                    }

                    // Step 4: Network
                    ColumnLayout {
                        spacing: 8
                        Layout.alignment: Qt.AlignVCenter
                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 44; height: 44; radius: 22
                            color: {
                                if (currentStep > 3) return currentPalette.headerGradientStart
                                else if (currentStep === 3) return currentPalette.headerGradientStart
                                else return currentPalette.stepInactive
                            }
                            Text {
                                anchors.centerIn: parent
                                text: "4"
                                color: "white"
                                font.pixelSize: 16; font.bold: currentStep === 3
                            }
                            MouseArea { anchors.fill: parent; onClicked: currentStep = 3 }
                        }
                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: "Network"
                            color: currentStep === 3 ? currentPalette.textAccent : currentPalette.textMuted
                            font.pixelSize: 13; font.bold: currentStep === 3
                        }
                    }

                    // جداکننده همیشگی بین Network و Info (بدون شرط)
                    Rectangle {
                        Layout.fillWidth: true; Layout.preferredHeight: 2
                        Layout.alignment: Qt.AlignVCenter
                        color: currentStep >= 4 ? currentPalette.headerGradientStart : currentPalette.separatorMiddle
                    }

                    // Step 5: Info (همیشه نمایش داده می‌شود)
                    ColumnLayout {
                        spacing: 8
                        Layout.alignment: Qt.AlignVCenter
                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 44; height: 44; radius: 22
                            color: {
                                if (currentStep > 4) return currentPalette.headerGradientStart
                                else if (currentStep === 4) return currentPalette.headerGradientStart
                                else return currentPalette.stepInactive
                            }
                            Text {
                                anchors.centerIn: parent
                                text: "5"
                                color: "white"
                                font.pixelSize: 16; font.bold: currentStep === 4
                            }
                            MouseArea { anchors.fill: parent; onClicked: currentStep = 4 }
                        }
                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: "Info"
                            color: currentStep === 4 ? currentPalette.textAccent : currentPalette.textMuted
                            font.pixelSize: 13; font.bold: currentStep === 4
                        }
                    }

                    // جداکننده مخصوص ترمینال (فقط در صورت فعال بودن مخفی)
                    Rectangle {
                        Layout.fillWidth: true; Layout.preferredHeight: 2
                        Layout.alignment: Qt.AlignVCenter
                        visible: showHiddenStep
                        color: currentStep >= 5 ? currentPalette.headerGradientStart : currentPalette.separatorMiddle
                    }

                    // Step 6: Terminal (فقط در صورت فعال بودن)
                    ColumnLayout {
                        spacing: 8
                        Layout.alignment: Qt.AlignVCenter
                        visible: showHiddenStep
                        Rectangle {
                            Layout.alignment: Qt.AlignHCenter
                            width: 44; height: 44; radius: 22
                            color: {
                                if (currentStep > 5) return currentPalette.headerGradientStart
                                else if (currentStep === 5) return currentPalette.headerGradientStart
                                else return currentPalette.stepInactive
                            }
                            Text {
                                anchors.centerIn: parent
                                text: "6"
                                color: "white"
                                font.pixelSize: 16; font.bold: currentStep === 5
                            }
                            MouseArea { anchors.fill: parent; onClicked: currentStep = 5 }
                        }
                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: "Terminal"
                            color: currentStep === 5 ? currentPalette.textAccent : currentPalette.textMuted
                            font.pixelSize: 13; font.bold: currentStep === 5
                        }
                    }
                }

                // ========== HEADER CARD (بدون تغییر) ==========
                Rectangle {
                    Layout.fillWidth: true; height: 90; radius: 20
                    color: currentPalette.cardBackground
                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0; verticalOffset: 4; radius: 20; samples: 41
                        color: currentPalette.shadowLight; transparentBorder: true
                    }

                    Rectangle {
                        anchors.fill: parent; radius: 20
                        gradient: Gradient {
                            GradientStop { position: 0.0; color: currentPalette.headerGradientStart }
                            GradientStop { position: 1.0; color: currentPalette.headerGradientEnd }
                        }
                        opacity: 0.05
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 32; anchors.rightMargin: 32
                        spacing: 20

                        Rectangle {
                            width: 56; height: 56; radius: 16
                            gradient: Gradient {
                                GradientStop { position: 0.0; color: currentPalette.headerGradientStart }
                                GradientStop { position: 1.0; color: currentPalette.headerGradientEnd }
                            }
                            layer.enabled: true
                            layer.effect: DropShadow {
                                horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                                color: currentPalette.shadowDark; transparentBorder: true
                            }
                            Text {
                                anchors.centerIn: parent
                                anchors.verticalCenterOffset: currentStep === 0 || currentStep === 3 ? 6 : 0
                                text: stepInfo[currentStep].icon
                                font.pixelSize: 40
                                color: "white"
                            }
                        }

                        ColumnLayout {
                            spacing: 2
                            Text {
                                text: stepInfo[currentStep].title
                                font.pixelSize: 26; font.weight: Font.Bold
                                color: currentPalette.textPrimary
                            }
                            Text {
                                text: stepInfo[currentStep].subtitle
                                font.pixelSize: 13
                                color: currentPalette.textSecondary
                            }
                        }

                        Item { Layout.fillWidth: true }

                        Button {
                            id: themeButton
                            width: 120; height: 56;
                            background: Rectangle {
                                radius: 10; color: currentPalette.cardBackground
                                border.color: currentPalette.inputBorder; border.width: 1
                                layer.enabled: true
                                layer.effect: DropShadow {
                                    horizontalOffset: 0; verticalOffset: 2; radius: 8; samples: 17
                                    color: currentPalette.shadowLight; transparentBorder: true
                                }
                            }
                            contentItem: Text {
                                text: darkMode ? "☾" : "☀"
                                font.pixelSize: 24
                                color: currentPalette.textPrimary
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                            onClicked: darkMode = !darkMode
                        }
                    }
                }

                // ========== CONTENT CARD (حاوی ۵ استپ) ==========
                Rectangle {
                    Layout.fillWidth: true; Layout.preferredHeight: 500; radius: 24
                    color: currentPalette.cardBackground
                    layer.enabled: true
                    layer.effect: DropShadow {
                        horizontalOffset: 0; verticalOffset: 6; radius: 24; samples: 49
                        color: currentPalette.shadowLight; transparentBorder: true
                    }

                    StackLayout {
                        anchors.fill: parent; anchors.margins: 32
                        currentIndex: currentStep

                        DateTimeStep { }
                        GeneralStep { }
                        TestStep { }
                        NetworkStep { }
                        InfoStep {  id: infoStep }
                        TerminalStep { }
                    }
                }

                // ========== دکمه‌های ناوبری (بدون تغییر) ==========
                RowLayout {
                    Layout.fillWidth: true; Layout.alignment: Qt.AlignRight
                    spacing: 16

                    Button {
                        text: "Back"
                        visible: currentStep > 0
                        onClicked: goToPrevious()
                        background: Rectangle {
                            implicitWidth: 80; implicitHeight: 44; radius: 22
                            color: parent.pressed ? currentPalette.inputPressed : (parent.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                            border.color: currentPalette.inputBorder; border.width: 1
                        }
                        contentItem: Text {
                            text: parent.text; color: currentPalette.textPrimary
                            font.pixelSize: 15; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        }
                    }

                    Button {
                        text: "Skip"
                        onClicked: skipStep()
                        background: Rectangle {
                            implicitWidth: 80; implicitHeight: 44; radius: 22
                            color: parent.pressed ? currentPalette.inputPressed : (parent.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                            border.color: currentPalette.inputBorder; border.width: 1
                        }
                        contentItem: Text {
                            text: parent.text; color: currentPalette.textPrimary
                            font.pixelSize: 15; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        }
                    }

                    Button {
                        id: finishButton
                        text: currentStep === stepCount-1 ? "Finish" : "Next"
                        onClicked: goToNext()
                        background: Rectangle {
                            implicitWidth: 100; implicitHeight: 44; radius: 22
                            color: currentPalette.headerGradientStart
                            opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)
                        }
                        contentItem: Text {
                            text: parent.text; color: "white"
                            font.pixelSize: 15; font.bold: true
                            horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        }
                    }
                }
            }
        }

        // ========== پاپ‌آپ رمز (بدون تغییر) ==========
        Popup {
            id: passwordPopup
            modal: true; focus: true
            closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
            x: (parent.width - width)/2; y: (parent.height - height)/2
            width: 400; height: 250

            background: Rectangle {
                color: currentPalette.cardBackground; radius: 10
                border.color: currentPalette.inputBorder; border.width: 1
                layer.enabled: true
                layer.effect: DropShadow {
                    horizontalOffset: 0; verticalOffset: 4; radius: 12; samples: 25
                    color: currentPalette.shadowDark; transparentBorder: true
                }
            }

            onOpened: {
                passwordField.forceActiveFocus()
                passwordField.text = ""
                passwordError = false
            }

            ColumnLayout {
                anchors.fill: parent; anchors.margins: 20; spacing: 15

                Text { text: "🔐 Authentication Required"; font.pixelSize: 18; font.bold: true; color: currentPalette.textPrimary }
                Text { text: "Enter password to access hidden terminal:"; color: currentPalette.textSecondary; wrapMode: Text.WordWrap }

                RowLayout {
                    Layout.fillWidth: true; spacing: 8
                    TextField {
                        id: passwordField
                        Layout.fillWidth: true; implicitHeight: 40
                        echoMode: passwordVisible ? TextInput.Normal : TextInput.Password
                        color: currentPalette.textPrimary; font.pixelSize: 14
                        background: Rectangle {
                            radius: 8; color: currentPalette.inputBackground
                            border.color: passwordField.activeFocus ? currentPalette.inputBorderFocus : currentPalette.inputBorder
                            border.width: passwordField.activeFocus ? 2 : 1
                        }
                        onTextChanged: passwordError = false
                    }
                    Button {
                        id: togglePasswordBtn
                        implicitWidth: 40; implicitHeight: 40; flat: true
                        background: Rectangle {
                            radius: 8; color: parent.pressed ? currentPalette.inputPressed : (parent.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                            border.color: currentPalette.inputBorder; border.width: 1
                        }
                        contentItem: Text {
                            text: passwordVisible ? "🔓" : "🔒"
                            font.pixelSize: 18; color: currentPalette.textPrimary
                            horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        }
                        onClicked: passwordVisible = !passwordVisible
                    }
                }

                Text { text: "Incorrect password!"; color: "red"; visible: passwordError; font.pixelSize: 12 }
                Item { Layout.fillHeight: true }

                RowLayout {
                    Layout.alignment: Qt.AlignRight; spacing: 10
                    Button {
                        text: "Cancel"; implicitWidth: 80; implicitHeight: 36
                        onClicked: passwordPopup.close()
                        background: Rectangle {
                            radius: 18; color: parent.pressed ? currentPalette.inputPressed : (parent.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                            border.color: currentPalette.inputBorder; border.width: 1
                        }
                        contentItem: Text { text: parent.text; color: currentPalette.textPrimary; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                    }
                    Button {
                        text: "OK"; implicitWidth: 80; implicitHeight: 36
                        onClicked: {
                            if (passwordField.text === hiddenTerminalPassword) {
                                showHiddenStep = true;
                                stepCount = 6;
                                currentStep = 5;
                                passwordPopup.close();
                            } else {
                                passwordError = true;
                            }
                        }
                        background: Rectangle {
                            radius: 18; color: currentPalette.headerGradientStart
                            opacity: parent.pressed ? 0.8 : (parent.hovered ? 0.9 : 1.0)
                        }
                        contentItem: Text { text: parent.text; color: "white"; font.bold: true; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                    }
                }
            }
        }

        // ========== USB CONFIRMATION POPUP ==========
        Popup {
            id: usbConfirmPopup
            modal: true
            focus: true
            closePolicy: Popup.CloseOnEscape
            width: 420
            height: 220
            anchors.centerIn: parent

            background: Rectangle {
                color: currentPalette.cardBackground
                radius: 14
                border.color: currentPalette.inputBorder
                border.width: 1
                layer.enabled: true
                layer.effect: DropShadow {
                    horizontalOffset: 0
                    verticalOffset: 6
                    radius: 18
                    samples: 37
                    color: currentPalette.shadowDark
                    transparentBorder: true
                }
            }

            contentItem: ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 18

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12
                    Text {
                        text: "⚠️"
                        font.pixelSize: 28
                        color: "#e67e22"
                    }
                    ColumnLayout {
                        spacing: 4
                        Text {
                            text: "Confirm USB Disconnection"
                            font.pixelSize: 17
                            font.bold: true
                            color: currentPalette.textPrimary
                        }
                        Text {
                            text: "Please ensure all USB devices are disconnected\nbefore proceeding to the final setup."
                            font.pixelSize: 13
                            color: currentPalette.textSecondary
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }
                    }
                }

                Item { Layout.fillHeight: true }

                RowLayout {
                    Layout.alignment: Qt.AlignRight
                    spacing: 12

                    Rectangle {
                        width: 100
                        height: 38
                        radius: 10
                        color: cancelUsbMa.pressed
                               ? currentPalette.inputPressed
                               : cancelUsbMa.containsMouse
                                 ? currentPalette.inputHover
                                 : currentPalette.inputBackground
                        border.color: currentPalette.inputBorder
                        border.width: 1
                        Behavior on color { ColorAnimation { duration: 120 } }

                        Text {
                            anchors.centerIn: parent
                            text: "Cancel"
                            font.pixelSize: 13
                            color: currentPalette.textPrimary
                        }
                        MouseArea {
                            id: cancelUsbMa
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: usbConfirmPopup.close()
                        }
                    }

                    Rectangle {
                        width: 140
                        height: 38
                        radius: 10
                        gradient: Gradient {
                            GradientStop { position: 0.0; color: "#e67e22" }
                            GradientStop { position: 1.0; color: "#d35400" }
                        }
                        opacity: confirmUsbMa.pressed ? 0.8 : (confirmUsbMa.containsMouse ? 0.9 : 1.0)
                        Behavior on opacity { NumberAnimation { duration: 120 } }

                        layer.enabled: true
                        layer.effect: DropShadow {
                            horizontalOffset: 0
                            verticalOffset: 2
                            radius: 8
                            samples: 17
                            color: "#40e67e22"
                            transparentBorder: true
                        }

                        Text {
                            anchors.centerIn: parent
                            text: "Yes, USB is out"
                            font.pixelSize: 13
                            font.bold: true
                            color: "white"
                        }
                        MouseArea {
                            id: confirmUsbMa
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                usbConfirmPopup.close()
                                loadingPopup.open()
                                finishButton.enabled = false
                                terminalProcess.finish()
                            }
                        }
                    }
                }
            }
        }


        // ========== LOADING POPUP ==========
        Popup {
            id: loadingPopup
            modal: true
            focus: true
            closePolicy: Popup.NoAutoClose
            width: 300
            height: 160
            anchors.centerIn: parent

            background: Rectangle {
                color: currentPalette.cardBackground
                radius: 20
                border.color: currentPalette.inputBorder
                border.width: 1
                layer.enabled: true
                layer.effect: DropShadow {
                    horizontalOffset: 0; verticalOffset: 8; radius: 20; samples: 41
                    color: currentPalette.shadowDark
                    transparentBorder: true
                }
            }

            contentItem: ColumnLayout {
                spacing: 20
                anchors.centerIn: parent

                BusyIndicator {
                    id: busyIndicator
                    running: true
                    Layout.alignment: Qt.AlignHCenter
                }

                Text {
                    text: "Applying settings, please wait..."
                    font.pixelSize: 14
                    color: currentPalette.textPrimary
                    Layout.alignment: Qt.AlignHCenter
                }
            }
        }

        // ========== LOW RAM POPUP ==========
        Popup {
            id: lowRamPopup
            modal: true
            focus: true
            closePolicy: Popup.CloseOnEscape
            width: 420
            height: 220
            anchors.centerIn: parent

            background: Rectangle {
                color: currentPalette.cardBackground
                radius: 14
                border.color: currentPalette.inputBorder
                border.width: 1
                layer.enabled: true
                layer.effect: DropShadow {
                    horizontalOffset: 0
                    verticalOffset: 6
                    radius: 18
                    samples: 37
                    color: currentPalette.shadowDark
                    transparentBorder: true
                }
            }

            contentItem: ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 18

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12
                    Text {
                        text: "⚠️"
                        font.pixelSize: 28
                        color: "#e67e22"
                    }
                    ColumnLayout {
                        spacing: 4
                        Text {
                            text: "Insufficient RAM"
                            font.pixelSize: 17
                            font.bold: true
                            color: currentPalette.textPrimary
                        }
                        Text {
                            text: "Your system requires at least 2GB of RAM to proceed."
                            font.pixelSize: 13
                            color: currentPalette.textSecondary
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }
                    }
                }

                Item { Layout.fillHeight: true }

                RowLayout {
                    Layout.alignment: Qt.AlignRight
                    spacing: 12

                    Rectangle {
                        width: 100
                        height: 38
                        radius: 10
                        color: cancelLowRamPopup.pressed
                               ? currentPalette.inputPressed
                               : cancelLowRamPopup.containsMouse
                                 ? currentPalette.inputHover
                                 : currentPalette.inputBackground
                        border.color: currentPalette.inputBorder
                        border.width: 1
                        Behavior on color { ColorAnimation { duration: 120 } }

                        Text {
                            anchors.centerIn: parent
                            text: "Ok"
                            font.pixelSize: 13
                            color: currentPalette.textPrimary
                        }
                        MouseArea {
                            id: cancelLowRamPopup
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: lowRamPopup.close()
                        }
                    }
                }
            }
        }


    }

    Connections {
        target: terminalProcess
        function onSetupFinished(success) {
            loadingPopup.close();
            finishButton.enabled = true;
            if (!success) {
             //   console.log("Setup failed, please check terminal output.");
            }
        }
    }


}
