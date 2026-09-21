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

Item {
    function dischargeCallback() {

        dsPatient.patientSetting.id = keyid
        dsPatient.patientSetting.bedNo = bedNo
        dsPatient.patientSetting.roomNo = roomNo
        dsPatient.patientSetting.patientNo = patientId
        dsPatient.patientSetting.gender = gender
        dsPatient.patientSetting.category = category
        //  dsPatient.patientSetting.dOB = _dOBID.text
        dsPatient.patientSetting.firstName = firstName
        dsPatient.patientSetting.lastName = lastName
        dsPatient.patientSetting.height = pheight
        dsPatient.patientSetting.weight = pweight
        dsPatient.patientSetting.bloodType = bloodType

        dsPatient.patientSetting.status = Enumerations.PATIENT_STATTUS_DISCHARG

        dischargeTime = 1
        dsPatient.patientSetting.timeDischarge = new Date()

        dsPatient.emit_patientSetting()
    }


    function saveCallback() {
        bedNo = parseInt(_bedNoID.currentIndex)
        roomNo =   parseInt(_roomNoID.text)
        patientId = _patientID.text
        gender =  _genderID.currentIndex
        category =  _categoryID.currentIndex
        // _dOB
        firstName =   _firstNameID.text
        lastName = _lastNameID.text
        pheight =  parseInt(_heightID.text)
        pweight =  parseInt(_weightID.text)
        bloodType =  _blodID.currentIndex
        dischargeTime = -1


        dsPatient.patientSetting.bedNo = bedNo
        dsPatient.patientSetting.roomNo = roomNo
        dsPatient.patientSetting.patientNo = patientId
        dsPatient.patientSetting.gender = gender
        dsPatient.patientSetting.category = category
        //  dsPatient.patientSetting.dOB = _dOBID.text
        dsPatient.patientSetting.firstName = firstName
        dsPatient.patientSetting.lastName = lastName
        dsPatient.patientSetting.height = pheight
        dsPatient.patientSetting.weight = pweight
        dsPatient.patientSetting.bloodType = bloodType

        dsPatient.patientSetting.status = Enumerations.PATIENT_STATTUS_NEW
        // dsPatient.patientSetting.timeDischarge = dischargeTime

        dsPatient.emit_patientSetting()


        saveTipOK.show("successful")

    }

    function updateCallback() {
        bedNo = parseInt(_bedNoID.currentIndex)
        roomNo =   parseInt(_roomNoID.text)
        patientId = _patientID.text
        gender =  _genderID.currentIndex
        category =  _categoryID.currentIndex
        // _dOB
        firstName =   _firstNameID.text
        lastName = _lastNameID.text
        pheight =  parseInt(_heightID.text)
        pweight =  parseInt(_weightID.text)
        bloodType =  _blodID.currentIndex
        dischargeTime = -1


        dsPatient.patientSetting.bedNo = bedNo
        dsPatient.patientSetting.roomNo = roomNo
        dsPatient.patientSetting.patientNo = patientId
        dsPatient.patientSetting.gender = gender
        dsPatient.patientSetting.category = category
        //  dsPatient.patientSetting.dOB = _dOBID.text
        dsPatient.patientSetting.firstName = firstName
        dsPatient.patientSetting.lastName = lastName
        dsPatient.patientSetting.height = pheight
        dsPatient.patientSetting.weight = pweight
        dsPatient.patientSetting.bloodType = bloodType

        dsPatient.patientSetting.status = Enumerations.PATIENT_STATTUS_UPDATE
        // dsPatient.patientSetting.timeDischarge = dischargeTime

        dsPatient.emit_patientSetting()


        saveTipOK.show("successful")

    }


    function cancelCallback() {

        _bedNoID.currentIndex = bedNo
        _roomNoID.text = roomNo === -1 ? "":roomNo
        _patientID.text = patientId === "-1" ? "" : patientId
        _genderID.currentIndex = gender
        _categoryID.currentIndex = category
        // _dOB
        _firstNameID.text = firstName
        _lastNameID.text = lastName
        _heightID.text = pheight <= 0 ? "" : pheight
        _weightID.text = pweight <=0 ? "": pweight
        _blodID.currentIndex = bloodType

    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 25
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 180
                height: parent.height
                QText {
                    text: qsTr("First Name")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 180
                height: parent.height
                TextField {
                    id: _firstNameID
                    font.family: "Ubuntu Condensed"
                    font.pixelSize: 25
                    width: 160
                    activeFocusOnTab: true
                    placeholderText: "Please Input"
                    text: firstName === "-1" ? "":firstName
                    verticalAlignment: Qt.AlignVCenter
                    validatorWarning: false
                    validator: RegExpValidator {
                        regExp: /[^0-9-@#$%&*!]+$/
                    }
                }
            }

            Item {
                width: 180
                height: parent.height
                QText {
                    text: qsTr("Last Name")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 180
                height: parent.height
                TextField {
                    id: _lastNameID
                    font.family: "Ubuntu Condensed"
                    font.pixelSize: 25
                    width: 160
                    placeholderText: "Please Input"
                    text: lastName === "-1" ? "":lastName
                    activeFocusOnTab: true
                    verticalAlignment: Qt.AlignVCenter
                    validatorWarning: false

                    validator: RegExpValidator {
                        regExp: /[^0-9-@#$%&*!]+$/
                    }
                }
            }


        }

        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter
            Item {
                width: 180
                height: parent.height
                QText {
                    text: qsTr("Patient ID")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 180
                height: parent.height
                TextField {
                    id: _patientID
                    font.family: "Ubuntu Condensed"
                    font.pixelSize: 25
                    width: 160
                    placeholderText: "Please Input"
                    text: patientId === "-1" ? "" : patientId
                    activeFocusOnTab: true
                    verticalAlignment: Qt.AlignVCenter
                    inputMethodHints: Qt.ImhFormattedNumbersOnly
                    validatorWarning: false
                    validator: RegExpValidator {
                        regExp: /([۱۲۳۴۵۶۷۸۹][۰۱۲۳۴۵۶۷۸۹]*|[1-9][0-9]*)/
                    }
                }
                //                                TextField {
                //                                    id: _dOBID
                //                                    opacity: 0.5
                //                                    font.family: "Ubuntu Condensed"
                //                                    font.pixelSize: 25
                //                                    width: 160
                //                                    text: dOB
                //                                    activeFocusOnTab: true
                //                                    placeholderText: ""
                //                                    verticalAlignment: Qt.AlignVCenter
                //                                    inputMethodHints: Qt.ImhDigitsOnly
                //                                    enabled: false
                //                                    validatorWarning: false

                //                                    QIconButton {
                //                                        id: calenderBtnID
                //                                        icon.name: "calendar"
                //                                        width: parent.height / 1.4
                //                                        height: parent.height / 1.4
                //                                        defaultColor: Colors.theme.foreground
                //                                        icon.width: Math.round(height * 1.2)
                //                                        icon.height: Math.round(height * 1.2)
                //                                        anchors.verticalCenter: parent.verticalCenter
                //                                        anchors.right: parent.right
                //                                        anchors.rightMargin: 5
                //                                        radius: 8
                //                                        Component.onCompleted: parent.rightPadding = width + 5
                //                                        onClicked: tooltipID.visible = !tooltipID.visible
                //                                        x: -100

                //                                        ToolTipMenu {
                //                                            id: tooltipID

                //                                            width: contentItem.width
                //                                            y: -1 * Math.round(
                //                                                   (parent.height - implicitHeight) * 5.5)
                //                                            x: Math.round(
                //                                                   (parent.parent.width - implicitWidth) * -1.5)
                //                                            closePolicy: Popup.CloseOnPressOutsideParent

                //                                            Calendar {
                //                                                id: calenderID

                //                                                weekNumbersVisible: true
                //                                            }
                //                                        }
                //                                    }
                //                                }

            }

            Item {
                width: 180
                height: parent.height
                QText {
                    text: qsTr("Blood Type")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
            Item {
                width: 180
                height: parent.height
                ComboBox {
                    id: _blodID
                    width: 160
                    currentIndex: bloodType
                    font.pixelSize: 24
                    model: QConverter.patientBloodTypeToList()
                }
            }

        }
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 180
                height: parent.height
                QText {
                    text: qsTr("Room No.")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 180
                height: parent.height
                TextField {
                    id: _roomNoID
                    font.family: "Ubuntu Condensed"
                    font.pixelSize: 25
                    width: 160
                    placeholderText: "Please Input"
                    text: roomNo === -1 ? "":roomNo
                    activeFocusOnTab: true
                    verticalAlignment: Qt.AlignVCenter
                    inputMethodHints: Qt.ImhFormattedNumbersOnly
                    validatorWarning: false

                    validator: RegExpValidator {
                        regExp: /[۰۱۲۳۴۵۶۷۸۹0-9]+/
                    }
                }
            }

            Item {
                width: 180
                height: parent.height
                QText {
                    text: qsTr("Bed No.")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 180
                height: parent.height
                ComboBox {
                    id: _bedNoID
                    width: 160
                    currentIndex: bedNo
                    model: QConst.PATIENT_BEDNO
                }
            }

        }
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter
            Item {

                width: 180
                height: parent.height
                Column {
                    anchors.fill: parent
                    spacing: 1
                    QText {
                        text: "Weight"
                    }
                    Text {
                        text: "Range(kg): 0.1 - 500"
                        font.pixelSize: 14
                        color: "#888"
                    }
                }
            }

            Item {
                width: 180
                height: parent.height
                TextField {
                    id: _weightID

                    font.family: "Ubuntu Condensed"
                    font.pixelSize: 25
                    width: 160
                    placeholderText: "Please Input"
                    text: pweight <=0 ? "": pweight
                    activeFocusOnTab: true
                    verticalAlignment: Qt.AlignVCenter
                    inputMethodHints: Qt.ImhFormattedNumbersOnly
                    validatorWarning: false

                    validator: RegExpValidator {
                        regExp: /[۰۱۲۳۴۵۶۷۸۹0-9]+/
                    }
                    onEditingFinished: {
                        if (text === "")
                            return

                        var value = parseInt(text)

                        if (value < 0.1)
                            value = 0
                        else if (value > 500)
                            value = 0

                        text = value
                        pweight = value
                    }
                }
            }

            Item {
                width: 180
                height: parent.height

                Column {
                    anchors.fill: parent
                    spacing: 1

                    QText {
                        text: "Height"
                    }

                    Text {
                        text: "Range(cm): 20 - 300"
                        font.pixelSize: 14
                        color: "#888"
                    }
                }
            }

            Item {
                width: 180
                height: parent.height
                TextField {
                    id: _heightID
                    font.family: "Ubuntu Condensed"
                    font.pixelSize: 25
                    width: 160
                    placeholderText: "Please Input"
                    text: pheight <= 0 ? "" : pheight
                    activeFocusOnTab: false
                    verticalAlignment: Qt.AlignVCenter
                    inputMethodHints: Qt.ImhFormattedNumbersOnly
                    validatorWarning: false

                    validator: RegExpValidator {
                        regExp: /[۰۱۲۳۴۵۶۷۸۹0-9]+/
                    }
                    onEditingFinished: {
                        if (text === "")
                            return

                        var value = parseInt(text)

                        if (value < 20)
                            value = 0
                        else if (value > 300)
                            value = 0

                        text = value
                        pheight = value
                    }
                }

            }

        }
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            spacing: 40
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 180
                height: parent.height

                QText {
                    text: qsTr("Category")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 180
                height: parent.height
                ComboBox {
                    id: _categoryID
                    width: 160
                    currentIndex: category
                    model: QConverter.patientCategotyToList()
                    function undo() {
                        currentIndex = previousValue
                    }
                }
            }

            Item {
                width: 180
                height: parent.height

                QText {
                    text: qsTr("Gender")+ mytrans.emptyString
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 180
                height: parent.height
                ComboBox {
                    id: _genderID
                    width: 160
                    currentIndex: gender
                    model: QConverter.patientGenderToList()
                    function undo() {
                        currentIndex = previousValue
                    }
                }
            }


        }
        //                        RowLayout {
        //                            width: parent.width
        //                            height: 40
        //                            z: 0
        //                            spacing: 40
        //                            Layout.alignment: Qt.AlignLeft

        //                            Item {
        //                                width: 180
        //                                height: parent.height

        //                                QText {
        //                                    text: "Patient ID"
        //                                    anchors.verticalCenter: parent.verticalCenter
        //                                }
        //                            }

        //                            Item {
        //                                width: 180
        //                                height: parent.height

        //                            }

        //                        }
    }


}

