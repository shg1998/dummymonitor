import QDateTime 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root

    property string locale
    property string calendar

    property string placeholderText: ""
    property string selectedDateText: ""
    property color primaryColor
    property string dateTimeFormat: "yyyy ddd MMMM - hh:mm "

    property date selectedDate
    property date minDate
    property date maxDate

    property bool hasTimeSelection: false

    // Cache for performance
    property var monthsNameCache: null
    property var weekDaysNameCache: null

    function reset() {
        let tempDate = new Date();

        root.selectedDate = tempDate;
        root.selectedDateText = '';

        // Cache months and weekdays to avoid repeated calls
        if (!monthsNameCache) {
            monthsNameCache = SystemDateTime.getShortMonthsName();
        }
        if (!weekDaysNameCache) {
            weekDaysNameCache = SystemDateTime.getNarrowWeekDaysName();
        }

        Qt.callLater(() => {
                         listMonthsName.model = monthsNameCache;
                     });

        Qt.callLater(() => {
                         listYearName.initializeYearModel();
                     });

        Qt.callLater(() => {
                         dateTimeDialog.tempSelectedDate = tempDate;
                     });

        Qt.callLater(() => {
                         placeholderText = ("%1 %2 %3 %4 - %5:%6")
                         .arg(headerRect.selectedDayWeekName)
                         .arg(headerRect.selectedDay)
                         .arg(headerRect.selectedMonthName)
                         .arg(headerRect.selectedYear)
                         .arg(dateTimeDialog.tempSelectedDate.getHours().toString().replace(/^(\d)$/, '0$1'))
                         .arg(dateTimeDialog.tempSelectedDate.getMinutes().toString().replace(/^(\d)$/, '0$1'))
                     });
    }

    Rectangle {
        color: "transparent"
        anchors.fill: parent
        radius: 10
        border {
            width: 1
            color: "#CDCDCD"
        }
    }

    QText {
        text: root.selectedDateText !== "" ? root.selectedDateText
                                           : root.placeholderText
        width: parent.width
        height: parent.height
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Qt.ElideRight
    }

    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: {

            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

            dateTimeDialog.open()
        }
    }

    Dialog {
        id: dateTimeDialog

        modal: true
        width: 350
        height: 400
        bottomPadding: 0
        topPadding: 0

        anchors {
            centerIn: parent
        }

        property bool isTimeSelection: false
        property bool isMinuteSelction: false

        property date tempSelectedDate: root.selectedDate.toString() !== "Invalid Date" ? new Date(root.selectedDate)
                                                                                        : new Date();

        onTempSelectedDateChanged: {
            if (minDate.toString() !== "Invalid Date" && minDate > tempSelectedDate)
                tempSelectedDate = minDate;
            else if (maxDate.toString() !== "Invalid Date" && maxDate < tempSelectedDate)
                tempSelectedDate = maxDate;
        }

        function setLocaleDate(localeYear, localeMonth, localeDay) {
            var GregorianDate = SystemDateTime.localeToGregorianDate(localeYear, localeMonth, localeDay)
            dateTimeDialog.tempSelectedDate = new Date(GregorianDate)
        }

        function isDateInRange(gregorianDate) {
            var minDate = root.minDate
            var maxDate = root.maxDate

            if (dateTimeDialog.isTimeSelection === false) {
                minDate = new Date(minDate.setHours(0, 0, 0, 0))
                maxDate = new Date(maxDate.setHours(23, 59, 59, 0))
            }

            if (minDate.toString() !== "Invalid Date" && maxDate.toString() !== "Invalid Date")
                return minDate <= gregorianDate && gregorianDate <= maxDate
            if (minDate.toString() !== "Invalid Date")
                return minDate <= gregorianDate
            else if (maxDate.toString() !== "Invalid Date")
                return gregorianDate <= maxDate

            return true
        }

        header: Pane {
            id: headerRect

            property var selectedDateString: SystemDateTime.calendar !== "" ? SystemDateTime.dateToLocalDateString(dateTimeDialog.tempSelectedDate.getFullYear(),
                                                                                                                   dateTimeDialog.tempSelectedDate.getMonth() + 1,
                                                                                                                   dateTimeDialog.tempSelectedDate.getDate()
                                                                                                                   )
                                                                            : []

            property int selectedYear: Number(selectedDateString[0]) || 0;
            property int selectedMonth: Number(selectedDateString[1]) || 0;
            property int selectedDay: Number(selectedDateString[2]) || 0;

            property string selectedDayWeekName: selectedDateString[3] || "";
            property string selectedMonthName: selectedDateString[4] || "";


            height: 70
            padding: 0
            background: Rectangle {
                color: root.primaryColor
            }

            ColumnLayout {
                visible: enabled
                enabled: !dateTimeDialog.isTimeSelection
                layoutDirection: Qt.locale(SystemDateTime.locale).textDirection

                anchors {
                    fill: parent
                    margins: 10
                }

                Label {
                    text: headerRect.selectedYear
                    horizontalAlignment: Text.AlignHCenter
                }
                Label {
                    text: ("%1 %2 %3").arg(headerRect.selectedDayWeekName)
                    .arg(headerRect.selectedDay)
                    .arg(headerRect.selectedMonthName)

                    horizontalAlignment: Text.AlignHCenter
                }
            }

            RowLayout {
                visible: enabled
                enabled: dateTimeDialog.isTimeSelection

                anchors {
                    centerIn: parent
                }

                ButtonGroup { id: groupTime }

                Button {
                    text: dateTimeDialog.tempSelectedDate.getHours().toString().replace(/^(\d)$/, '0$1')
                    flat: true
                    checkable: true
                    checked: !dateTimeDialog.isMinuteSelction
                    ButtonGroup.group: groupTime

                    font {
                        pixelSize: 14
                        bold: true
                    }

                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dateTimeDialog.isMinuteSelction = false
                    }
                }
                Label {
                    id: colonLbl
                    text: ":"
                    font {
                        pixelSize: 14
                        bold: true
                    }
                }
                Button {
                    text: dateTimeDialog.tempSelectedDate.getMinutes().toString().replace(/^(\d)$/, '0$1')
                    flat: true
                    checkable: true
                    checked: dateTimeDialog.isMinuteSelction
                    ButtonGroup.group: groupTime
                    font {
                        pixelSize: 14
                        bold: true
                    }
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dateTimeDialog.isMinuteSelction = true
                    }
                }
            }
        }

        Popup {
            id: monthSelectorPopup

            x: (monthTxt.width - width) / 2
            y: monthTxt.height
            parent: monthTxt
            width: 120
            height: 300
            enabled: !dateTimeDialog.isTimeSelection

            Flickable {
                anchors.fill: parent
                clip: true
                contentHeight: column.height

                Column {
                    id: column
                    width: parent.width
                    spacing: 5

                    Repeater {
                        id: listMonthsName
                        model: root.monthsNameCache || []
                        delegate: Button {
                            text: modelData
                            enabled: dateTimeDialog.isDateInRange(SystemDateTime.localeToGregorianDate(headerRect.selectedYear, index + 1, headerRect.selectedDay))
                            height: 60
                            width: parent.width
                            flat: !highlighted
                            highlighted: text === headerRect.selectedMonthName
                            contentItem: Text {
                                text: modelData
                                font.family: "KalamehWeb_Regular"
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: Text.AlignHCenter
                            }
                            onClicked: {

                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                dateTimeDialog.setLocaleDate(headerRect.selectedYear,
                                                             index + 1,
                                                             headerRect.selectedDay
                                                             )
                                monthSelectorPopup.close()
                            }
                        }
                    }
                }
            }
        }

        Popup {
            id: yearSelectorPopup

            x: (yearTxt.width - width) / 2
            y: yearTxt.height
            parent: yearTxt
            width: 100
            height: 300
            enabled: !dateTimeDialog.isTimeSelection

            Flickable {
                id: yearflickable
                anchors.fill: parent
                clip: true
                contentHeight: yearColumn.height

                Column {
                    id: yearColumn
                    width: parent.width
                    spacing: 5

                    Repeater {
                        id: listYearName
                        model: ListModel {}

                        property int currentBaseYear: -1
                        property bool isInitialized: false

                        // بهینه‌سازی: فقط یک بار مدل رو مقداردهی کن
                        function initializeYearModel() {
                            if (isInitialized && currentBaseYear === headerRect.selectedYear) {
                                return; // اگر قبلاً مقداردهی شده و سال تغییر نکرده، هیچ کاری انجام نده
                            }

                            let baseYear = headerRect.selectedYear;
                            currentBaseYear = baseYear;

                            model.clear();

                            // کاهش رنج سال از 200 به 50 سال برای بهبود performance
                            for (let i = baseYear - 25; i <= baseYear + 25; i++) {
                                model.append({"year": i});
                            }

                            // تنظیم لیست روی سال جاری
                            let selectedIndex = 25; // سال انتخاب‌شده در وسط لیست
                            Qt.callLater(() => {
                                             yearflickable.contentY = selectedIndex * 65;
                                         });

                            isInitialized = true;
                        }

                        // بهینه‌سازی: فقط وقتی popup باز میشه مدل رو آپدیت کن
                        Component.onCompleted: {
                            yearSelectorPopup.aboutToShow.connect(initializeYearModel);
                        }

                        delegate: Button {
                            text: model.year
                            enabled: dateTimeDialog.isDateInRange(
                                         SystemDateTime.localeToGregorianDate(Number(text),
                                                                              headerRect.selectedMonth,
                                                                              headerRect.selectedDay)
                                         )
                            height: 60
                            width: parent.width
                            flat: !highlighted
                            highlighted: Number(text) === headerRect.selectedYear
                            onClicked: {

                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                dateTimeDialog.setLocaleDate(Number(text), headerRect.selectedMonth, headerRect.selectedDay)
                                yearSelectorPopup.close()
                            }
                        }
                    }
                }
            }
        }

        Flow {
            anchors.fill: parent

            Flow {
                id: dateSelectionItem

                width: parent.width
                height: parent.height - btnsLayout.height
                enabled: !dateTimeDialog.isTimeSelection
                visible: enabled
                spacing: 5
                topPadding: 5

                RowLayout {
                    id: dateRow
                    width: parent.width
                    height: 30
                    layoutDirection: Qt.locale(SystemDateTime.locale).textDirection

                    RoundButton {
                        text: dateRow.layoutDirection === Qt.RightToLeft ? ">" : "<"
                        flat: true
                        highlighted: true
                        font {
                            bold: true
                        }
                        enabled: dateTimeDialog.isDateInRange(SystemDateTime.localeToGregorianDate(headerRect.selectedYear,
                                                                                                   headerRect.selectedMonth - 1,
                                                                                                   headerRect.selectedDay
                                                                                                   ))
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            dateTimeDialog.setLocaleDate(headerRect.selectedYear,
                                                         headerRect.selectedMonth - 1,
                                                         headerRect.selectedDay
                                                         )
                        }
                    }

                    RoundButton {
                        id: monthTxt
                        text: headerRect.selectedMonthName
                        Layout.fillWidth: true
                        flat: true
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            monthSelectorPopup.open()
                        }
                    }

                    RoundButton {
                        id: yearTxt
                        text: headerRect.selectedYear
                        flat: true
                        Layout.fillWidth: true
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            yearSelectorPopup.open()
                        }
                    }

                    RoundButton {
                        text: dateRow.layoutDirection === Qt.RightToLeft ? "<" : ">"
                        flat: true
                        highlighted: true
                        LayoutMirroring.enabled: true
                        enabled: dateTimeDialog.isDateInRange(SystemDateTime.localeToGregorianDate(headerRect.selectedYear,
                                                                                                   headerRect.selectedMonth + 1,
                                                                                                   headerRect.selectedDay
                                                                                                   ))
                        font {
                            bold: true
                        }
                        onClicked: {

                            dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                            dateTimeDialog.setLocaleDate(headerRect.selectedYear,
                                                         headerRect.selectedMonth + 1,
                                                         headerRect.selectedDay
                                                         )
                        }
                    }
                }

                RowLayout {
                    width: parent.width
                    height: 50
                    layoutDirection: Qt.locale(SystemDateTime.locale).textDirection
                    Repeater {
                        model: root.weekDaysNameCache || []
                        delegate: Text {
                            text: modelData
                            color: root.primaryColor
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font {
                                pixelSize: 13
                                bold: true
                            }
                        }
                    }
                }

                GridLayout {
                    width: parent.width
                    columns: 7
                    height: 175
                    layoutDirection: Qt.locale(SystemDateTime.locale).textDirection

                    Repeater {
                        model: SystemDateTime.getGridDaysOfMonth(headerRect.selectedYear, headerRect.selectedMonth)
                        delegate: RoundButton {
                            property date gregorianDate: SystemDateTime.localeToGregorianDate(headerRect.selectedYear, headerRect.selectedMonth, Number(modelData))
                            text: modelData === "0" ? "" : modelData
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            flat: !highlighted
                            highlighted: Number(modelData) === headerRect.selectedDay

                            font {
                                pixelSize: 12
                            }
                            background: Rectangle {
                                color: highlighted ? root.primaryColor : "transparent"
                                radius: 20
                            }

                            enabled: {
                                if (modelData !== "0") {
                                    return dateTimeDialog.isDateInRange(gregorianDate)
                                }
                                else
                                    return false
                            }

                            onClicked: {

                                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                dateTimeDialog.tempSelectedDate = new Date(gregorianDate)
                            }
                        }
                    }
                }
            }

            Item {
                id: timeSelctionItem

                width: parent.width
                height: parent.height - btnsLayout.height
                enabled: dateTimeDialog.isTimeSelection
                visible: enabled

                Item {
                    id: clockPlate
                    enabled: !dateTimeDialog.isMinuteSelction
                    visible: enabled
                    anchors.centerIn: parent
                    height: Math.min(timeSelctionItem.width, timeSelctionItem.height)
                    width: height

                    // بهینه‌سازی: کاهش تعداد نقطه‌ها از 60 به 12 برای ساعت
                    Repeater {
                        model: 12
                        Item {
                            x: clockPlate.width / 2
                            y: 0
                            height: clockPlate.height / 2
                            rotation: index * 30
                            transformOrigin: Item.Bottom
                            Rectangle {
                                height: clockPlate.height * 0.02
                                width: height
                                radius: width / 2
                                color: "gray"
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.top
                                anchors.topMargin: 4
                            }
                        }
                    }

                    Repeater {
                        model: 24
                        Item {
                            id: hourContainer

                            property int hour: index

                            enabled: !dateTimeDialog.isMinuteSelction
                            visible: enabled
                            x: clockPlate.width / 2
                            y: 0
                            height: clockPlate.height / 2
                            rotation: index * 30
                            transformOrigin: Item.Bottom

                            RoundButton {
                                x: 0
                                y: hourContainer.hour >= 12 ? clockPlate.height * 0.10
                                                            : clockPlate.height * 0.01
                                width: 40
                                height: width
                                text: String(hourContainer.hour).replace(/^(\d)$/, '0$1')
                                rotation: 360 - index * 30
                                flat: !highlighted
                                highlighted: Number(hourContainer.hour) === dateTimeDialog.tempSelectedDate.getHours()
                                enabled: dateTimeDialog.isDateInRange(new Date(dateTimeDialog.tempSelectedDate.setHours(hourContainer.hour)))

                                anchors {
                                    horizontalCenter: parent.horizontalCenter
                                }
                                font {
                                    pixelSize: hourContainer.hour >= 12 ? 12 : 14
                                }
                                onClicked: {

                                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                    dateTimeDialog.tempSelectedDate = new Date(dateTimeDialog.tempSelectedDate.setHours(Number(hourContainer.hour)))
                                    dateTimeDialog.isMinuteSelction = true
                                }
                            }
                        }
                    }
                }

                Item {
                    id: minutesPlate

                    enabled: dateTimeDialog.isMinuteSelction
                    visible: enabled
                    anchors.centerIn: parent
                    height: Math.min(timeSelctionItem.width, timeSelctionItem.height)
                    width: height

                    // بهینه‌سازی: فقط دقیقه‌های قابل تقسیم بر 5 رو نمایش بده
                    Repeater {
                        model: 12 // فقط 12 دقیقه (0, 5, 10, ..., 55)
                        Item {
                            id: minuteContainer
                            property int minute: index * 5

                            x: clockPlate.width / 2
                            y: 0
                            height: clockPlate.height / 2
                            rotation: minute * 6
                            transformOrigin: Item.Bottom

                            Rectangle {
                                height: clockPlate.height * 0.02
                                width: height
                                radius: width / 2
                                color: "gray"
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.top
                                anchors.topMargin: 4
                            }

                            RoundButton {
                                x: 0
                                y: clockPlate.height * 0.01
                                width: 40
                                height: width
                                text: minuteContainer.minute.toString().replace(/^(\d)$/, '0$1')
                                rotation: 360 - minute * 6
                                flat: !highlighted
                                highlighted: Number(minuteContainer.minute) === dateTimeDialog.tempSelectedDate.getMinutes()

                                enabled: dateTimeDialog.isDateInRange(new Date(dateTimeDialog.tempSelectedDate.setMinutes(minuteContainer.minute)))

                                anchors {
                                    horizontalCenter: parent.horizontalCenter
                                }
                                font {
                                    pixelSize: 14
                                }
                                onClicked: {

                                    dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                                    dateTimeDialog.tempSelectedDate = new Date(dateTimeDialog.tempSelectedDate.setMinutes(Number(minuteContainer.minute)))
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    anchors.centerIn: parent
                    height: clockPlate.height * 0.05
                    width: height
                    radius: width / 2
                    color: root.primaryColor
                }

                Item {
                    id: minuteNeedle

                    property int value: dateTimeDialog.tempSelectedDate.getMinutes()
                    property int granularity: 60

                    rotation: 360 / granularity * (value % granularity)
                  //  antialiasing: true

                    anchors {
                        top: clockPlate.top
                        bottom: clockPlate.bottom
                        horizontalCenter: parent.horizontalCenter
                    }

                    Rectangle {
                        width: 2
                        height: minuteNeedle.height * 0.35
                        color: !dateTimeDialog.isMinuteSelction ? "gray" : root.primaryColor
                     //   antialiasing: true

                        anchors {
                            horizontalCenter: minuteNeedle.horizontalCenter
                            bottom: minuteNeedle.verticalCenter
                        }
                    }
                }

                Item {
                    id: hourNeedle

                    property int value: dateTimeDialog.tempSelectedDate.getHours()
                    property int valueminute: 0
                    property int granularity: 12

                    rotation: 360 / granularity * (value % granularity) + 360 / granularity * (valueminute / 60)
                  //  antialiasing: true

                    anchors {
                        top: clockPlate.top
                        bottom: clockPlate.bottom
                        horizontalCenter: parent.horizontalCenter
                    }

                    Rectangle {
                        width: 2
                        height: hourNeedle.height * 0.25
                        color: dateTimeDialog.isMinuteSelction ? "gray" : root.primaryColor
                        anchors {
                            horizontalCenter: hourNeedle.horizontalCenter
                            bottom: hourNeedle.verticalCenter
                        }
                      //  antialiasing: true
                    }
                }
            }

            RowLayout {
                id: btnsLayout
                width: parent.width
                height: 50
                layoutDirection: Qt.locale(SystemDateTime.locale).textDirection

                RoundButton {
                    text: dateTimeDialog.isTimeSelection ? qsTr("Back")+ mytrans.emptyString
                                                         : qsTr("Cancel")+ mytrans.emptyString
                    flat: true
                    Layout.fillWidth: true
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        if (hasTimeSelection === true && dateTimeDialog.isTimeSelection) {
                            dateTimeDialog.isTimeSelection = false
                        }
                        else
                            dateTimeDialog.close()
                    }
                }

                RoundButton {
                    id: nowBtn
                    text: dateTimeDialog.isTimeSelection ? qsTr("Now")+ mytrans.emptyString
                                                         : qsTr("Today")+ mytrans.emptyString
                    flat: true
                    Layout.fillWidth: true
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        dateTimeDialog.tempSelectedDate = new Date()
                    }
                }

                RoundButton {
                    text: qsTr("Ok")+ mytrans.emptyString
                    flat: true
                    Layout.fillWidth: true
                    onClicked: {

                        dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                        if (hasTimeSelection === false) {
                            root.selectedDate = dateTimeDialog.tempSelectedDate
                            root.selectedDateText = ("%1 %2 %3 %4")
                            .arg(headerRect.selectedDayWeekName)
                            .arg(headerRect.selectedDay)
                            .arg((headerRect.selectedMonthName))
                            .arg(headerRect.selectedYear)

                            dateTimeDialog.close()
                        }
                        else if (dateTimeDialog.isTimeSelection === true) {
                            root.selectedDate = dateTimeDialog.tempSelectedDate
                            root.selectedDateText = ("%1 %2 %3 %4 - %5:%6")
                            .arg(headerRect.selectedDayWeekName)
                            .arg(headerRect.selectedDay)
                            .arg((headerRect.selectedMonthName))
                            .arg(headerRect.selectedYear)
                            .arg(dateTimeDialog.tempSelectedDate.getHours().toString().replace(/^(\d)$/, '0$1'))
                            .arg(dateTimeDialog.tempSelectedDate.getMinutes().toString().replace(/^(\d)$/, '0$1'))

                            dateTimeDialog.close()

                            SystemDateTime.setDateTime(headerRect.selectedYear,
                                                       headerRect.selectedMonth,
                                                       headerRect.selectedDay,
                                                       dateTimeDialog.tempSelectedDate.getHours().toString().replace(/^(\d)$/, '0$1'),
                                                       dateTimeDialog.tempSelectedDate.getMinutes().toString().replace(/^(\d)$/, '0$1')
                                                       )
                        }
                        else {
                            dateTimeDialog.isTimeSelection = true
                        }
                    }
                }
            }
        }
    }
}
