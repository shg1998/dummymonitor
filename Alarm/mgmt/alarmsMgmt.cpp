#include "alarmsMgmt.h"
#include <QTimer>
#include "enumeration/enibp.h"
#include "qdebug.h"
#include "qglobal.h"




AlarmsMgmt::AlarmsMgmt(QObject *parent) : QObject{parent}
{

    m_worker = nullptr;
    refreshRate = 1000;
}

void AlarmsMgmt::sendOutAlarm(RepAlarmResult value)
{
    emit sendOutAlarmData(value);
}

void AlarmsMgmt::startThread()
{
    if (m_worker) return;

    m_worker = new WAlarmsMgmt();
    m_worker->moveToThread(&m_workerThread);

    connect(&m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);
    connect(this, &AlarmsMgmt::startWorker, m_worker, &WAlarmsMgmt::startWorker);
    connect(this, &AlarmsMgmt::stopWorker, m_worker, &WAlarmsMgmt::stopWorker);

    connect(&m_workerThread, &QThread::started, [this]()
    {
        QTimer *timer = new QTimer;
        timer->moveToThread(&m_workerThread);
        connect(timer, &QTimer::timeout, m_worker, &WAlarmsMgmt::preciseTimer);
        timer->start(refreshRate);
    });

    connect(this, &AlarmsMgmt::setAlarmSettingData, m_worker, &WAlarmsMgmt::getAlarmSettingData);
    connect(this, &AlarmsMgmt::sendOutput2Worker,  m_worker, &WAlarmsMgmt::getalarmsBoard);
    connect(this, &AlarmsMgmt::setDischargeStatus,  m_worker, &WAlarmsMgmt::handleDischarge);
    connect(this, &AlarmsMgmt::setStandbyStatus,    m_worker, &WAlarmsMgmt::handleStandby);

    connect(m_worker, &WAlarmsMgmt::sendOutAlarmData,  this, &AlarmsMgmt::sendOutAlarm);
    connect(m_worker, &WAlarmsMgmt::setAlarmSignals, this, &AlarmsMgmt::getAlarmSignals);

    m_workerThread.start();
    emit startWorker();
    serviceReady = true;
}

void AlarmsMgmt::getAlarmSettingData(RepAlarmSetting value)
{
    setAlarmSettingData(value);
}

void AlarmsMgmt::getAlarmBoard(int alarmCondition, const output alarmParam)
{
    Q_EMIT sendOutput2Worker (alarmCondition, alarmParam);
}

void AlarmsMgmt::getDemoStatus(bool status)
{
}

void AlarmsMgmt::getAlarmSignals(RepNotifier value)
{
    Q_EMIT setAlarmSignals (value);
}

void AlarmsMgmt::getDischargeStatus(bool value)
{
    Q_EMIT setDischargeStatus (value);
}

void AlarmsMgmt::getStandbyStatus(bool value)
{
    Q_EMIT setStandbyStatus (value);
}
