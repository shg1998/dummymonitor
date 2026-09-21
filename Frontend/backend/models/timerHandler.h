#ifndef TIMERHANDLER_H
#define TIMERHANDLER_H

#include <QObject>
#include <QTimer>

class TimerHandler : public QObject {
    Q_OBJECT
public:
    explicit TimerHandler(QObject *parent = nullptr) {
        // Configure QTimer
        timer = new QTimer(this);
        timer->setTimerType(Qt::PreciseTimer); // Set the timer type
        connect(timer, &QTimer::timeout, this, &TimerHandler::onTimeout);
    }

    Q_INVOKABLE void startTimer(int interval) {
        timer->start(interval);
    }

    Q_INVOKABLE void stopTimer() {
        timer->stop();
    }

signals:
    void timerTriggered(int count); // Signal emitted to QML

private slots:
    void onTimeout() {
        static int count = 0;
        count++;
        emit timerTriggered(count); // Emit signal to QML
    }

private:
    QTimer *timer;
};

#endif // TIMERHANDLER_H
