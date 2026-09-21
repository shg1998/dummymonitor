#ifndef DSPATIENT_H
#define DSPATIENT_H
#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"



class DSPatient: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    REP_PROPERTY(RepPatientSetting,patientSetting,PatientSetting,MANUAL_EMIT)
    AUTO_PROPERTY(bool,newPatientExist,NewPatientExist)
    QML_EMIT(RepPatientSetting,patientSetting)

    public:
        explicit DSPatient(QObject *parent = nullptr);

public Q_SLOTS:
    // Receive from Server to  //ui
    void getPatientSetting(RepPatientSetting value);
    void getPatientList(RepPatientList value);

signals:
    void getPatientSettingChanged(RepPatientSetting value);
    void getPatientListChanged(RepPatientList value);


};

#endif // DSPATIENT_H
