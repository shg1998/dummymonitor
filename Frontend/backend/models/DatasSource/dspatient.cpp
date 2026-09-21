#include "dspatient.h"

DSPatient::DSPatient(QObject *parent)
{
    // connect(this, &DSPatient::patientSettingChanged, this, [this]() {
    //     for (int i = m_patientSetting.staticMetaObject.propertyOffset();
    //          i < m_patientSetting.staticMetaObject.propertyCount();
    //          ++i) {
    //         qDebug() << QString::fromLatin1(m_patientSetting.staticMetaObject.property(i).name())
    //                  << " : "
    //                  << m_patientSetting.staticMetaObject.property(i).readOnGadget(
    //                         &m_patientSetting);
    //     }
    //     qDebug() << Qt::endl;
    // });
}

void DSPatient::getPatientSetting(RepPatientSetting value)
{
        qDebug()<<"id : "<<value.id ();
        qDebug()<<"timestamp : "<<value.timestamp();
        qDebug()<<"bedNo : "<<value.bedNo ();
        qDebug()<<"roomNo : "<<value.roomNo ();
        qDebug()<<"patientNo : "<<value.patientNo ();
        qDebug()<<"gender : "<<value.gender ();
        qDebug()<<"category : "<<value.category ();
        qDebug()<<"dOB : "<<value.dOB ();
        qDebug()<<"firstName : "<<value.firstName ();
        qDebug()<<"lastName : "<<value.lastName ();
        qDebug()<<"height : "<<value.height ();
        qDebug()<<"weight : "<<value.weight ();
        qDebug()<<"status : "<<value.status ();
        qDebug()<<"bloodType : "<<value.bloodType ();
        qDebug()<<"timeDischarge : "<<value.timeDischarge ();

    emit getPatientSettingChanged(value);
}

void DSPatient::getPatientList(RepPatientList value)
{
  //  qDebug()<<"Patient count c++++++++++++++++++++++++++++ : "<<value.patientList ();
    emit getPatientListChanged(value);
}

