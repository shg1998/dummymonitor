#include "wavetimeline.h"


WaveTimeline::WaveTimeline()
{
    reset();
}


void WaveTimeline::reset()
{
    m_timer.start();

       m_lastTime = m_timer.elapsed();

       m_sampleAccumulator = 0;

       m_started = true;
}


int WaveTimeline::samplesToConsume()
{
    qint64 now = m_timer.elapsed();


        if(!m_started)
        {
            m_lastTime = now;
            m_started = true;
            return 0;
        }


        qint64 delta =
                now - m_lastTime;


        m_lastTime = now;


        double samples =
                (delta/1000.0)
                *
                m_sampleRate
                *
                m_consumeFactor;


        m_sampleAccumulator += samples;


        int result =
                static_cast<int>(m_sampleAccumulator);


        m_sampleAccumulator -= result;


        return result;
}
