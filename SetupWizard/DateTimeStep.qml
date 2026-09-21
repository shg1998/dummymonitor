import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QDateTime 1.0

// ========== STEP 1: DATE & TIME ==========
Item {

    property string localeTime:SettingsManager.getValue("datetime/locale","فارسی - ایران",0,"DateTime")
    property string gregorian: SettingsManager.getValue("datetime/gregorian","Jalali",0,"DateTime")
    property int ntp: SettingsManager.getValue("datetime/ntp",0,2,"DateTime")
    property string timezone:SettingsManager.getValue("datetime/timezone","Asia/Tehran",0,"DateTime")

    property var setup
    property var timezoneList: SystemDateTime.getTimezones()
    property var calendarsList: SystemDateTime.getCalendars()
    property var locales: SystemDateTime.getLocalesList();
    property var localesSettingNames: locales.map(item => item.settingName);
    property var localesDisplayNames: locales.map(item => item.displayName);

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


    Connections {
        target: SystemDateTime
        function onUpdate() {
            Qt.callLater(refresh);
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 24

        RowLayout {
            Layout.fillWidth: true
            spacing: 32

            Text {
                text: "⌚ Date and Time"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            Loader {
                id: datePickerLoader
                Layout.fillWidth: true
                Layout.maximumWidth: 420
                active: true
                asynchronous: false
                sourceComponent: QDateTimePicker {
                    id: datePicker
                    height: 52
                    hasTimeSelection: true
                    locale: localeTime
                    calendar: gregorian
                    customColor: darkMode ? "white" : "black"
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: currentPalette.separatorMiddle
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 2
            columnSpacing: 32
            rowSpacing: 24

            Text {
                text: "⏲ Calendar"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            ComboBox {
                id: _gregorian
                Layout.fillWidth: true
                Layout.maximumWidth: 300
                font.pixelSize: 15
                implicitHeight: 48

                background: Rectangle {
                    radius: 12
                    color: _gregorian.pressed ? currentPalette.inputPressed : (_gregorian.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                    border.color: _gregorian.activeFocus ? currentPalette.inputBorderFocus : currentPalette.inputBorder
                    border.width: _gregorian.activeFocus ? 2 : 1
                }

                contentItem: Text {
                    text: _gregorian.displayText
                    font: _gregorian.font
                    color: currentPalette.textPrimary
                    verticalAlignment: Text.AlignVCenter
                    leftPadding: 16
                    rightPadding: 32
                }

                model: ["Gregorian", "Jalali", "Islamic"]
                currentIndex: model.indexOf(gregorian)

                onActivated: {
                    gregorian = _gregorian.currentText
                    SystemDateTime.setnewCalendar(gregorian)
                    SettingsManager.setValue("datetime/gregorian",gregorian,"DateTime")
                }
            }

            Text {
                text: "🌍 TimeZone"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            ComboBox {
                id: _timeZone
                Layout.fillWidth: true
                Layout.maximumWidth: 300
                font.pixelSize: 15
                implicitHeight: 48
                model: timezoneList
                currentIndex: model.indexOf(timezone)

                background: Rectangle {
                    radius: 12
                    color: _timeZone.pressed ? currentPalette.inputPressed : (_timeZone.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                    border.color: _timeZone.activeFocus ? currentPalette.inputBorderFocus : currentPalette.inputBorder
                    border.width: _timeZone.activeFocus ? 2 : 1
                }

                contentItem: Text {
                    text: _timeZone.displayText
                    font: _timeZone.font
                    color: currentPalette.textPrimary
                    verticalAlignment: Text.AlignVCenter
                    leftPadding: 16
                    rightPadding: 32
                }

                onActivated: {
                    timezone = _timeZone.currentText
                    SystemDateTime.setTimezones(timezone)
                    SettingsManager.setValue("datetime/timezone",timezone,"DateTime")
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: currentPalette.separatorMiddle
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 2
            columnSpacing: 32
            rowSpacing: 24

            Text {
                text: "⌨ Locale"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            ComboBox {
                id: _locale
                Layout.fillWidth: true
                Layout.maximumWidth: 300
                font.pixelSize: 15
                implicitHeight: 48
                model: localesDisplayNames
                currentIndex: model.indexOf(localeTime)

                background: Rectangle {
                    radius: 12
                    color: _locale.pressed ? currentPalette.inputPressed : (_locale.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                    border.color: _locale.activeFocus ? currentPalette.inputBorderFocus : currentPalette.inputBorder
                    border.width: _locale.activeFocus ? 2 : 1
                }

                contentItem: Text {
                    text: _locale.displayText
                    font: _locale.font
                    color: currentPalette.textPrimary
                    verticalAlignment: Text.AlignVCenter
                    leftPadding: 16
                    rightPadding: 32
                }

                onActivated: {
                    var settingName = localesSettingNames[currentIndex]
                    localeTime = localesDisplayNames[currentIndex]
                    SystemDateTime.setnewLocale(settingName)
                    SettingsManager.setValue("datetime/locale",localeTime,"DateTime")
                }
            }

            Text {
                text: "⚡ NTP"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                color: currentPalette.textAccent
                Layout.preferredWidth: 140
            }

            ComboBox {
                id: _ntp
                Layout.fillWidth: true
                Layout.maximumWidth: 300
                font.pixelSize: 15
                implicitHeight: 48
                model: ["OFF", "ON"]
                currentIndex: ntp

                background: Rectangle {
                    radius: 12
                    color: _ntp.pressed ? currentPalette.inputPressed : (_ntp.hovered ? currentPalette.inputHover : currentPalette.inputBackground)
                    border.color: _ntp.activeFocus ? currentPalette.inputBorderFocus : currentPalette.inputBorder
                    border.width: _ntp.activeFocus ? 2 : 1
                }

                contentItem: Text {
                    text: _ntp.displayText
                    font: _ntp.font
                    color: currentPalette.textPrimary
                    verticalAlignment: Text.AlignVCenter
                    leftPadding: 16
                    rightPadding: 32
                }

                onActivated: {
                    ntp = _ntp.currentIndex
                    SystemDateTime.setNTP(ntp)
                    SettingsManager.setValue("datetime/ntp",ntp,"DateTime")
                }
            }
        }

        Item { Layout.fillHeight: true }
    }
    Component.onCompleted: {
        Qt.callLater(init);
    }
}

