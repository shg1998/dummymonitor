#include "ibpsimulator.h"
#include <QDebug>

IBPSimulator::IBPSimulator(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(40);
    connect(m_timer, &QTimer::timeout, this, &IBPSimulator::onTimerTick);
}

IBPSimulator::~IBPSimulator()
{
    stopDemoPlayback();
}

void IBPSimulator::loadDemoFile(const QString &filePath)
{
    m_demoData = demoLoader::loadRepFromFile<RepIbp>(filePath);
    if (m_demoData.isEmpty()) {
        qWarning() << "IBPSimulator: File empty or not found:" << filePath;
        m_loaded = false;
        return;
    }
    m_index = 0;
    m_loaded = true;
    qDebug() << "IBPSimulator: loaded" << m_demoData.size() << "records from" << filePath;
}

void IBPSimulator::startDemoPlayback()
{
    if (!m_loaded) {
        qWarning() << "IBPSimulator: No demo data loaded.";
        return;
    }
    m_timer->start();
    qDebug() << "IBPSimulator: Demo playback started (interval 40 ms)";
}

void IBPSimulator::stopDemoPlayback()
{
    m_timer->stop();
    qDebug() << "IBPSimulator: Demo playback stopped";
}

void IBPSimulator::onTimerTick()
{
    if (!m_loaded) return;

    const RepIbp &data = m_demoData.at(m_index);
    m_index = (m_index + 1) % m_demoData.size();

    emit SimulatorIbp1Data(data);
}
