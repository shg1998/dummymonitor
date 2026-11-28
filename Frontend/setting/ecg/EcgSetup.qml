import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import QtQml.Models 2.15

import "qrc:/qml/models"
import "qrc:/qml/style"


ObjectModel {
    id: parent

    function syncRates(){

        _default_ecg.model = QConverter.ecgLeadTypeToList(dsEcg.ecgSetting.wire)

        _default_ecg.currentIndex = dsEcg.ecgSetting.lead

        _wireID.model = QConverter.ecgWireTypeToList(dsEcg.isWire10())

        _wireID.currentIndex = wire

        _gainID.currentIndex = gain     // gain may be changed by quick key (dock) too

        _sourceID.currentIndex = dsEcg.ecgSetting.source

        _filterID.updateCurrentIndex()
    }

    RowLayout {
        // ROW 1
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Default ECG")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _default_ecg
                font.pixelSize: 30
              //  currentIndex: lead
                model: QConverter.ecgLeadTypeToList(dsEcg.ecgSetting.wire)
                currentIndex: dsEcg.ecgSetting.lead
                onModelChanged: currentIndex = dsEcg.ecgSetting.lead

                // onUserAccepted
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
                    // mytrans.updateLanguage(89)
                    selectionHappened = true
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    dsEcg.ecgSetting.lead = lead = _default_ecg.currentIndex
                    dsEcg.emit_ecgSetting()

                    SettingsManager.setValue("ecg/lead",lead,"Ecg")

                    dsDevice.resetSignal()
                }

                anchors.verticalCenter: parent.verticalCenter
            }
        }
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Wire Type")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _wireID
                font.pixelSize: 30
                model: QConverter.ecgWireTypeToList(dsEcg.isWire10())
                currentIndex: wire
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
                    //mytrans.updateLanguage(0)
                    selectionHappened = true
                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    let previousLead = _default_ecg.currentValue // مقدار قبلی رو نگه‌دار

                    dsEcg.ecgSetting.wire = wire = _wireID.currentIndex
                    SettingsManager.setValue("ecg/wire",wire,"Ecg")



                    // مدل جدید بر اساس wire
                    let newModel = QConverter.ecgLeadTypeToList(dsEcg.ecgSetting.wire)
                    let newIndex = newModel.indexOf(previousLead)
                    // اگر وجود داشت مقدار قبلی رو ست کن، وگرنه index صفر
                    dsEcg.ecgSetting.lead = newIndex !== -1 ? newIndex : 0

                    _default_ecg.currentIndex = lead = dsEcg.ecgSetting.lead

                    // templates of old wire type are not valid anymore: relearn together with new wire,
                    // ST Adjust goes to default lead and waits for new template (DSEcg), relearn is cleared by DSEcg
                    dsEcg.ecgSetting.relearn = Enumerations.ECG_RELEARN_ACTIVE

                    dsEcg.emit_ecgSetting()


                    SettingsManager.setValue("ecg/lead",dsEcg.ecgSetting.lead,"Ecg")

                    dsDevice.resetSignal()
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }

    RowLayout {
        // ROW 2
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Gain")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _gainID
                font.pixelSize: 25
                currentIndex: gain
                model: QConverter.ecgGainTypeToList()
                unit: qsTr("X")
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
                    dsDevice.playeSound(3);

                    dsEcg.ecgSetting.gain = gain = _gainID.currentIndex
                    dsEcg.emit_ecgSetting()

                    dsDevice.resetSignal();

                    SettingsManager.setValue("ecg/gain",gain,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Pace Detect") + mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _paceID
                checked: paceDetect
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    dsEcg.ecgSetting.paceDetect =  paceDetect = _paceID.checked
                    dsEcg.emit_ecgSetting()


                    SettingsManager.setValue("ecg/paceDetect",paceDetect,"Ecg")
                }
            }
        }
    }

    RowLayout {
        // ROW 3
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Sweep")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height

            ComboBox {
                id: _sweapID
                width: 150
                unit: qsTr("mm/s")
                font.pixelSize: 30
                model: QConverter.ecgSweepTypeToList()
                currentIndex: sweep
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

                    dsEcg.ecgSetting.sweep = sweep =_sweapID.currentIndex
                    dsEcg.emit_ecgSetting()

                    SettingsManager.setValue("ecg/sweep",sweep,"Ecg")

                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Noise Detect") + mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            Switch {
                id: _noiseID
                checked: noiseDetect
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {

                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                    dsEcg.ecgSetting.noiseDetect =  noiseDetect = _noiseID.checked
                    dsEcg.emit_ecgSetting()


                    SettingsManager.setValue("ecg/noiseDetect",noiseDetect,"Ecg")
                }
            }
        }

        //        Item {
        //            width: 210
        //            height: parent.height
        //            QText {
        //                visible: _wireID.currentIndex === Enumerations.ECG_WIRE_3 ? false : true
        //                anchors.verticalCenter: parent.verticalCenter
        //                text: "Smart Lead"
        //                opacity: visible ? 1 : 0
        //                Behavior on opacity {
        //                    OpacityAnimator {
        //                        duration: 100
        //                    }
        //                }
        //            }
        //        }

        //        Item {
        //            width: 210
        //            height: parent.height
        //            Switch {
        //                visible: _wireID.currentIndex === Enumerations.ECG_WIRE_3 ? false : true
        //                id: _smartLeadID
        //                checked: smartLead
        //                opacity: visible ? 1 : 0
        //                Behavior on opacity {
        //                    OpacityAnimator {
        //                        duration: 100
        //                    }
        //                }
        //                anchors.verticalCenter: parent.verticalCenter
        //                onClicked:  {
        //                    smartLead = _smartLeadID.checked
        //                    dsEcg.ecgSetting.smartLead = smartLead
        //                    dsEcg.emit_ecgSetting()
        //                    SettingsManager.setValue("ecg/smartLead",smartLead,"Ecg")
        //                }
        //            }
        //        }

    }

    RowLayout {
        // ROW 4
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter
        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Filter")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            /*
              (SMM)
              normal -> 0
              Extended -> 1 (Diagnos)
              monitor -> 3
            */
            ComboBox {
                width: 150
                id: _filterID
                font.pixelSize: 25
                // model: QConverter.ecgFilterTypeToList()
                model: [
                    { text: "MONITOR",  value: Enumerations.ECG_FILTER_MONITOR },
                    { text: "NORMAL",   value: Enumerations.ECG_FILTER_NORMAL },
                    { text: "EXTENDED", value: Enumerations.ECG_FILTER_EXTENDED }
                ]
                 textRole: "text"
                Component.onCompleted: updateCurrentIndex()

                function updateCurrentIndex() {
                    var actualFilter = dsEcg.ecgSetting.filter

                    for (var i = 0; i < model.length; ++i) {
                        if (model[i].value === actualFilter) {
                            currentIndex = i
                            return
                        }
                    }

                    currentIndex = -1
                }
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

                    filter = model[currentIndex].value

                    dsEcg.ecgSetting.filter = filter
                    dsEcg.emit_ecgSetting()
                    SettingsManager.setValue("ecg/filter",filter,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        //        Item {
        //            width: 210
        //            height: parent.height
        //            QText {
        //                visible: _wireID.currentIndex === Enumerations.ECG_WIRE_3 ? false : true
        //                anchors.verticalCenter: parent.verticalCenter
        //                text: "Analysis Mode"
        //                opacity: visible ? 1 : 0
        //                Behavior on opacity {
        //                    OpacityAnimator {
        //                        duration: 100
        //                    }
        //                }
        //            }
        //        }

        //        Item {
        //            width: 210
        //            height: parent.height
        //            ComboBox {
        //                visible: _wireID.currentIndex === Enumerations.ECG_WIRE_3 ? false : true
        //                id: _analysisID
        //                opacity: visible ? 1 : 0
        //                font.pixelSize: 25
        //                model: ["SINGLE", "MULTIPLE"] //TODO ADD TO ENUMS
        //                currentIndex: analysisMode
        //                onActivated: {
        //                    analysisMode = _analysisID.currentIndex
        //                    dsEcg.ecgSetting.analysisMode = analysisMode
        //                    dsEcg.emit_ecgSetting()
        //                    SettingsManager.setValue("ecg/analysisMode",analysisMode,"Ecg")
        //                }
        //                Behavior on opacity {
        //                    OpacityAnimator {
        //                        duration: 100
        //                    }
        //                }
        //                anchors.verticalCenter: parent.verticalCenter
        //            }
        //        }

    }

    RowLayout {
        // ROW 4
        width: parent.width
        height: 40
        z: 0
        Layout.alignment: Qt.AlignHCenter

        Item {
            width: 210
            height: parent.height
            QText {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("HR/PR Source")+ mytrans.emptyString
            }
        }

        Item {
            width: 210
            height: parent.height
            ComboBox {
                id: _sourceID
                font.pixelSize: 25
                currentIndex: source
                model: QConverter.ecgHrSourceToList()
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

                    dsEcg.ecgSetting.source = source =_sourceID.currentIndex
                    dsEcg.emit_ecgSetting()
                    SettingsManager.setValue("ecg/source",source,"Ecg")
                }
                anchors.verticalCenter: parent.verticalCenter
            }
        }
        Item {
            width: 210
            height: parent.height
            // empty
        }

        Item {
            width: 210
            height: parent.height
            // empty
        }
    }
}

