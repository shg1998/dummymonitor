#ifndef TASKSCHEDULER_H
#define TASKSCHEDULER_H

#include <QCoreApplication>
#include <QTimer>
#include <QThread>
#include <QTime>
#include <QDateTime>
#include <QDebug>

#include "enumeration/enibp.h"
using namespace EnumNIBP;

class TaskScheduler : public QObject {
    Q_OBJECT

public:
    TaskScheduler(int timeMinutes, int mode, QObject *parent = nullptr)
        : QObject(parent), timeMinutes(timeMinutes), mode(mode) {}

public slots:
    void start() {
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &TaskScheduler::executeCommand);

        if (mode == NIBP_STARTMODE_INTERVAL) {
            startIntervalMode();
        } else if (mode == NIBP_STARTMODE_CLOCK) {
            startClockMode();
        }
    }

    void stop() {
        if (timer) {
            timer->stop();
        }
        qDebug() << "TaskScheduler stopped!";
    }

private slots:
    void executeCommand() {
        emit execute();
      //  qDebug() << "Executing command: setCommand(NIBP_COMMAND_START) in thread:" << QDateTime::currentDateTime();
        if (mode == NIBP_STARTMODE_INTERVAL) {
            scheduleNextExecution();
        }
    }

Q_SIGNALS:
    void execute();
    void nextScheduled(QDateTime dt);

private:
    QTimer *timer;
    int timeMinutes;
    int mode;

    void startIntervalMode() {
       // qDebug() << "Starting in INTERVAL mode at:" << QDateTime::currentDateTime();
        executeCommand();
    }

    void scheduleNextExecution() {
        QDateTime nextExecutionTime = QDateTime::currentDateTime().addSecs(timeMinutes * 60);
       // qDebug() << "Next execution scheduled at" << nextExecutionTime.toString("yyyy-MM-dd HH:mm:ss.zzz");
        QTimer::singleShot(timeMinutes * 60 * 1000, this, &TaskScheduler::executeCommand);

        emit nextScheduled(nextExecutionTime);
    }

    void startClockMode() {
        //qDebug() << "Starting in CLOCK mode at:" << QDateTime::currentDateTime();
        scheduleNextClockExecution();
    }

    QDateTime getNextClockDateTime() {
        QDateTime now = QDateTime::currentDateTime();
        QTime currentTime = now.time();
        int minutes = timeMinutes;

        int nextMinute = ((currentTime.minute() / minutes) + 1) * minutes;
        QDateTime nextExecutionDateTime(now.date(), QTime(currentTime.hour(), nextMinute));

        if (nextExecutionDateTime.time().minute() >= 60) {
            nextExecutionDateTime = nextExecutionDateTime.addSecs(3600 - (nextExecutionDateTime.time().minute() * 60));
        }

        while (nextExecutionDateTime <= now) {
            nextExecutionDateTime = nextExecutionDateTime.addSecs(timeMinutes * 60);
        }

        return nextExecutionDateTime;
    }

    void scheduleNextClockExecution() {
        QDateTime nextExecutionDateTime = getNextClockDateTime();
        QDateTime now = QDateTime::currentDateTime();
        qint64 delayMs = now.msecsTo(nextExecutionDateTime);

        if (delayMs <= 0) {
            qDebug() << "Error: delay is negative or zero! Resetting scheduler.";
            delayMs = timeMinutes * 60 * 1000;
        }

        emit nextScheduled(nextExecutionDateTime);
       // qDebug() << "Next execution scheduled at" << nextExecutionDateTime.toString("yyyy-MM-dd HH:mm:ss.zzz");
        QTimer::singleShot(delayMs, this, &TaskScheduler::executeWithPrecision);
    }

    void executeWithPrecision() {
        QDateTime execTime = QDateTime::currentDateTime();
        int correctionDelay = 1000 - execTime.time().msec();

        if (correctionDelay < 950) {
           // qDebug() << "Applying correction delay:" << correctionDelay << "ms";
            QTimer::singleShot(correctionDelay, this, &TaskScheduler::executeWithPrecision);
        } else {
            executeCommand();
            scheduleNextClockExecution();
        }
    }
};

#endif // TASKSCHEDULER_H
