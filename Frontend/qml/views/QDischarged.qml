import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15

import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/setting"
import "qrc:/qml/layout"
import "qrc:/src/js/utilitis.js" as JSUtils
import "qrc:/qml/logic/patient/PatientSettingHelper.js" as PatientHelper




Rectangle {
    id: root
    visible: false
    width: 1024
    height: 768
    color: "#0C0C10"
    z: 1
    property QtObject setting//: PatientSetting



    Connections{
        target: dsPatient
        function onGetPatientSettingChanged(value){
            if(value.id <= 0 || value.status === Enumerations.PATIENT_STATTUS_DISCHARG){
                if(root.visible !== true)
                    root.showWithAnimation()
            }else{
                if(root.visible !== false)
                    root.hideWithAnimation()
            }
          //  console.log("root.visible: "+root.visible)
        }
        function onPatientSettingChanged(value){//init

            if(value.id <= 0){
                if(root.visible !== true)
                    root.showWithAnimation()
            }else{
                if(root.visible !== false)
                    root.hideWithAnimation()
            }
        }
    }

    // Animation properties
    property bool shouldHide: false

    // Transform for slide animation
    transform: Translate {
        id: slideTransform
        y: 0
    }

    // Animation for sliding up (hide)
    NumberAnimation {
        id: slideUpAnimation
        target: slideTransform
        property: "y"
        from: 0
        to: root.height
        duration: 500
        easing.type: Easing.InOutQuad

        onFinished: {
            root.visible = false
            // Don't reset position here - let showWithAnimation handle it
        }
    }

    // Animation for sliding down (show) - reverse animation
    NumberAnimation {
        id: slideDownAnimation
        target: slideTransform
        property: "y"
        from: root.height
        to: 0
        duration: 500
        easing.type: Easing.InOutQuad

        onStarted: {
            root.visible = true
        }
    }

    // Function to trigger hide animation
    function hideWithAnimation() {
        slideUpAnimation.start()
    }

    // Function to trigger show animation (reverse)
    function showWithAnimation() {
        // Set initial position before starting animation
        if (!root.visible) {
            slideTransform.y = root.height
        }
        slideDownAnimation.start()
    }

    // Add a MouseArea that covers the entire area to block touch events
    // This prevents touch events from propagating to underlying layers
    MouseArea {
        id: touchBlocker
        anchors.fill: parent
        hoverEnabled: true
        // Accept all mouse events to prevent propagation
        onPressed: mouse.accepted = true
        onReleased: mouse.accepted = true
        onClicked: {

            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            mouse.accepted = true
        }
        onDoubleClicked: mouse.accepted = true
        onWheel: wheel.accepted = true

        // This MouseArea will consume all touch events when this page is visible
        // No events will pass through to underlying layers
    }

    // Main content area
    Item {
        anchors.fill: parent

        // Central logo and status area
        Item {
            id: centralArea
            anchors.centerIn: parent
            width: 700
            height: 500

            // logo with glow effect
            Item {
                id: logoContainer
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                width: logoText.width
                height: logoText.height

                Text {
                    id: logoText
                    anchors.centerIn: parent
                    text: qsTr("SAADAT")+ mytrans.emptyString
                    font.family: "Segoe UI, Arial, sans-serif"
                    font.pixelSize: 128
                    font.weight: Font.Bold
                    color: "#ecf0f1"

                    // Subtle scale pulse
                    SequentialAnimation {
                        running: root.visible
                        loops: Animation.Infinite

                        PropertyAnimation {
                            target: logoText
                            property: "scale"
                            from: 1.0
                            to: 1.02
                            duration: 1500
                            easing.type: Easing.InOutSine
                        }

                        PropertyAnimation {
                            target: logoText
                            property: "scale"
                            from: 1.02
                            to: 1.0
                            duration: 1500
                            easing.type: Easing.InOutSine
                        }
                    }
                }

                // Separate glow effect
                DropShadow {
                    id: glowEffect
                    enabled: root.visible
                    anchors.fill: logoText
                    source: logoText
                    horizontalOffset: 0
                    verticalOffset: 0
                    radius: 1
                    samples: 21
                    color: "#3498db"
                    transparentBorder: true

                    // Pulsing glow animation
                    SequentialAnimation {
                        running: root.visible
                        loops: Animation.Infinite

                        PropertyAnimation {
                            target: glowEffect
                            property: "radius"
                            from: 5
                            to: 15
                            duration: 2000
                            easing.type: Easing.InOutSine
                        }

                        PropertyAnimation {
                            target: glowEffect
                            property: "radius"
                            from: 15
                            to: 5
                            duration: 2000
                            easing.type: Easing.InOutSine
                        }
                    }

                    // Color breathing animation
                    SequentialAnimation {
                        running: root.visible
                        loops: Animation.Infinite

                        PropertyAnimation {
                            target: glowEffect
                            property: "color"
                            from: "#3498db"
                            to: "#e74c3c"
                            duration: 3000
                            easing.type: Easing.InOutQuad
                        }

                        PropertyAnimation {
                            target: glowEffect
                            property: "color"
                            from: "#e74c3c"
                            to: "#2ecc71"
                            duration: 3000
                            easing.type: Easing.InOutQuad
                        }

                        PropertyAnimation {
                            target: glowEffect
                            property: "color"
                            from: "#2ecc71"
                            to: "#3498db"
                            duration: 3000
                            easing.type: Easing.InOutQuad
                        }
                    }
                }
            }

            // Status text
            Text {
                id: statusText
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: logoContainer.bottom
                anchors.topMargin: 30
                text: qsTr("Discharged")+ mytrans.emptyString
                font.family: "Arial"
                font.pixelSize: 28
                color: "#bdc3c7"
            }
        }

        // Bottom buttons area
        Row {
            id: buttonRow
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 300
            spacing: 40

            // Patient Management button
            Rectangle {
                id: patientBtn
                width: 250
                height: 50
                color: "transparent"
                border.color: "#ecf0f1"
                border.width: 2
                radius: 5

                property bool longPressed: false


                Component.onCompleted: {
                     root.setting = PatientSetting
                }

                QMouseArea {
                    // Make sure this mouse area has higher z-order than the blocker
                    z: 2
                    pressAndHoldInterval: Constants.interval.pressAndHold
                    onLongPressedChanged: patientBtn.longPressed = longPressed

                    OpenMenu {
                        id: menu
                        longPressedMode: true
                        setting: root.setting
                    }

                    onEntered: {
                        parent.color = "#34495e"
                        parent.border.color = "#3498db"
                        patientBtnText.color = "#3498db"
                    }
                    onExited: {
                        parent.color = "transparent"
                        parent.border.color = "#ecf0f1"
                        patientBtnText.color = "#ecf0f1"
                    }
                }

                Text {
                    id: patientBtnText
                    anchors.centerIn: parent
                    text: qsTr("Patient Management")+ mytrans.emptyString
                    font.family: "Arial"
                    font.pixelSize: 16
                    color: "#ecf0f1"

                    Behavior on color {
                        ColorAnimation { duration: 200 }
                    }
                }

                Behavior on color {
                    ColorAnimation { duration: 200 }
                }

                Behavior on border.color {
                    ColorAnimation { duration: 200 }
                }
            }

            // Monitor button
            Rectangle {
                id: monitorBtn
                width: 250
                height: 50
                color: "transparent"
                border.color: "#ecf0f1"
                border.width: 2
                radius: 5

                MouseArea {
                    anchors.fill: parent
                    hoverEnabled: true
                    // Make sure this mouse area has higher z-order than the blocker
                    z: 2

                    onEntered: {
                        parent.color = "#34495e"
                        parent.border.color = "#3498db"
                        monitorBtnText.color = "#3498db"
                    }
                    onExited: {
                        parent.color = "transparent"
                        parent.border.color = "#ecf0f1"
                        monitorBtnText.color = "#ecf0f1"
                    }
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                      //  console.log("Monitor clicked")
                        root.hideWithAnimation()  // Use animation instead of direct visible = false

                        const data = {
                            bedNo: 1,
                            roomNo: -1,
                            patientId: "",
                            gender: Enumerations.PATIENT_GENDER_UNSPECIFIED,
                            category: Enumerations.PATIENT_MODE_UNSPECIFIED,
                            firstName: "",
                            lastName: "",
                            height: 0,
                            weight: 0,
                            bloodType: Enumerations.PATIENT_BOOLDTYPE_UNSPECIFIED,
                            status: Enumerations.PATIENT_STATTUS_NEW
                        }
                        PatientHelper.fillPatientSetting(dsPatient, data)
                        dsPatient.emit_patientSetting()
                    }
                }

                Text {
                    id: monitorBtnText
                    anchors.centerIn: parent
                    text: qsTr("Monitor")+ mytrans.emptyString
                    font.family: "Arial"
                    font.pixelSize: 16
                    color: "#ecf0f1"

                    Behavior on color {
                        ColorAnimation { duration: 200 }
                    }
                }

                Behavior on color {
                    ColorAnimation { duration: 200 }
                }

                Behavior on border.color {
                    ColorAnimation { duration: 200 }
                }
            }
        }


    }
}
