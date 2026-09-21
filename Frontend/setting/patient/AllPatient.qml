import QSetting 1.0
import QDateTime 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQml.Models 2.1
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/pages/layout"
import "qrc:/setting"

Item {
    width: 900
    height: 600

    property var allPatients: []
    property var selectedKeys: ({})  // تغییر از Set به Object

    Timer {
        id: searchTimer
        interval: 250
        repeat: false
        onTriggered: rebuildModel(searchField.text)
    }

    RowLayout {
        id: topBar
        width: parent.width
        height: 50
        z: 0
        spacing: 20
        Layout.alignment: Qt.AlignHCenter
        anchors.top: parent.top
        anchors.topMargin: 20

        TextField {
            id: searchField
            placeholderText: qsTr("Patient Name / ID")+ mytrans.emptyString
            font.family: "Ubuntu Condensed"
            font.pixelSize: 22
            Layout.fillWidth: true
            Layout.preferredWidth: 300
            Layout.preferredHeight: 45
            verticalAlignment: Text.AlignVCenter

            onAccepted: {
                searchTimer.stop()
                rebuildModel(text)
            }

            onTextChanged: {
                searchTimer.restart()
            }
        }

        Button {
            id: searchButton
            text: qsTr("Search")+ mytrans.emptyString
            font.pixelSize: 18
            implicitHeight: 45
            implicitWidth: 100
            onClicked: {
                searchTimer.stop()
                rebuildModel(searchField.text)
            }
        }
    }

    ListModel {
        id: patientModel
    }

    Rectangle {
        id: tableHeader
        anchors.top: topBar.bottom
        anchors.topMargin: 40
        width: parent.width
        height: 40
        color: "#d0e0f0"
        border.color: "#a0a0a0"

        RowLayout {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 20

            CheckBox {
                id: selectAllCheckBox
                Layout.preferredWidth: 30
                implicitHeight: 30
                implicitWidth: 30
                Layout.fillHeight: true
                text: ""

                checked: {
                    if (patientModel.count === 0) return false

                    for (let i = 0; i < patientModel.count; i++) {
                        let item = patientModel.get(i)
                        if (!selectedKeys[item.pKey]) {  // تغییر: استفاده از object به جای Set
                            return false
                        }
                    }
                    return true
                }

                onToggled: {
                    let newSelected = {}  // ایجاد object جدید

                    if (checked) {
                        // انتخاب همه
                        for (let i = 0; i < patientModel.count; i++) {
                            let item = patientModel.get(i)
                            newSelected[item.pKey] = true
                        }
                    } else {
                        // حذف انتخاب همه آیتم‌های فعلی در لیست
                        // object خالی می‌ماند
                    }

                    selectedKeys = newSelected  // تخصیص مجدد کل object

                    // برای آپدیت کردن نمایش چک‌باکس‌ها
                    patientModel.clear()
                    rebuildModel(searchField.text)

                  //  console.log("Selected Keys:", Object.keys(selectedKeys))
                }
            }

            Text {
                text: "Patient ID"
                Layout.preferredWidth: 100
                font.bold: true
                font.pixelSize: 18
                horizontalAlignment: Text.AlignHCenter
                Layout.alignment: Qt.AlignHCenter
            }

            Text {
                text: "Name"
                Layout.preferredWidth: 160
                font.bold: true
                font.pixelSize: 18
                horizontalAlignment: Text.AlignHCenter
                Layout.alignment: Qt.AlignHCenter
            }

            Text {
                text: "Discharge Time"
                Layout.preferredWidth: 180
                font.bold: true
                font.pixelSize: 18
                horizontalAlignment: Text.AlignHCenter
                Layout.alignment: Qt.AlignHCenter
            }

            Text {
                text: ""
                Layout.preferredWidth: 100
                font.bold: true
            }
        }
    }

    ListView {
        id: patientList
        anchors.top: tableHeader.bottom
        anchors.topMargin: 2
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        clip: true
        spacing: 2
        model: patientModel

        delegate: Rectangle {
            width: patientList.width
            height: 50
            color: index % 2 === 0 ? "#f7f7f7" : "#ffffff"
            border.color: "#d0d0d0"

            MouseArea {
                id: rowMouseArea
                anchors.fill: parent
                anchors.rightMargin: 110  // فضا برای دکمه Details
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor

                onClicked: {
                    // تغییر مستقیم وضعیت انتخاب
                    let newSelected = Object.assign({}, selectedKeys)

                    if (selectedKeys[pKey] === true) {
                        delete newSelected[pKey]
                    } else {
                        newSelected[pKey] = true
                    }

                    selectedKeys = newSelected
                  //  console.log("Row clicked - Selected Keys:", Object.keys(selectedKeys))
                }

                onEntered: {
                    parent.color = "#e8f4ff"
                }

                onExited: {
                    parent.color = index % 2 === 0 ? "#f7f7f7" : "#ffffff"
                }
            }

            RowLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 20
                anchors.verticalCenter: parent.verticalCenter

                CheckBox {
                    id: selectCheck
                    text: ""
                    Layout.preferredWidth: 30
                    Layout.alignment: Qt.AlignVCenter
                    implicitHeight: 30
                    implicitWidth: 30
                    checked: selectedKeys[pKey] === true  // تغییر: استفاده از object

                    onToggled: {
                        let newSelected = Object.assign({}, selectedKeys)  // کپی object موجود

                        if (checked) {
                            newSelected[pKey] = true
                        } else {
                            delete newSelected[pKey]
                        }

                        selectedKeys = newSelected  // تخصیص مجدد کل object

                        // آپدیت کردن وضعیت selectAll
                        selectAllCheckBox.checked = selectAllCheckBox.checked

                      //  console.log("Selected Keys:", Object.keys(selectedKeys))
                    }
                }

                Text {
                    text: pId
                    font.pixelSize: 17
                    Layout.preferredWidth: 100
                    horizontalAlignment: Text.AlignHCenter
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                    elide: Text.ElideRight
                }

                Text {
                    text: pName
                    font.pixelSize: 17
                    Layout.preferredWidth: 160
                    horizontalAlignment: Text.AlignHCenter
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                    elide: Text.ElideRight
                }

                Text {
                    text: pDischargeTime
                    font.pixelSize: 17
                    Layout.preferredWidth: 180
                    horizontalAlignment: Text.AlignHCenter
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                }

                Button {
                    text: qsTr("Details")+ mytrans.emptyString
                    Layout.preferredWidth: 100
                    Layout.alignment: Qt.AlignVCenter
                    implicitHeight: 43
                    implicitWidth: 85
                    Layout.fillHeight: true
                    onClicked: {
                        dsDevice.playeSound(3)
                      //  console.log("Clicked patient:",pKey, pId, pName)
                        menu.openMenu()
                    }
                    OpenMenu {
                        id: menu
                        longPressedMode: true
                        setting: Review
                    }

                }
            }
        }

        ScrollBar.vertical: ScrollBar {
            policy: ScrollBar.AlwaysOn
        }
    }

    Connections {
        target: dsPatient

        function onGetPatientListChanged(list) {
            let patients = list.patientList

            allPatients = []
            patientModel.clear()
            selectedKeys = {}  // تغییر: استفاده از object خالی

            for (let i = 0; i < patients.length; i++) {
                let p = patients[i]

                allPatients.push({
                                     pId: p.patientId,
                                     pName: p.name,
                                     pDischargeTime: p.dischargeTime ? SystemDateTime.dateStringToLocalString(
                                                                           Qt.formatDateTime(new Date(p.dischargeTime), "yyyy-MM-dd hh:mm"),
                                                                           "yyyy-MM-dd hh:mm",
                                                                           "yyyy-MM-dd hh:mm"
                                                                           ) : "",
                                     pKey: p.key
                                 })
            }

            searchField.text = ""
            rebuildModel("")
        }
    }

    function cleanDate(str) {
        if (!str)
            return ""

        str = str.replace("T", "  ")
        str = str.replace(/\.\d+$/, "")

        return str
    }

    function rebuildModel(filter) {
        patientModel.clear()

        let f = filter.toLowerCase().trim()

        for (let i = 0; i < allPatients.length; i++) {
            let p = allPatients[i]

            if (f === "" ||
                    (p.pId + "").toLowerCase().includes(f) ||
                    p.pName.toLowerCase().includes(f)
                    ) {
                patientModel.append({
                                        pId: p.pId,
                                        pName: p.pName,
                                        pDischargeTime: p.pDischargeTime,
                                        pKey: p.pKey
                                    })
            }
        }
    }
}
