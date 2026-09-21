#include "spo2simulator.h"
#include <QDebug>

SPO2Simulator::SPO2Simulator(QObject *parent)
    : QObject(parent)
{
    m_paramTimer = new QTimer(this);
    m_paramTimer->setInterval(1000);   // ۱ ثانیه
    connect(m_paramTimer, &QTimer::timeout, this, &SPO2Simulator::onParamTimerTick);

    m_waveTimer = new QTimer(this);
    m_waveTimer->setInterval(16);      // ۱۶ میلی‌ثانیه (≈۶۲.۵ هرتز)
    connect(m_waveTimer, &QTimer::timeout, this, &SPO2Simulator::onWaveTimerTick);
}

SPO2Simulator::~SPO2Simulator()
{
    stopDemoPlayback();
}

void SPO2Simulator::loadDemoParamFile(const QString &filePath)
{
    m_paramData = demoLoader::loadRepFromFile<RepRainbow>(filePath);
    m_paramIndex = 0;
}

void SPO2Simulator::loadDemoWaveFile(const QString &filePath)
{
    m_waveData = demoLoader::loadRepFromFile<RepSpO2Result>(filePath);
    m_waveIndex = 0;
}

void SPO2Simulator::startDemoPlayback()
{
    if (m_paramData.isEmpty() || m_waveData.isEmpty()) {
        qWarning() << "SPO2Simulator: param or wave file not loaded";
        return;
    }
    m_paramTimer->start();
    m_waveTimer->start();
}

void SPO2Simulator::stopDemoPlayback()
{
    m_paramTimer->stop();
    m_waveTimer->stop();
}

void SPO2Simulator::onParamTimerTick()
{
    if (m_paramData.isEmpty()) return;
    const RepRainbow &data = m_paramData.at(m_paramIndex);
    m_paramIndex = (m_paramIndex + 1) % m_paramData.size();
    emit SimulatorSpo2ParamData(data);
}

void SPO2Simulator::onWaveTimerTick()
{
    if (m_waveData.isEmpty()) return;
    const RepSpO2Result &data = m_waveData.at(m_waveIndex);
    m_waveIndex = (m_waveIndex + 1) % m_waveData.size();
    emit SimulatorSpo2WaveData(data);
}
