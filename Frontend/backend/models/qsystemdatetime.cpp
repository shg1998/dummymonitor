#include "qsystemdatetime.h"
#include "qtconcurrentrun.h"
#include <QDebug>
#include <QTimerEvent>
#include <QDateTime>
#include <QTimeZone>
#include <QProcess>


QSystemDateTime::QSystemDateTime(QObject *parent) : QObject(parent)
{
    startTimer(1000);

}
void QSystemDateTime::setnewLocale(const QString &newLocale) {
    QtConcurrent::run([this, newLocale]() {
        this->locale = QLocale(newLocale);
        emit update();
    });
}

void QSystemDateTime::setnewCalendar(const QString &newCalendar) {
    QtConcurrent::run([this, newCalendar]() {
        this->calendar = QCalendar(newCalendar);
        emit update();
    });
}

void QSystemDateTime::setNTP(const int &ntp)
{
    switch (ntp) {
    case 0:
        QtConcurrent::run([enable=false]() {
            QStringList arguments;
            arguments << "timedatectl" << "set-ntp" << (enable ? "true" : "false");
            QProcess::execute("sudo", arguments);
        });
        break;

    }
    emit update();
}

void QSystemDateTime::setDateTime( int year,  int month,  int day,  int hour,  int minute)
{
    QtConcurrent::run([=]() {
        QDate gregorianDate  =  localeToGregorianDate(year,month,day);
        QTime selectedTime = QTime(hour,minute);

        QDateTime dateTime(gregorianDate, selectedTime);

        QString formattedDate = dateTime.toString("yyyy-MM-dd hh:mm:ss");


        QProcess::execute("sudo", QStringList() << "date" << "-s" << formattedDate);
        QProcess::execute("sudo", QStringList() << "hwclock" << "--systohc" << "--utc");

        emit update();
    });


}
QStringList QSystemDateTime::getTimezones() {
    QFuture<QStringList> future = QtConcurrent::run([]() {
        QProcess process;
        process.start("timedatectl", QStringList() << "list-timezones");
        process.waitForFinished();
        QString output = process.readAllStandardOutput();
        return output.split("\n", Qt::SkipEmptyParts);
    });

    future.waitForFinished();  // فقط برای دیباگ، در UI نباید استفاده شود
    return future.result();
}

void QSystemDateTime::setTimezones(const QString &timeZone)
{

    QtConcurrent::run([=]() {
        QProcess::execute("sudo", QStringList() << "timedatectl" << "set-timezone" << timeZone);

        QProcess::execute("sudo", QStringList() << "hwclock" << "--systohc" << "--utc");

        emit update();
    });

}

QVariantList QSystemDateTime::getLocalesList()
{

    QFuture<QVariantList> futureResult = QtConcurrent::run([]() -> QVariantList {

            QList<QLocale> locales = QLocale::matchingLocales(
                        QLocale::AnyLanguage,
                        QLocale::AnyScript,
                        QLocale::AnyCountry);

            QVariantList localeList;

            QList<QLocale::Country> allowedCountries = {
                QLocale::Iran,
                QLocale::Germany,
                QLocale::UnitedKingdom,
                QLocale::UnitedStates,
                QLocale::SaudiArabia,
                QLocale::Afghanistan,
                QLocale::Russia,
                QLocale::Turkey
            };

            for (const QLocale &locale : locales) {

                if (!allowedCountries.contains(locale.country()))
                    continue;

                QString nativeLang = locale.nativeLanguageName().trimmed();
                QString nativeCountry = locale.nativeCountryName().trimmed();

                if (nativeLang.isEmpty() || nativeCountry.isEmpty())
                    continue;

                QVariantMap map;
                map["settingName"] = locale.name();        // مثلا fa_IR
                map["displayName"] = nativeLang + " - " + nativeCountry;

                localeList.append(map);
            }

            return localeList;
        });

        futureResult.waitForFinished();
        return futureResult.result();

}

QStringList QSystemDateTime::getCalendars()
{
    QFuture<QStringList> future = QtConcurrent::run([]() -> QStringList {
        return QCalendar::availableCalendars();
    });

    future.waitForFinished();

    return future.result();
}
void QSystemDateTime::timerEvent(QTimerEvent *event)
{
    setTimerId(event->timerId());
    m_current=QDateTime::currentDateTime();
    setCurrentDateTime(m_current.toString(format()));
}

void QSystemDateTime::classBegin(){}

void QSystemDateTime::componentComplete(){}

QSystemDateTime::~QSystemDateTime()
{
    killTimer(TimerId());
}

