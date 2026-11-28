#include "dsnibp.h"


DSNibp::DSNibp( QObject *parent)
    : QObject(parent)
{
    // connect (this,&DSNibp::nibpSettingChanged ,this,[this](){
    //     for(int i = m_nibpSetting.staticMetaObject.propertyOffset(); i < m_nibpSetting.staticMetaObject.propertyCount(); ++i)
    //     {
    //         qDebug()<<QString::fromLatin1(m_nibpSetting.staticMetaObject.property(i).name())<<" : " <<m_nibpSetting.staticMetaObject.property (i).readOnGadget (&m_nibpSetting);
    //     }
    //     qDebug()<<Qt::endl;
    // });
}



void DSNibp::setStart(bool value)
{
    if (m_start == value)
        return;

    // low battery: NIBP must not start (stopping is always allowed). The buttons stay usable, the
    // UI is told to show the big "low battery" message and to put the buttons back to "stopped".
    if (value && m_lowBattery) {
        qDebug() << "NIBP start rejected: low battery";
        Q_EMIT startRejectedLowBattery();
        return;
    }
    m_start = value;
    Q_EMIT startChanged(value);
}

void DSNibp::setLowBattery(bool value)
{
    if (m_lowBattery == value)
        return;
    m_lowBattery = value;
    Q_EMIT lowBatteryChanged(value);
}

void DSNibp::getNibpRtcpResult(RepNibpRtcpResult value)
{
    //for(int i = value.staticMetaObject.propertyOffset(); i < value.staticMetaObject.propertyCount(); ++i)
    //     {
    //         qDebug()<<QString::fromLatin1(value.staticMetaObject.property(i).name())<<" : " <<value.staticMetaObject.property (i).readOnGadget (&value);
    //     }

    if (value.timestamp() > 0 ){
        Q_EMIT nibpRtcpResultChanged(value);
    }

    //}
}

void DSNibp::getNibpResult(RepNibpResult value)
{
    // for(int i = value.staticMetaObject.propertyOffset(); i < value.staticMetaObject.propertyCount(); ++i)
    // {
    //     qDebug()<<QString::fromLatin1(value.staticMetaObject.property(i).name())<<" : " <<value.staticMetaObject.property (i).readOnGadget (&value);
    // }

    if (value.timestamp() > 0 ){
        Q_EMIT  nibpResultChanged (value);
    }
}




void DSNibp::getNibpSetting(RepNibpSetting value)
{

   // qDebug()<<"state: "<<value.state ();

    m_nibpSetting = value;
    emit_nibpSetting ();

   // emit nibpSettingChanged(m_nibpSetting);


}
//void DSNibp::setTimeout(int val) {
//    if (m_timeout != val) {
//        m_timeout = val;
//        emit timeoutChanged();
//    }
//}

void DSNibp::getRemoteCommand(RepRemoteCommand value)
{
    if (value.timestamp() <= 0 || value.target() != 1)
        return;

    // the same property the NIBP key of the user changes, so the key, the timers and the module follow it
    switch (value.command()) {
    case 1:
        setStart(true);
        break;
    case 2:
        setStart(false);
        break;
    default:
        break;
    }
}
