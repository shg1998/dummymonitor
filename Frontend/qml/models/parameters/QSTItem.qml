import QtQuick 2.15
import QtQuick.Controls 2.15
import Bedside.Io.Extra 1.15
import "qrc:/qml/models/alarm"
import "qrc:/qml/models"
import "qrc:/src/js/utilitis.js" as JSUtils
import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/setting"


Item {
    id:root
    enabled: false
    property bool longPressed: false
    property QtObject setting
    property int textSize: 15
    signal doubleClicked
    property bool bigMode: false

    property int minimumPixelSize: 100
    property int lablePixelSize: minimumPixelSize * 0.145
    property alias label: param_name

    Component.onCompleted: {
        root.setting = EcgSetting
    }

    QMouseArea {
        pressAndHoldInterval: Constants.interval.pressAndHold
        onDoubleClicked: root.doubleClicked()
        onLongPressedChanged: root.longPressed = longPressed

        OpenMenu {
            id: menu
            longPressedMode: true
            setting: root.setting
        }
    }

    function isDataValid(value) {
        if (value === undefined || value === null || value === 9999) {
            return "--";
        }
        if (typeof value !== 'number') {
            return "--";
        }
        let str = value.toFixed(2);
        return value >= 0 ? " " + str : str;
    }

    QMouseArea {
        pressAndHoldInterval: Constants.interval.pressAndHold
        onDoubleClicked: root.doubleClicked()
        onLongPressedChanged: root.longPressed = longPressed
        OpenMenu {
            longPressedMode: true
            setting: root.setting
        }
    }
    QParamLable {
        id: param_name
        minimumPixelSize: root.lablePixelSize
        backgroundColor: QConst.ECG_COLOR
        largText: qsTr("ST")+ mytrans.emptyString
        width: parent.width * 0.20
        height: 27//parent.height * 0.17
        smallText: qsTr("mV")+ mytrans.emptyString
        textScale: 0.7
    }

    Column {
        id:grid
        width: parent.width
        height: parent.height
        anchors.horizontalCenter: parent.horizontalCenter
        leftPadding: 110
        rightPadding: 5
        topPadding: 10
        visible:(dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_10 ? true : false)
                && dsEcg.ecgSetting.stAnalyze

        property int leadWidth: 30
        property int valueWidth: 40

        Row {
            width: parent.widths
            height: parent.height / 4.2
            spacing: 60
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("V1")+ mytrans.emptyString + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_V1]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }

            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("II") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_II]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("I")+ " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_I]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
        }

        Row {
            width: parent.widths
            height: parent.height / 4.2
            spacing: 60
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("V2") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_V2]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }

            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("III") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_III]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("aVL") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_aVL]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
        }


        Row {
            width: parent.width
            height: parent.height / 4.2
            spacing: 60
            Row {
                width: 70
                height: 15
                spacing: 5

                QText {
                    width: grid.leadWidth
                    text: qsTr("V3") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_V3]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
            Row {
                width: 70
                height: 15
                spacing: 5

                QText {
                    width: grid.leadWidth
                    text: qsTr("aVF") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_aVF]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("V5") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_V5]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
        }
        Row {
            width: parent.width
            height: parent.height /  4.2
            spacing: 60
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("V4") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_V4]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }

            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("aVR")+ " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_aVR]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
            Row {

                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("V6") + " "
                    font.pixelSize: root.textSize  // استفاده از پراپرتی textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10  // استفاده از پراپرتی textSize
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_V6]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
        }
    }



    Column {
        width: parent.width
        height: parent.height
        anchors.horizontalCenter: parent.horizontalCenter
        leftPadding: 110
        rightPadding: 5
        topPadding: 15
        visible:(dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_5 ? true : false)
                && dsEcg.ecgSetting.stAnalyze
        Row {
            width: parent.widths
            height: parent.height / 3
            spacing: 60
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("I") + " "
                    font.pixelSize: root.textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_I]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }

            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("aVR") + " "
                    font.pixelSize: root.textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_aVR]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("V") + " "
                    font.pixelSize: root.textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_V1]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
        }

        Row {
            width: parent.widths
            height: parent.height /  3
            spacing: 60
            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("II") + " "
                    font.pixelSize: root.textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_II]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }

            Row {
                width: 70
                height: 15
                spacing: 5
                QText {
                    width: grid.leadWidth
                    text: qsTr("aVL") + " "
                    font.pixelSize: root.textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_aVL]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
        }


        Row {
            width: parent.width
            height: parent.height /  3
            spacing: 60
            Row {
                width: 70
                height: 15
                spacing: 5

                QText {
                    width: grid.leadWidth
                    text: qsTr("III") + " "
                    font.pixelSize: root.textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_III]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
            Row {
                width: 70
                height: 15
                spacing: 5

                QText {
                    width: grid.leadWidth
                    text: qsTr("aVF") + " "
                    font.pixelSize: root.textSize
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    color: QConst.ECG_COLOR
                }
                AlarmText {
                    width: grid.valueWidth
                    minFontSize: root.textSize + 10
                    text: qsTr(isDataValid(dsEcg.stValue[Enumerations.ECG_LEAD_aVF]))
                    anchors.verticalCenter: parent.verticalCenter
                    color: QConst.ECG_COLOR
                }
            }
        }
    }


    //    Connections {
    //        target: dsEcg
    //      //  enabled: root.enabled
    //        function onStValueChanged() {}
    //    }
}
