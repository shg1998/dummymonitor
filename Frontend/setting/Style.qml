pragma Singleton

import QtQuick 2.15
import QtQuick.Controls 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/qml/extra"

QtObject {
    objectName: "StyleSetting"
    property string name: qsTr("Colors")+ mytrans.emptyString
    property string icon: "color"
    property var tabs: [qsTr("Parameter")+ mytrans.emptyString, qsTr("Theme")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:1

    property var buttons: VisualItemModel {
        Button {
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 20
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            enabled: !GeneralSetting.menu.isMainMenu
            visible: !GeneralSetting.menu.isMainMenu
            text: qsTr("Reset")+ mytrans.emptyString
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                Colors.setTheme(Enumerations.THEME_ROYAL)
                QConst.ECG_COLOR = QConst.ECG_COLOR
                QConst.SPO2_COLOR = QConst.SPO2_COLOR
                QConst.NIBP_COLOR = QConst.NIBP_COLOR
                QConst.RESP_COLOR = QConst.RESP_COLOR
                QConst.TEMP_COLOR = QConst.TEMP_COLOR
                QConst.IBP1_COLOR = QConst.IBP1_COLOR

                Colors.contrast = 0
                contrastchanger.value = 100
                themechanger.currentIndex = 0
            }
        }
    }
    property var model: VisualItemModel {
        Column {
            leftPadding: 8
            spacing: (BaseSize.menu.height / 6) * 0.5
            width: BaseSize.menu.width
            Row {
                spacing: (parent.width / 4) * 0.1
                Row {
                    spacing: 8

                    QSettingLable {
                        text: "ECG " + qsTr("color")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        defaultColor: QConst.ECG_COLOR
                        text: QConst.ECG_COLOR
                        onSelectionChanged: QConst.ECG_COLOR = color
                    }
                }
                Row {
                    spacing: 8

                    QSettingLable {
                        text: "SpO2 "  +qsTr("color")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        defaultColor: QConst.SPO2_COLOR
                        text: QConst.SPO2_COLOR
                        onSelectionChanged: QConst.SPO2_COLOR = color
                    }
                }
                Row {
                    spacing: 8

                    QSettingLable {
                        text: "NIBP " + qsTr("color")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        defaultColor: QConst.NIBP_COLOR
                        text: QConst.NIBP_COLOR
                        onSelectionChanged: QConst.NIBP_COLOR = color
                    }
                }
            }
            Row {
                spacing: (parent.width / 4) * 0.1
                Row {
                    spacing: 8

                    QSettingLable {
                        text: "RESP " + qsTr("color")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        defaultColor: QConst.RESP_COLOR
                        text: QConst.RESP_COLOR
                        onSelectionChanged: QConst.RESP_COLOR = color
                    }
                }

                Row {
                    spacing: 8

                    QSettingLable {
                        text: qsTr("IBP1 color")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        defaultColor: QConst.IBP1_COLOR
                        text: QConst.IBP1_COLOR
                        onSelectionChanged: QConst.IBP1_COLOR = color
                    }
                }
                Row {
                    spacing: 8

                    QSettingLable {
                        text: qsTr("temp color")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        defaultColor: QConst.TEMP_COLOR
                        text: QConst.TEMP_COLOR
                        onSelectionChanged: QConst.TEMP_COLOR = color
                    }
                }
            }
        }

        Column {
            leftPadding: 8
            spacing: (BaseSize.menu.height / 6) * 0.5
            width: BaseSize.menu.width

            Row {
                spacing: (parent.width / 4) * 0.1

                Row {
                    spacing: 8

                    QSettingLable {
                        text: qsTr("primary button")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        modelList: [QConst.PRIMARY_ROYAL_COLOR, QConst.PRIMARY_METRO_COLOR, QConst.PRIMARY_SOLO_COLOR, QConst.PRIMARY_CORAL_COLOR, QConst.PRIMARY_NAVY_COLOR]
                      //  defaultColor: QConst.PRIMARY_ROYAL_COLOR
                        text: QConst.PRIMARY_ROYAL_COLOR
                        //   onTextChanged: Colors.theme.primary = text
                    }
                }
                Row {
                    spacing: 8

                    QSettingLable {
                        text: qsTr("secondary button")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {
                        modelList: [QConst.SECONDARY_ROYAL_COLOR, QConst.SECONDARY_METRO_COLOR, QConst.SECONDARY_SOLO_COLOR, QConst.SECONDARY_CORAL_COLOR, QConst.SECONDARY_NAVY_COLOR]
                      //  defaultColor: QConst.SECONDARY_ROYAL_COLOR
                        text: QConst.SECONDARY_ROYAL_COLOR
                        // onTextChanged: Colors.theme.secondary = text
                    }
                }

                Row {
                    spacing: 8

                    QSettingLable {
                        text: qsTr("Contrast")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QFSpinBox {
                        id: contrastchanger
                        implicitWidth: 160
                        implicitHeight: 55
                        font.pixelSize: 30

                        from: 70
                        value: 80
                        to: 180
                        stepSize: 1
                        onValueChanged: {
                            Colors.contrast = value / 100
                        }
                    }
                }
            }

            Row {
                spacing: (parent.width / 4) * 0.1
                Row {
                    spacing: 8

                    QSettingLable {
                        text: qsTr("theme color")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    ComboBox {
                        id: themechanger
                        currentIndex: 0
                        model: QConverter.themeToList()
                        onCurrentValueChanged: {
                            contrastchanger.value = 100
                            Colors.setTheme(currentValue)
                        }
                    }
                }

                Row {
                    spacing: 8
                    visible: false
                    QSettingLable {
                        text: qsTr("theme Style")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    ComboBox {
                        model: [qsTr("Rounded")+ mytrans.emptyString, qsTr("Material")+ mytrans.emptyString, qsTr("Normal")+ mytrans.emptyString]
                    }
                }

                Row {
                    spacing: 8
                    visible: false
                    QSettingLable {
                        text: qsTr("action button")+ mytrans.emptyString
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    QColorPicker {}
                }
            }
        }
    }
}
