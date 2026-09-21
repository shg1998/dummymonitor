#include "respsimulator.h"
#include <QDebug>

RESPSimulator::RESPSimulator(QObject *parent)
    : QObject(parent)
{
    m_waveTimer = new QTimer(this);
    m_waveTimer->setInterval(80);
    connect(m_waveTimer, &QTimer::timeout, this, &RESPSimulator::onWaveTimerTick);

    m_paramTimer = new QTimer(this);
    m_paramTimer->setInterval(1000);
    connect(m_paramTimer, &QTimer::timeout, this, &RESPSimulator::onParamTimerTick);
}

RESPSimulator::~RESPSimulator()
{
    stopDemoPlayback();
}

void RESPSimulator::loadDemoFiles(const QString &respWaveFile, const QString &respParamFile)
{
    m_waveBuf  = demoLoader::loadRepFromFile<RepRespResult>(respWaveFile);
    m_paramBuf = demoLoader::loadRepFromFile<RepRespParamResult>(respParamFile);

    if (m_waveBuf.isEmpty()) {
        qWarning() << "RESPSimulator: Waveform file empty/not found";
        m_waveLoaded = false;
    } else {
        m_waveIndex = 0;
        m_waveLoaded = true;
        qDebug() << "RESPSimulator: loaded" << m_waveBuf.size() << "waveform records";
    }

    if (m_paramBuf.isEmpty()) {
        qWarning() << "RESPSimulator: Parameter file empty/not found";
        m_paramLoaded = false;
    } else {
        m_paramIndex = 0;
        m_paramLoaded = true;
        qDebug() << "RESPSimulator: loaded" << m_paramBuf.size() << "parameter records";
    }
}

void RESPSimulator::startDemoPlayback()
{
    if (m_waveLoaded) {
        m_waveTimer->start();
        qDebug() << "RESPSimulator: Waveform playback started (80 ms)";
    } else {
        qWarning() << "RESPSimulator: Waveform data not loaded";
    }

    if (m_paramLoaded) {
        m_paramTimer->start();
        qDebug() << "RESPSimulator: Parameter playback started (1000 ms)";
    } else {
        qWarning() << "RESPSimulator: Parameter data not loaded";
    }
}

void RESPSimulator::stopDemoPlayback()
{
    m_waveTimer->stop();
    m_paramTimer->stop();
    qDebug() << "RESPSimulator: Demo playback stopped";
}

void RESPSimulator::onWaveTimerTick()
{
    if (!m_waveLoaded) return;
    emit SimulatorRespData(m_waveBuf.at(m_waveIndex));
    m_waveIndex = (m_waveIndex + 1) % m_waveBuf.size();
}

void RESPSimulator::onParamTimerTick()
{
    if (!m_paramLoaded) return;
    emit SimulatorRespParamData(m_paramBuf.at(m_paramIndex));
    m_paramIndex = (m_paramIndex + 1) % m_paramBuf.size();
}
