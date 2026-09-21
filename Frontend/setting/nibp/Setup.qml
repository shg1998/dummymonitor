import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"

Item {

    property alias unit:_unit.currentIndex
    property alias initialPressure:_initialPressure.currentIndex
    property alias interval:_interval.currentIndex
    property alias intervalAutoTime:_intervalAutoTime.currentIndex
    property alias showPr:_showPr.checked
    property alias startMode: _startMode.currentIndex

    property int unitValue
    property int initialPressureValue
    property int intervalValue
    property int intervalAutoTimeValue
    property bool showPrValue
    property int startModeValue


    ColumnLayout {
        anchors.fill: parent
        spacing: 25
        RowLayout {
            width: parent.width
            height: 40
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("unit")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _unit
                    enabled: false
                    font.pixelSize: 25
                    currentIndex: unitValue
                    model: QConverter.nibpUnitTypeToList()
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated:
                    {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        isActivated = true
                    }
                    onCurrentIndexChanged: {
//                        if(isActivated){
//                            isActivated = false
//                            saveCallback()
//                        }
                    }

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Initial Pressure")+ mytrans.emptyString
                    color: lock ? "gray":"white"
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _initialPressure
                    font.pixelSize: 30
                    currentIndex: initialPressureValue
                    model: QConverter.nibpPressureAdultToList()
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated:
                    {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        isActivated = true
                    }
                    onCurrentIndexChanged: {
//                        if(isActivated){
//                            isActivated = false
//                            saveCallback()
//                        }
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }

        RowLayout {
            width: parent.width
            height: 40
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 210
                height: parent.height
                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Interval")+ mytrans.emptyString
                    color: lock ? "gray":"white"
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _interval
                    font.pixelSize: 25
                    currentIndex: intervalValue
                    model: QConverter.nibpIntervalTypeToList()
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        isActivated = true
                    }
                    onCurrentIndexChanged: {
//                        if(isActivated){
//                            isActivated = false
//                            saveCallback()
//                        }
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Auto Interval")+ mytrans.emptyString
                    color: lock ? "gray":"white"
                    visible: _interval.currentIndex==Enumerations.NIBP_INTERVL_AUTO
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _intervalAutoTime
                    visible: _interval.currentIndex==Enumerations.NIBP_INTERVL_AUTO
                    font.pixelSize: 25
                    model: QConverter.nibpAutoTimeToList()
                    currentIndex: intervalAutoTimeValue
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated: {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        isActivated = true
                    }
                    onCurrentIndexChanged: {
//                        if(isActivated){
//                            isActivated = false
//                            saveCallback()
//                        }
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }

        RowLayout {
            width: parent.width
            height: 40
            z: 0
            Layout.alignment: Qt.AlignHCenter

            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Show PR")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height

                Switch {
                    id: _showPr
                    checked: showPrValue
                    onActionChanged: {
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                       // saveCallback()
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Start Mode")+ mytrans.emptyString
                    color: lock ? "gray":"white"
                    visible: _interval.currentIndex==Enumerations.NIBP_INTERVL_AUTO
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _startMode
                    visible: _interval.currentIndex==Enumerations.NIBP_INTERVL_AUTO
                    font.pixelSize: 25
                    model: QConverter.nibpStartModeToList()
                    currentIndex: startModeValue
                    property bool selectionHappened: false
                    popup.onVisibleChanged: {
                            if (popup.visible) {
                                // باز شدن = کلیک کاربر
                                dsDevice.playeSound(3)
                            } else {
                                // فقط وقتی بسته میشه بدون انتخاب
                                if (!selectionHappened) {
                                    dsDevice.playeSound(3)
                                }
                                // در هر صورت ریست کنیم برای بعدی
                                selectionHappened = false
                            }
                        }
                    onActivated:
                    {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH


                        isActivated = true
                    }
                    onCurrentIndexChanged: {
//                        if(isActivated){
//                            isActivated = false
//                            saveCallback()
//                        }
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }

    }
}
