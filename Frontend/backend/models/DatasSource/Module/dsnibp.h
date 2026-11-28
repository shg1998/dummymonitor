#ifndef DSNIBP_H
#define DSNIBP_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"
#include "enumeration/edb.h"

using namespace  EnumDB;

class DSNibp: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    // 'start' is written by every NIBP start source (keys, menu, central, standby resume), so the
    // low battery lock lives in setStart() and covers all of them.
    Q_PROPERTY(bool start READ start WRITE setStart NOTIFY startChanged)
    Q_PROPERTY(bool lowBattery READ lowBattery NOTIFY lowBatteryChanged)
public:
    bool start() const { return m_start; }
    void setStart(bool value);
    bool lowBattery() const { return m_lowBattery; }
    void setLowBattery(bool value);
Q_SIGNALS:
    void startChanged(bool value);
    void lowBatteryChanged(bool value);
    void startRejectedLowBattery();     // start was refused because of low battery => UI shows a message
private:
    bool m_start = false;
    bool m_lowBattery = false;

    AUTO_PROPERTY(bool, statMode, StatMode)
    AUTO_PROPERTY(int, timeout,Timeout)
    REP_PROPERTY(RepNibpSetting,nibpSetting,NibpSetting,MANUAL_EMIT)
    QML_EMIT(RepNibpSetting,nibpSetting)



    public:
        explicit DSNibp(QObject *parent = nullptr);

    // int timeout() const { return m_timeout; }




Q_SIGNALS:
    // Receive from Server to  //ui
    void nibpResultChanged (RepNibpResult value);
    void nibpRtcpResultChanged (RepNibpRtcpResult value);


public Q_SLOTS:
    /* receive from server. */
    void getNibpRtcpResult (RepNibpRtcpResult value);
    void getNibpResult  (RepNibpResult value);
    void getNibpSetting  (RepNibpSetting value);
    // command of the Central (SMN) : target 1 = NIBP, command 1 = start, 2 = stop
    void getRemoteCommand (RepRemoteCommand value);
    // void setTimeout(int val);

private Q_SLOTS:


private:
    // int m_timeout = 0;

};

#endif // DSNIBP_H
