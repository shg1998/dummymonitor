#ifndef TIMEBUFFER_H
#define TIMEBUFFER_H


#pragma once
#include <QQueue>
#include <QMutex>
#include <QMutexLocker>
#include <QDateTime>
#include "qelapsedtimer.h"

extern QElapsedTimer gMonotonicTimer;

template<typename T>
struct TimePacket
{
    qint64 timestamp;
    T data;
};

template<typename T>
class TimeBuffer
{
public:
    explicit TimeBuffer(int durationSec)
        : m_durationSec(durationSec)
    {}

    void enqueue(const T& data)
    {
        QMutexLocker locker(&m_mutex);

        TimePacket<T> packet;
        //packet.timestamp = QDateTime::currentMSecsSinceEpoch();
        packet.timestamp = gMonotonicTimer.elapsed();
        packet.data = data;
        m_queue.enqueue(packet);
        cleanupOld();
    }

    QVector<TimePacket<T>> snapshot() const
    {
        QMutexLocker locker(&m_mutex);
        return m_queue.toVector();
    }

    int size() const
    {
        QMutexLocker locker(&m_mutex);
        return m_queue.size();
    }

private:
    void cleanupOld()
    {
        if (m_queue.isEmpty())
            return;

        qint64 newest = m_queue.back().timestamp;
        while (!m_queue.isEmpty() &&
               (newest - m_queue.front().timestamp) > m_durationSec * 1000)
        {
            m_queue.dequeue();
        }
    }

    mutable QMutex m_mutex;
    QQueue<TimePacket<T>> m_queue;
    int m_durationSec;
};


#endif // TIMEBUFFER_H
