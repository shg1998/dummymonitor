import QDateTime 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQml.Models 2.1


Item {
    id: root
    objectName: "DateTime"
    property string name: "Date Time"
    property string icon: "time"
    property var tabs: ["Setup"]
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
    property string localeTime:"فارسی - ایران" //SettingsManager.getValue("datetime/locale","فارسی - ایران",Enumerations.QSETTING_TYPE_STRING,"DateTime")
    property string gregorian: "Jalali"//SettingsManager.getValue("datetime/gregorian","Jalali",Enumerations.QSETTING_TYPE_STRING,"DateTime")
    property int ntp: 0//SettingsManager.getValue("datetime/ntp",0,Enumerations.QSETTING_TYPE_INT,"DateTime")
    property string timezone:"Asia/Tehran" // SettingsManager.getValue("datetime/timezone","Asia/Tehran",Enumerations.QSETTING_TYPE_STRING,"DateTime")

    function init(){
        SystemDateTime.setnewLocale(localesSettingNames[localesDisplayNames.indexOf(localeTime)])
        SystemDateTime.setnewCalendar(gregorian)
        SystemDateTime.setNTP(ntp)
        SystemDateTime.setTimezones(timezone)
    }
    function refresh(){
        datePickerLoader.active = false;
        datePickerLoader.active = true;
    }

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
                        Text {
                            text: "Date and Time"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    Item {
                        width: 180
                        height: parent.height
                        Loader{
                            id: datePickerLoader
                            active: true
                            asynchronous: false
                            sourceComponent:
                            QDateTimePicker{
                                id: datePicker
                                width: 400
                                height: 50
                                hasTimeSelection: true
                                locale: localeTime
                                calendar: gregorian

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
                        Text {
                            text: "Calendar"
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
                                    } else {
                                        // فقط وقتی بسته میشه بدون انتخاب
                                        if (!selectionHappened) {
                                        }
                                        // در هر صورت ریست کنیم برای بعدی
                                        selectionHappened = false
                                    }
                                }
                                onActivated:
                                {
                                    selectionHappened = true

                                    gregorian = _gregorian.currentText
                                    SystemDateTime.setnewCalendar(gregorian)
                                    SettingsManager.setValue("datetime/gregorian",gregorian,"DateTime")
                                    // Qt.callLater(datePicker.reset)

                                }
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }

                    }



                    Item {
                        width: 180
                        height: parent.height
                        Text {
                            text: "TimeZone"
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
                                id: _timeZone
                                font.pixelSize: 22
                                width: 220
                                model: timezoneList
                                currentIndex: model.indexOf(timezone)
                                property bool selectionHappened: false
                                popup.onVisibleChanged: {
                                    if (popup.visible) {
                                        // باز شدن = کلیک کاربر
                                    } else {
                                        // فقط وقتی بسته میشه بدون انتخاب
                                        if (!selectionHappened) {
                                        }
                                        // در هر صورت ریست کنیم برای بعدی
                                        selectionHappened = false
                                    }
                                }
                                onActivated:
                                {
                                    selectionHappened = true

                                    timezone = _timeZone.currentText
                                    SettingsManager.setValue("datetime/timezone",timezone,"DateTime")
                                    SystemDateTime.setTimezones(_timeZone.currentText)

                                }
                                anchors.verticalCenter: parent.verticalCenter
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
                        Text {
                            text: "Locale"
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
                                id: _locale
                                font.pixelSize: 22
                                width: 350
                                model: localesDisplayNames
                                currentIndex: model.indexOf(localeTime)
                                property bool selectionHappened: false
                                popup.onVisibleChanged: {
                                    if (popup.visible) {
                                        // باز شدن = کلیک کاربر
                                    } else {
                                        // فقط وقتی بسته میشه بدون انتخاب
                                        if (!selectionHappened) {
                                        }
                                        // در هر صورت ریست کنیم برای بعدی
                                        selectionHappened = false
                                    }
                                }
                                onActivated:
                                {
                                    selectionHappened = true

                                    var settingName = localesSettingNames[currentIndex]
                                    var displayName = localesDisplayNames[currentIndex]

                                    localeTime = displayName;
                                    SystemDateTime.setnewLocale(settingName)
                                    SettingsManager.setValue("datetime/locale",localeTime,"DateTime")


                                }
                                anchors.verticalCenter: parent.verticalCenter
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
                        Text {
                            text: "NTP"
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
                                id: _ntp
                                font.pixelSize: 22
                                model: [
                                    "OFF",
                                ]
                                currentIndex: 0
                                property bool selectionHappened: false
                                popup.onVisibleChanged: {
                                    if (popup.visible) {
                                        // باز شدن = کلیک کاربر
                                    } else {
                                        // فقط وقتی بسته میشه بدون انتخاب
                                        if (!selectionHappened) {
                                        }
                                        // در هر صورت ریست کنیم برای بعدی
                                        selectionHappened = false
                                    }
                                }
                                onActivated:
                                {
                                    selectionHappened = true

                                    // ntp = _ntp.currentIndex
                                    //  SettingsManager.setValue("datetime/ntp",ntp,"DateTime")
                                    // Qt.callLater(datePicker.reset)
                                    // datePickerLoader.active = false;
                                    // datePickerLoader.active = true;
                                }
                                anchors.verticalCenter: parent.verticalCenter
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



                }

            }

        }

    }

    Component.onCompleted: {
        Qt.callLater(init);
    }

}