const QString &QSystemDateTime::format() const
{
    return m_format;
}

void QSystemDateTime::setFormat(const QString &newFormat)
{
    m_format = newFormat;
}

void QSystemDateTime::setCurrentDateTime(QString currentDateTime)
{
    m_currentDateTime = currentDateTime;
    Q_EMIT currentDateTimeChanged(m_currentDateTime);
}

int QSystemDateTime::TimerId() const
{
    return m_TimerId;
}

void QSystemDateTime::setTimerId(int newTimerId)
{
    m_TimerId = newTimerId;
}

const QString &QSystemDateTime::currentDateTime() const
{
    return m_currentDateTime;
}

QString QSystemDateTime::getTimeState() const
{
    return m_currentDateTime.right(2);  // Extract the last two characters for AM/PM
}

int QSystemDateTime::getSecond() const
{
    return QDateTime::currentDateTime().time ().second ();
}

QString QSystemDateTime::getTime() const
{
    return m_current.time ().toString ("hh:mm");
}

QStringList QSystemDateTime::getDate() const
{
    QFuture<QStringList> futureResult = QtConcurrent::run(
                this, &QSystemDateTime::dateToLocalDateString,
                m_current.date().year(), m_current.date().month(), m_current.date().day()
                );


    return futureResult.result();
}
QStringList QSystemDateTime::getDate(const QDateTime &dateTime) const
{
    QFuture<QStringList> futureResult = QtConcurrent::run(
                this, &QSystemDateTime::dateToLocalDateString,
                dateTime.date().year(), dateTime.date().month(), dateTime.date().day()
                );

    return futureResult.result();
}
const QLocale &QSystemDateTime::getLocale() const
{
    return locale;
}

void QSystemDateTime::setLocale(const QLocale &newLocale)
{
    locale = newLocale;
    emit localeChanged();
}

const QCalendar &QSystemDateTime::getCalendar() const
{
    return calendar;
}

void QSystemDateTime::setCalendar(const QCalendar &newCalendar)
{
    calendar = newCalendar;
    emit calendarChanged();
}

const QString QSystemDateTime::getLocaleText() const
{
    return this->locale.languageToString(this->locale.language());
}

void QSystemDateTime::setLocaleText(const QString &newLocaleString)
{
    this->setLocale(QLocale(newLocaleString));
}

const QString QSystemDateTime::getCalendarText() const
{
    return this->calendar.name();
}

void QSystemDateTime::setCalnedarText(const QString &newCalendarString)
{
    this->setCalendar(QCalendar(newCalendarString));
}

QStringList QSystemDateTime::getLongWeekDaysName()
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this]() {
        QStringList weekDays;
        for(int i=1; i<=7; i++)
        {
            weekDays << this->calendar.weekDayName(this->locale,i,QLocale::LongFormat);
        }
        return this->shiftListForFirstdayOfWeek(weekDays);
    });
    return futureResult.result();
}

QStringList QSystemDateTime::getShortWeekDaysName()
{
    QFuture<QStringList> futureResult =  QtConcurrent::run([this]() {
        QStringList weekDays;
        for(int i=1; i<=7; i++)
        {
            weekDays << this->calendar.weekDayName(this->locale,i,QLocale::ShortFormat);
        }
        return this->shiftListForFirstdayOfWeek(weekDays);
    });
    return futureResult.result();
}

QStringList QSystemDateTime::getNarrowWeekDaysName()
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this]() {
        QStringList weekDays;
        for(int i=1; i<=7; i++)
        {
            weekDays << this->calendar.weekDayName(this->locale,i,QLocale::NarrowFormat);
        }
        return this->shiftListForFirstdayOfWeek(weekDays);
    });
    return futureResult.result();
}

QStringList QSystemDateTime::getLongMonthsName()
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this]() {
        QStringList months;
        for(int i=1; i<= this->calendar.maximumMonthsInYear(); i++)
        {
            months << this->calendar.monthName(this->locale,i,QLocale::LongFormat);
        }
        return months;
    });
    return futureResult.result();
}

QStringList  QSystemDateTime::getShortMonthsName()
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this]() {
        QStringList months;
        for(int i=1; i<= this->calendar.maximumMonthsInYear(); i++)
        {
            months << this->calendar.monthName(this->locale,i,QLocale::ShortFormat);
        }
        return months;
    });
    return futureResult.result();
}

QStringList QSystemDateTime::getNarrowMonthsName()
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this]() {
        QStringList months;
        for(int i=1; i<= this->calendar.maximumMonthsInYear(); i++)
        {
            months << this->calendar.monthName(this->locale,i,QLocale::NarrowFormat);
        }
        return months;
    });
    return futureResult.result();
}

