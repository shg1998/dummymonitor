import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15
import QtQml.Models 2.1
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15

import "qrc:/qml/models"
import "qrc:/qml/style"
import "../../qml/models" as HrPrComponents

Item {
    id: root

//    property alias averageTime: _averageTime.currentIndex
//    property alias sensivityMode: _sensivityMode.currentIndex
//  //  property alias displayModeId: _displayModeId.currentIndex
//    property alias plethSweep: _plethSweep.currentIndex
//    property alias fastMode: _fastMode.checked

//    //Binding
//    property int averageTimeValue
//    property int sensivityModeValue
//   // property int displayModeIdValue
//    property int plethSweepValue
//    property bool fastModeValue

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
                    text: qsTr("Average Time")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _averageTime
                    font.pixelSize: 25
                    currentIndex: dsSpo2.spo2Setting.averageTime
                    model: QConverter.spo2AverageTimeToList()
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
                    onActivated:  {
                        selectionHappened = true
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                      // root.averageTimeValue = _averageTime.currentIndex;

                        dsSpo2.spo2Setting.averageTime = _averageTime.currentIndex
                        dsSpo2.emit_spo2Setting()
                        SettingsManager.setValue("spo2/averageTime",dsSpo2.spo2Setting.averageTime,"Spo2")
                    }

                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Sensivity Mode")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height
                ComboBox {
                    id: _sensivityMode
                    font.pixelSize: 22
                    currentIndex: dsSpo2.spo2Setting.sensivityMode
                    model: QConverter.spo2SensivityModeToList()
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


                        dsSpo2.spo2Setting.sensivityMode = _sensivityMode.currentIndex
                        dsSpo2.emit_spo2Setting()
                        SettingsManager.setValue("spo2/sensivityMode",dsSpo2.spo2Setting.sensivityMode,"Spo2")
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

//            Item {
//                width: 210
//                height: parent.height

//                QText {
//                    anchors.verticalCenter: parent.verticalCenter
//                    text: "Display mode"
//                }
//            }

//            Item {
//                width: 210
//                height: parent.height

//                ComboBox {
//                    id: _displayModeId
//                    font.pixelSize: 25
//                    currentIndex: displayModeIdValue
//                    model: QConverter.spo2DisplayModeToList()
//                    onCurrentIndexChanged: {
//                       // Qt.callLater(saveCallback)
//                    }
//                    anchors.verticalCenter: parent.verticalCenter
//                }
//            }

            Item {
                width: 210
                height: parent.height

                QText {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Pleth Sweep")+ mytrans.emptyString
                }
            }

            Item {
                width: 210
                height: parent.height

                ComboBox {
                    id: _plethSweep
                    font.pixelSize: 25
                    unit: "mm/s"
                    model: QConverter.spo2SweepTypeToList()
                    currentIndex: dsSpo2.spo2Setting.plethSweep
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
                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
                        isActivated = true
                        selectionHappened = true

                        dsSpo2.spo2Setting.plethSweep = _plethSweep.currentIndex
                        dsSpo2.emit_spo2Setting()
                        SettingsManager.setValue("spo2/plethSweep",dsSpo2.spo2Setting.plethSweep,"Spo2")
                    }
                    onCurrentIndexChanged: {
//                        if(isActivated){
//                            isActivated = false
//                            dsSignal.sweepCallbackSpo2(currentIndex);
//                            Qt.callLater(saveCallback)
//                        }
                    }
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Item {
                width: 210
                height: parent.height

//                QText {
//                    anchors.verticalCenter: parent.verticalCenter
//                    text: qsTr("Response Sensivity")+ mytrans.emptyString
//                }
            }

            Item {
                width: 210
                height: parent.height

//                Switch {
//                    id: _fastMode
//                    checked: dsSpo2.spo2Setting.fastMode
//                    onActionChanged:  {
//                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH
//                       // Qt.callLater(saveCallback)

//                        dsSpo2.spo2Setting.fastMode = _fastMode.checked
//                        dsSpo2.emit_spo2Setting()
//                        SettingsManager.setValue("spo2/fastMode",dsSpo2.spo2Setting.fastMode,"Spo2")
//                    }
//                    anchors.verticalCenter: parent.verticalCenter
//                }

            }

        }



    }

}
