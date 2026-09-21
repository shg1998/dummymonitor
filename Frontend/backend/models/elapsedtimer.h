#ifndef ELAPSEDTIMER_H
#define ELAPSEDTIMER_H

#include <QObject>
#include <QElapsedTimer>
#include <QQmlParserStatus>
#include <QDebug>
#include <QTime>

class ElapsedTimer : public QObject, public QQmlParserStatus {
    Q_OBJECT
    Q_PROPERTY(int elapsed READ elapsed NOTIFY elapsedChanged)
    Q_PROPERTY(bool running READ isRunning NOTIFY runningChanged)
    Q_PROPERTY(TimeFormat format READ format WRITE setFormat NOTIFY formatChanged)
    Q_PROPERTY(int interval READ interval WRITE setInterval NOTIFY intervalChanged)

    Q_INTERFACES(QQmlParserStatus)
public:
    explicit ElapsedTimer(QObject *parent = nullptr);
    ~ElapsedTimer() override;

    // QQmlParserStatus interface
    void classBegin() override {}
    void componentComplete() override {}

    enum TimeFormat { NoSecond, NoHour, FullFormat, MinSecond };
    Q_ENUM(TimeFormat)

    TimeFormat format() const { return m_format; }
    void setFormat(TimeFormat newFormat);

    int interval() const { return m_interval; }
    void setInterval(int newInterval);

    int elapsed() const { return m_elapsed; }
    bool isRunning() const { return m_running; }

public slots:
    void start();
    void stop();

signals:
    void runningChanged();
    void elapsedChanged(int elapsed);
    void timeLeftChanged(QString timeLeft);
    void formatChanged();
    void finished();
    void intervalChanged();

private:
    void update();
    QString getTimeFormat() const;
    void timerEvent(QTimerEvent *event) override;

    QElapsedTimer m_elapsedTimer;
    int m_elapsed = 0;
    bool m_running = false;
    TimeFormat m_format = MinSecond;
    int m_interval = 120000; // 2 minutes
    int m_timerId = -1;
};

#endif // ELAPSEDTIMER_H
