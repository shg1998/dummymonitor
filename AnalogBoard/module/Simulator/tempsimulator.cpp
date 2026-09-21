#include "tempsimulator.h"
#include <QDebug>

TempSimulator::TempSimulator(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(10000);   // هر ۱۰ ثانیه
    connect(m_timer, &QTimer::timeout, this, &TempSimulator::onTimerTick);
}

TempSimulator::~TempSimulator()
{
    stopDemoPlayback();
}

void TempSimulator::loadDemoFile(const QString &filePath)
{
    m_demoData = demoLoader::loadRepFromFile<RepTempResult>(filePath);
    if (m_demoData.isEmpty()) {
        qWarning() << "TempSimulator: file empty or not found:" << filePath;
        m_loaded = false;
        return;
    }
    m_index = 0;
    m_loaded = true;
    qDebug() << "TempSimulator: loaded" << m_demoData.size() << "records from" << filePath;
}

void TempSimulator::startDemoPlayback()
{
    if (!m_loaded) {
        qWarning() << "TempSimulator: No demo data loaded.";
        return;
    }
    m_timer->start();
    qDebug() << "TempSimulator: Demo playback started (interval 10000 ms)";
}

void TempSimulator::stopDemoPlayback()
{
    m_timer->stop();
    qDebug() << "TempSimulator: Demo playback stopped";
}

void TempSimulator::onTimerTick()
{
    if (!m_loaded) return;

    const RepTempResult &data = m_demoData.at(m_index);
    m_index = (m_index + 1) % m_demoData.size();

    emit SimulatorTempData(data);
}
