// recordcoordinator.cpp
#include "recordercoordinator.h"
#include "qdebug.h"

RecorderCoordinator* RecorderCoordinator::m_instance = nullptr;

RecorderCoordinator::RecorderCoordinator(QObject* parent) : QObject(parent), m_startEmitted(false), m_stopEmitted(false)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(100); // هر 100 میلی‌ثانیه بررسی کن
    connect(m_timer, &QTimer::timeout, this, &RecorderCoordinator::checkTime);
}

RecorderCoordinator* RecorderCoordinator::instance()
{
    if (!m_instance)
        m_instance = new RecorderCoordinator;
    return m_instance;
}

void RecorderCoordinator::setStartTime(const QDateTime& start)
{
    m_startTime = start;
}

void RecorderCoordinator::setEndTime(const QDateTime& end)
{
    m_endTime = end;
}

void RecorderCoordinator::startMonitoring()
{
    m_startEmitted = false;
    m_stopEmitted = false;
    if (m_recordingEnabled)
    {
        m_timer->start();
        checkTime(); // بلافاصله بررسی کن
        qDebug () << "monitoring procedure started";
    }
}

void RecorderCoordinator::setRecordingEnabled(const bool enabled)
{
    m_recordingEnabled = enabled;
}

void RecorderCoordinator::checkTime()
{
    QDateTime now = QDateTime::currentDateTime();
    if (!m_startEmitted && !m_startTime.isNull() && now >= m_startTime) {
        m_startEmitted = true;
        emit recordingStarted();
    }
    if (!m_stopEmitted && !m_endTime.isNull() && now >= m_endTime) {
        m_stopEmitted = true;
        emit recordingStopped();
        m_timer->stop();
        qDebug () << "monitoring stopped";

    }
}