QStringList QSystemDateTime::getAvailableCalendars()
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this]() {
        return QCalendar::availableCalendars();
    });
    return futureResult.result();
}

QStringList QSystemDateTime::getGridDaysOfMonth(int year, int month)
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this,year,month]() {
        QStringList grid;
        QDate date(year,month,1,this->calendar);

        int maxWeekInMonth = (this->calendar.dayOfWeek(date)+abs(shiftAmountForFirstDayOfWeek())<5?5:6);

        for (int i=1, day=0; i <= (maxWeekInMonth*7); i++)
        {
            if(i >= this->calendar.dayOfWeek(date) && day<this->calendar.daysInMonth(month,year) )
                grid << QString::number(++day);
            else grid << "0";
        }

        grid = this->shiftListForFirstdayOfWeek(grid);

        if(grid[0] == "0" && grid[6]=="0")
            grid.erase(grid.begin(), grid.begin() + 7);

        while(grid.last()=="0")
            grid.takeLast();

        return grid;
    });
    return futureResult.result();
}

QString QSystemDateTime::getCurrentLocalDateString()const
{
    QFuture<QString> futureResult = QtConcurrent::run([this]() {
        QDate currentDate(QDate::currentDate());
        return currentDate.toString(this->locale.dateFormat(),this->calendar);
    });

    return futureResult.result();
}

QString QSystemDateTime::getCurrentLocalDateTimeString()
{
    QFuture<QString> futureResult = QtConcurrent::run([this]() {
        QDateTime currentDate(QDateTime::currentDateTime());
        return currentDate.toString(this->locale.dateTimeFormat(),this->calendar);
    });

    return futureResult.result();
}

QStringList QSystemDateTime::dateToLocalDateString(int year, int month, int day)const
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this, year, month,day]() {
        QDate date(year,month,day);

        QStringList convertedDate = date.toString("yyyy-MM-dd", this->calendar).split("-");

        convertedDate.append(this->calendar.weekDayName(this->locale,this->calendar.dayOfWeek(date)));
        convertedDate.append(this->calendar.monthName(this->locale,convertedDate[1].toInt(),convertedDate[0].toInt()));

        return  convertedDate;
    });

    return futureResult.result();
}
QString QSystemDateTime::dateStringToLocalString(const QString& dateString,
                                                 const QString& inputFormat,
                                                 const QString& outputFormat) const
{
    QDateTime date = QDateTime::fromString(dateString, inputFormat);
    if (!date.isValid())
        return QString("Invalid date");

    return date.toString(outputFormat, this->calendar);
}


QDate QSystemDateTime::localeToGregorianDate(int localeYear, int localeMonth, int localeDay) const
{
    QFuture<QDate> futureResult = QtConcurrent::run([this, localeYear, localeMonth,localeDay]() mutable  {

        if(localeDay == 0)
        {
            localeDay = this->calendar.daysInMonth(localeMonth);
            localeMonth--;
        }

        if(localeMonth == 0)
        {
            localeMonth = this->calendar.monthsInYear(localeYear);
            localeYear--;
        }

        if(localeDay > this->calendar.daysInMonth(localeMonth))
        {
            localeDay = 1;
            localeMonth++;
        }


        if(localeMonth > this->calendar.monthsInYear(localeYear))
        {
            localeMonth = 1;
            localeYear++;
        }

        QDate date(localeYear,localeMonth,localeDay,this->calendar);

        return date;
    });

    return futureResult.result();
}

int QSystemDateTime::shiftAmountForFirstDayOfWeek()
{
    int shift;
    switch (this->locale.firstDayOfWeek()) {
    case Qt::Monday:
        shift = 0;
        break;
    case Qt::Tuesday:
        shift = 1;
        break;
    case Qt::Wednesday:
        shift = 2;
        break;
    case Qt::Thursday:
        shift = 3;
        break;
    case Qt::Friday:
        shift = 4;
        break;
    case Qt::Saturday:
        shift = -2;
        break;
    case Qt::Sunday:
        shift = -1;
        break;
    }
    return shift;
}

QStringList QSystemDateTime::shiftListForFirstdayOfWeek(QStringList list)
{
    QFuture<QStringList> futureResult = QtConcurrent::run([this, list = std::move(list)]() mutable {
        for (int i = 0; i < abs(this->shiftAmountForFirstDayOfWeek()); i++)
        {
            list.insert(0, list.takeLast());
        }
        return list;
    });

    return futureResult.result();

}


