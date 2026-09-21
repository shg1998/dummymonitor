#pragma once

#include <QElapsedTimer>


class WaveTimeline
{
public:

    WaveTimeline();


    int samplesToConsume();


    void reset();

    void setConsumeFactor(float factor)
    {
        m_consumeFactor = factor;
    }

    void setSampleRate(double sampleRate)
    {
        m_sampleRate = sampleRate;
    }

private:

    QElapsedTimer m_timer;


    qint64 m_lastTime;


    double m_sampleAccumulator;


    double m_sampleRate = 400.0;

    bool m_started = false;

    double m_consumeFactor = 1.0;
};
