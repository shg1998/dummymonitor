#ifndef PATIENTLIST_H
#define PATIENTLIST_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include "enumeration/edb.h"


class PatientList : public QObject
{
    Q_OBJECT
public:
    explicit PatientList(QObject *parent = nullptr);

    void getDbComData(RepDBCom value);
    void extractPatientData ();
    void deletePatients(const QVariantList &keys);

signals:
    void sendPatientList (RepPatientList value);

private:
    // === Database & Connection ===
   // QSqlDatabase m_database;
};

#endif // PATIENTLIST_H
