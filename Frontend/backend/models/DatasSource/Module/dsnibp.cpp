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
