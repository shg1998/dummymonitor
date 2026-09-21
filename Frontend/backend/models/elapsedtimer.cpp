#include "elapsedtimer.h"
#include <QTimerEvent>

ElapsedTimer::ElapsedTimer(QObject *parent)
    : QObject(parent), m_elapsedTimer() {
}

ElapsedTimer::~ElapsedTimer() {
    if (m_running) {
        stop();
    }
}

void ElapsedTimer::setFormat(TimeFormat newFormat) {
    if (m_format != newFormat) {
        m_format = newFormat;
        emit formatChanged();
        if (m_running) {
            emit timeLeftChanged(QTime::fromMSecsSinceStartOfDay(m_interval - m_elapsed).toString(getTimeFormat()));
        }
    }
}

void ElapsedTimer::setInterval(int newInterval) {
    if (m_interval != newInterval) {
        m_interval = newInterval;
        emit intervalChanged();
    }
}

void ElapsedTimer::start() {
    if (!m_running) {
        m_elapsedTimer.start();
        m_timerId = startTimer(1000, Qt::PreciseTimer);
        m_running = true;
        emit runningChanged();
    }
}

void ElapsedTimer::stop() {
    if (m_running) {
        killTimer(m_timerId);
        m_running = false;
        m_elapsedTimer.invalidate(); // Reset the QElapsedTimer
        m_elapsed = 0; // Reset the elapsed time
        emit runningChanged();
        emit timeLeftChanged(QTime::fromMSecsSinceStartOfDay(m_interval).toString(getTimeFormat())); // Update UI to show full interval
    }
}

void ElapsedTimer::update() {
    m_elapsed = m_elapsedTimer.elapsed();
    int timeLeft = m_interval - m_elapsed;
    // Ensure we round to the nearest second to avoid displaying the same second twice
    int secondsLeft = (timeLeft + 500) / 1000 * 1000; // Adjust for rounding
    emit elapsedChanged(m_elapsed);
    emit timeLeftChanged(QTime::fromMSecsSinceStartOfDay(secondsLeft).toString(getTimeFormat()));
    if (timeLeft <= 0) {
        emit finished();
        stop();
    }
}

QString ElapsedTimer::getTimeFormat() const {
    switch (m_format) {
    case FullFormat: return "hh:mm:ss";
    case NoHour: return "mm:ss";
    case NoSecond: return "hh:mm";
    case MinSecond: default: return "mm:ss";
    }
}

void ElapsedTimer::timerEvent(QTimerEvent *event) {
    if (event->timerId() == m_timerId) {
        update();
    }
}
