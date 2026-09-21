#ifndef QSYSTEMDATETIME_H
#define QSYSTEMDATETIME_H

#include <QObject>
#include <QQmlParserStatus>
#include <QDateTime>
#include <QDate>
#include <QObject>
#include <QLocale>
#include <QCalendar>
#include <QDateTime>

class QSystemDateTime : public QObject, public QQmlParserStatus
{
    Q_OBJECT
    Q_PROPERTY(QString currentDateTime READ currentDateTime NOTIFY currentDateTimeChanged)
    Q_INTERFACES(QQmlParserStatus)

    QLocale locale;
    QCalendar calendar;

    Q_PROPERTY(QString locale READ getLocaleText WRITE setLocaleText NOTIFY localeChanged)
    Q_PROPERTY(QString calendar READ getCalendarText WRITE setCalnedarText NOTIFY calendarChanged)


public:
    static QSystemDateTime* instance() {
        static QSystemDateTime *instance = nullptr;
        if (!instance) {
            instance = new QSystemDateTime();
        }
        return instance;
    }

    // متد برای حذف شیء Singleton (در صورت نیاز)
    static void deleteInstance() {
        delete instance();
    }

    explicit QSystemDateTime(QObject *parent = nullptr);
    ~QSystemDateTime();

    int TimerId() const;
    void setTimerId(int newTimerId);
    const QString &currentDateTime() const;
    const QString &format() const;
    void setFormat(const QString &newFormat);

    const QLocale &getLocale() const;
    void setLocale(const QLocale &newLocale);

    const QCalendar &getCalendar() const;
    void setCalendar(const QCalendar &newCalendar);

    const QString getLocaleText() const;
    void setLocaleText(const QString &newLocaleString);

    const QString getCalendarText() const;
    void setCalnedarText(const QString &newCalendarString);


    Q_INVOKABLE QString getTimeState() const;
    Q_INVOKABLE int getSecond() const;
    Q_INVOKABLE QString getTime() const;
    Q_INVOKABLE QStringList getDate() const;
    Q_INVOKABLE QStringList getDate(const QDateTime &dateTime)const;


    Q_INVOKABLE QStringList getLongWeekDaysName();
    Q_INVOKABLE QStringList getShortWeekDaysName();
    Q_INVOKABLE QStringList getNarrowWeekDaysName();

    Q_INVOKABLE QStringList getLongMonthsName();
    Q_INVOKABLE QStringList  getShortMonthsName();
    Q_INVOKABLE QStringList getNarrowMonthsName();

    Q_INVOKABLE QStringList getAvailableCalendars();

    Q_INVOKABLE QStringList getGridDaysOfMonth(int year, int month);

    Q_INVOKABLE QString getCurrentLocalDateString()const;
    Q_INVOKABLE QString getCurrentLocalDateTimeString();

    Q_INVOKABLE QStringList dateToLocalDateString(int year, int month, int day)const;
    Q_INVOKABLE QString dateStringToLocalString(const QString& dateString,
                                                const QString& inputFormat,
                                                const QString& outputFormat) const;

    Q_INVOKABLE QDate localeToGregorianDate(int localeYear, int localeMonth, int localeDay)const;

    Q_INVOKABLE int shiftAmountForFirstDayOfWeek();
    Q_INVOKABLE QStringList shiftListForFirstdayOfWeek(QStringList list);

    Q_INVOKABLE void setnewLocale(const QString &newLocale);
    Q_INVOKABLE void setnewCalendar(const QString &newCalendar);
    Q_INVOKABLE void setNTP(const int &ntp);
    Q_INVOKABLE void setDateTime( int year, int month, int day, int hour, int minute);
    Q_INVOKABLE QStringList getTimezones();
    Q_INVOKABLE void setTimezones(const QString &timeZone);
    Q_INVOKABLE QVariantList getLocalesList();
    Q_INVOKABLE QStringList getCalendars();

protected:
    void timerEvent(QTimerEvent *event) override;
    void classBegin() override;
    void componentComplete() override;

signals:
    QString currentDateTimeChanged(QString currentDateTime);
    void stop(QString currentDateTime);

    void localeChanged();
    void calendarChanged();
    void selectedDateChanged();
    void update();

private:
    int m_TimerId;
    QString m_currentDateTime;
    QDateTime m_current;
    QString m_format = "yyyy ddd MMMM  hh:mm:s"
                       "s AP";
    void setCurrentDateTime(QString currentDateTime);

};

#endif // QSYSTEMDATETIME_H
