#include "ecgsimulator.h"
#include <QDebug>

ECGSimulator::ECGSimulator(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(20);
    connect(m_timer, &QTimer::timeout, this, &ECGSimulator::onTimerTick);
}

ECGSimulator::~ECGSimulator()
{
    stopDemoPlayback();
}

void ECGSimulator::loadDemoFiles(const QString &ecgResultFile,
                                 const QString &ecgRawChosenFile,
                                 const QString &ecgRawFile,
                                 const QString &ecgFlagFile)
{
    repairEcgResultFile(ecgResultFile);
    m_ecgResultBuf = demoLoader::loadRepFromFile<RepEcgResult>(ecgResultFile);
    m_ecgChosenBuf = demoLoader::loadRepFromFile<RepEcgRawChosen>(ecgRawChosenFile);
    m_ecgRawBuf    = demoLoader::loadRepFromFile<RepEcgRaw>(ecgRawFile);
    m_ecgFlagBuf   = demoLoader::loadRepFromFile<RepEcgFlag>(ecgFlagFile);

    if (m_ecgResultBuf.isEmpty() || m_ecgChosenBuf.isEmpty() ||
        m_ecgRawBuf.isEmpty()    || m_ecgFlagBuf.isEmpty())
    {
        qWarning() << "ECGSimulator: One or more demo files are empty/not found";
        m_loaded = false;
        return;
    }

    int minSize = m_ecgResultBuf.size();
    minSize = qMin(minSize, m_ecgChosenBuf.size());
    minSize = qMin(minSize, m_ecgRawBuf.size());
    minSize = qMin(minSize, m_ecgFlagBuf.size());

    if (minSize < m_ecgResultBuf.size()) {
        qWarning() << "ECGSimulator: Buffers have different sizes; truncating to" << minSize;
    }
    m_ecgResultBuf.resize(minSize);
    m_ecgChosenBuf.resize(minSize);
    m_ecgRawBuf.resize(minSize);
    m_ecgFlagBuf.resize(minSize);

    m_index = 0;
    m_loaded = true;
    qDebug() << "ECGSimulator: loaded" << minSize << "records from demo files";
}

void ECGSimulator::startDemoPlayback()
{
    if (!m_loaded) {
        qWarning() << "ECGSimulator: Demo data not loaded.";
        return;
    }
    m_timer->start();
    qDebug() << "ECGSimulator: Demo playback started (interval 20 ms)";
}

void ECGSimulator::stopDemoPlayback()
{
    m_timer->stop();
    qDebug() << "ECGSimulator: Demo playback stopped";
}

void ECGSimulator::onTimerTick()
{
    if (!m_loaded) return;



    //emit SimulatorECGData(m_ecgResultBuf.at(m_index));
    RepEcgResult ecgResult = m_ecgResultBuf.at(m_index);
    applyLeadMask(ecgResult);
    emit SimulatorECGData(ecgResult);

    emit SimulatorECGChosenData(m_ecgChosenBuf.at(m_index));
    emit SimulatorECGRowData(m_ecgRawBuf.at(m_index));
    emit SimulatorEcgFlag(m_ecgFlagBuf.at(m_index));

    m_index = (m_index + 1) % m_ecgResultBuf.size();
}


void ECGSimulator::getEcgSettings(RepEcgSetting value)
{
    ecgSettingWireType = value.wire ();
    ecgSettingLead = value.lead ();
}

void ECGSimulator::applyLeadMask(RepEcgResult &value)
{
    auto mysignals = value.ecgSignal();

    if (mysignals.size() < 12)
        return;

    // ================================================================
    // 10-wire
    // ================================================================
    if (ecgSettingWireType == EnumECG::ECG_WIRE_10)
    {
        return;
    }


    // ================================================================
    // 5-wire
    //
    // keep:
    // I, II, III, aVR, aVL, aVF, V1
    //
    // Mask:
    // V2, V3, V4, V5, V6
    // ================================================================
    if (ecgSettingWireType == EnumECG::ECG_WIRE_5)
    {
        for (int lead = EnumECG::ECG_LEAD_V2;
             lead <= EnumECG::ECG_LEAD_V6;
             ++lead)
        {
            mysignals[lead].fill(127);
        }

        value.setEcgSignal(mysignals);
        return;
    }


    // ================================================================
    // 3-wire
    //
    // just one of:
    // I / II / III
    //
    // others = 127
    // ================================================================
    if (ecgSettingWireType == EnumECG::ECG_WIRE_3)
    {
//        if (ecgSettingLead < EnumECG::ECG_LEAD_I ||
//            ecgSettingLead > EnumECG::ECG_LEAD_III)
//        {
//            qWarning() << "ECGSimulator: Invalid lead for 3-wire mode:"
//                       << ecgSettingLead;
//            return;
//        }

        for (int lead = 0; lead < mysignals.size(); ++lead)
        {
            if (lead != ecgSettingLead)
            {
                mysignals[lead].fill(127);
            }
        }

        value.setEcgSignal(mysignals);
    }
}
