pragma Singleton

import QDateTime 1.0
import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.1

import "qrc:/qml/models"
import "qrc:/qml/style"

QtObject {
    id: root
    objectName: "DateTime"
    property string name: qsTr("Date Time")+ mytrans.emptyString
    property string icon: "time"
    property var tabs: [qsTr("Setup")+ mytrans.emptyString]
    property int count: tabs.length
    property var buttons
    property var limits
    property bool isInitMode: false
    property var initialize
    property var model
    property var setup

    property var timezoneList: SystemDateTime.getTimezones()
    property var calendarsList: SystemDateTime.getCalendars()
    property var locales: SystemDateTime.getLocalesList();
    property var localesSettingNames: locales.map(item => item.settingName);
    property var localesDisplayNames: locales.map(item => item.displayName);
    property string localeTime:SettingsManager.getValue("datetime/locale","American English - United States",Enumerations.QSETTING_TYPE_STRING,"DateTime")
    property string gregorian: SettingsManager.getValue("datetime/gregorian","Jalali",Enumerations.QSETTING_TYPE_STRING,"DateTime")
    property int ntp: SettingsManager.getValue("datetime/ntp",0,Enumerations.QSETTING_TYPE_INT,"DateTime")
    property string timezone:SettingsManager.getValue("datetime/timezone","Asia/Tehran",Enumerations.QSETTING_TYPE_STRING,"DateTime")

    function init(){

        SystemDateTime.setnewLocale(localesSettingNames[localesDisplayNames.indexOf(localeTime)])
        SystemDateTime.setnewCalendar(gregorian)
        SystemDateTime.setNTP(ntp)
        SystemDateTime.setTimezones(timezone)

    }
    // The date picker (a whole dialog with calendar, hour and minute lists) exists only while this menu is open: it was
    // built at every startup (about 1 s) and nobody needs it until the Date Time menu is opened. It is created
    // fresh when the menu opens (its reset() then shows the current time instead of the time of the boot).
    function datePickerWanted() {
        return GeneralSetting.menu.name === root.name
    }
    function refresh(){
        if (!datePickerLoader.active)
            return          // closed menu: the picker is created, with the new locale and calendar, when it opens
        datePickerLoader.active = false;
        datePickerLoader.active = true;
        datePickerLoader.active = Qt.binding(datePickerWanted)    // the two lines above removed the binding
    }

    buttons: VisualItemModel {}

    limits: VisualItemModel {}

    setup:ObjectModel {
        Item{
            Connections {
                target: SystemDateTime
                function onUpdate() {
                    Qt.callLater(refresh);
                }
            }
            ColumnLayout {
                anchors.fill: parent
                spacing: 50
                RowLayout {
                    width: parent.width
                    height: 40
                    z: 0
                    spacing: 40
                    Layout.alignment: Qt.AlignLeft

                    Item {
                        width: 180
                        height: parent.height
                        QText {
                            text: qsTr("Date and Time")+ mytrans.emptyString
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    Item {
                        width: 180
                        height: parent.height
                        Loader{
                            id: datePickerLoader
                            active: GeneralSetting.menu.name === root.name
                            asynchronous: false
                            sourceComponent:
                            QDateTimePicker{
                                id: datePicker
                               // placeholderText: datePicker.reset()
                                width: 400
                                height: 50
                                hasTimeSelection: true
                                primaryColor: Color.theme.primary
                                locale: localeTime
                                calendar: gregorian

                                Component.onCompleted: datePicker.reset()

                            }
                        }


                    }



                }

                RowLayout {
                    width: parent.width
                    height: 40
                    z: 0
                    spacing: 40
                    Layout.alignment: Qt.AlignLeft

                    Item {
                        width: 180
                        height: parent.height
                        QText {
                            text: qsTr("Calendar")+ mytrans.emptyString
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    Item {
                        width: 180
                        height: parent.height
                        Loader{
                            active: true
                            asynchronous: false
                            sourceComponent:
                            ComboBox {
                                id: _gregorian
                                font.pixelSize: 22
                                model: [
                                    "Gregorian",
                                    "Jalali",
                                    "Islamic"
                                ]
                                currentIndex: model.indexOf(gregorian)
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

                                    gregorian = _gregorian.currentText
                                    SystemDateTime.setnewCalendar(gregorian)
                                    SettingsManager.setValue("datetime/gregorian",gregorian,"DateTime")
                                    // Qt.callLater(datePicker.reset)

                                }
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }

                    }



//                    Item {
//                        width: 180
//                        height: parent.height
//                        QText {
//                            text: qsTr("TimeZone")+ mytrans.emptyString
//                            anchors.verticalCenter: parent.verticalCenter
//                        }
//                    }
//                    Item {
//                        width: 180
//                        height: parent.height
//                        Loader{
//                            active: true
//                            asynchronous: false
//                            sourceComponent:
//                            ComboBox {
//                                id: _timeZone
//                                font.pixelSize: 22
//                                width: 220
//                                model: timezoneList
//                                currentIndex: model.indexOf(timezone)
//                                property bool selectionHappened: false
//                                popup.onVisibleChanged: {
//                                        if (popup.visible) {
//                                            // باز شدن = کلیک کاربر
//                                            dsDevice.playeSound(3)
//                                        } else {
//                                            // فقط وقتی بسته میشه بدون انتخاب
//                                            if (!selectionHappened) {
//                                                dsDevice.playeSound(3)
//                                            }
//                                            // در هر صورت ریست کنیم برای بعدی
//                                            selectionHappened = false
//                                        }
//                                    }
//                                onActivated:
//                                {
//                                    selectionHappened = true
//                                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

//                                    timezone = _timeZone.currentText
//                                    SettingsManager.setValue("datetime/timezone",timezone,"DateTime")
//                                    SystemDateTime.setTimezones(_timeZone.currentText)

//                                }
//                                anchors.verticalCenter: parent.verticalCenter
//                            }
//                        }


//                    }





                }

//                RowLayout {
//                    width: parent.width
//                    height: 40
//                    z: 0
//                    spacing: 40
//                    Layout.alignment: Qt.AlignLeft

//                    Item {
//                        width: 180
//                        height: parent.height
//                        QText {
//                            text: qsTr("Locale")+ mytrans.emptyString
//                            anchors.verticalCenter: parent.verticalCenter
//                        }
//                    }
//                    Item {
//                        width: 180
//                        height: parent.height
//                        Loader{
//                            active: true
//                            asynchronous: false
//                            sourceComponent:
//                            ComboBox {
//                                id: _locale
//                                font.pixelSize: 22
//                                width: 350
//                                model: localesDisplayNames
//                                currentIndex: model.indexOf(localeTime)
//                                property bool selectionHappened: false
//                                popup.onVisibleChanged: {
//                                        if (popup.visible) {
//                                            // باز شدن = کلیک کاربر
//                                            dsDevice.playeSound(3)
//                                        } else {
//                                            // فقط وقتی بسته میشه بدون انتخاب
//                                            if (!selectionHappened) {
//                                                dsDevice.playeSound(3)
//                                            }
//                                            // در هر صورت ریست کنیم برای بعدی
//                                            selectionHappened = false
//                                        }
//                                    }
//                                onActivated:
//                                {
//                                    selectionHappened = true
//                                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

//                                    var settingName = localesSettingNames[currentIndex]
//                                    var displayName = localesDisplayNames[currentIndex]

//                                    localeTime = displayName;
//                                    SystemDateTime.setnewLocale(settingName)
//                                    SettingsManager.setValue("datetime/locale",localeTime,"DateTime")


//                                }
//                                anchors.verticalCenter: parent.verticalCenter
//                            }
//                        }


//                    }




//                }


//                RowLayout {
//                    width: parent.width
//                    height: 40
//                    z: 0
//                    spacing: 40
//                    Layout.alignment: Qt.AlignLeft

//                    Item {
//                        width: 180
//                        height: parent.height
//                        QText {
//                            text: qsTr("NTP")+ mytrans.emptyString
//                            anchors.verticalCenter: parent.verticalCenter
//                        }
//                    }
//                    Item {
//                        width: 180
//                        height: parent.height
//                        Loader{
//                            active: true
//                            asynchronous: false
//                            sourceComponent:
//                            ComboBox {
//                                id: _ntp
//                                font.pixelSize: 22
//                                model: [
//                                    "OFF",
//                                ]
//                                currentIndex: 0
//                                property bool selectionHappened: false
//                                popup.onVisibleChanged: {
//                                        if (popup.visible) {
//                                            // باز شدن = کلیک کاربر
//                                            dsDevice.playeSound(3)
//                                        } else {
//                                            // فقط وقتی بسته میشه بدون انتخاب
//                                            if (!selectionHappened) {
//                                                dsDevice.playeSound(3)
//                                            }
//                                            // در هر صورت ریست کنیم برای بعدی
//                                            selectionHappened = false
//                                        }
//                                    }
//                                onActivated:
//                                {
//                                    selectionHappened = true
//                                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

//                                    // ntp = _ntp.currentIndex
//                                    //  SettingsManager.setValue("datetime/ntp",ntp,"DateTime")
//                                    // Qt.callLater(datePicker.reset)
//                                    // datePickerLoader.active = false;
//                                    // datePickerLoader.active = true;
//                                }
//                                anchors.verticalCenter: parent.verticalCenter
//                            }
//                        }


//                    }



//                }
//                RowLayout {
//                    width: parent.width
//                    height: 40
//                    z: 0
//                    spacing: 40
//                    Layout.alignment: Qt.AlignLeft



//                }

            }

        }

    }

    model: VisualItemModel {

        TableModel {
            model:  setup

            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }

    }
    function tabChangeCallback() {
        if(GeneralSetting.menu.name === name && GeneralSetting.menu.opened){
            refresh()
        }
    }
    Component.onCompleted: {
        GeneralSetting.menu.currentTabChanged.connect(tabChangeCallback);
        Qt.callLater(init);
    }

}
