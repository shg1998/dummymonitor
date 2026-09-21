#include "dsspo2.h"
using namespace std::chrono;


//QT_CHARTS_USE_NAMESPACE

DSSpo2::DSSpo2(QObject *parent) :
    QObject(parent)

{
    m_downSampleNum=2;
    m_countSpO2=0;
    MaxY = 100;
    SweepSync = 0.5004;

    // connect (this,&DSSpo2::spo2SettingChanged ,this,[this](){
    //     for(int i = m_spo2Setting.staticMetaObject.propertyOffset(); i < m_spo2Setting.staticMetaObject.propertyCount(); ++i)
    //     {
    //         qDebug()<<QString::fromLatin1(m_spo2Setting.staticMetaObject.property(i).name())<<" : " <<m_spo2Setting.staticMetaObject.property (i).readOnGadget (&m_spo2Setting);
    //     }
    //     qDebug()<<Qt::endl;
    // });

}

void DSSpo2::updateParam()
{
    Q_EMIT spo2ResultChanged (m_SpO2Result);
}

void DSSpo2::getSpo2Setting(RepSpo2Setting value)
{

    m_spo2Setting = value;
    emit_spo2Setting ();

}


void DSSpo2::getSpo2Result(RepSpO2Result value)
{
    m_SpO2Result = value;
    Q_EMIT spo2ResultChanged (value);
}

void DSSpo2::getSpo2ResultParam(RepSpO2ParamResult value)
{
    Q_EMIT spo2ParamResultChanged (value);
}
