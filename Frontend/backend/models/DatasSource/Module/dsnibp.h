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
    AUTO_PROPERTY(bool, start, Start)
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
    // void setTimeout(int val);

private Q_SLOTS:


private:
    // int m_timeout = 0;

};

#endif // DSNIBP_H
