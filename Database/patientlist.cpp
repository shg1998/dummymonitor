#include "patientlist.h"
#include "databasemanager.h"




PatientList::PatientList(QObject *parent)
    : QObject{parent}
{

    //    m_database = DatabaseManager::instance().getReadConnection();

    //    if (!m_database.isValid() || !m_database.isOpen()) {
    //        qWarning() << "Database connection not available in GraphicalTrends";
    //        return;
    //    }

}

void PatientList::getDbComData(RepDBCom value)
{
    //qDebug()<<"RepDBCom: "<< value.target ();
    if (value.target () == EnumDB::DBCOMTARGET_PATIENTLIST)
    {
        qDebug()<<"patient list required";
        extractPatientData();
    }
    if (value.target () == EnumDB::DBCOMTARGET_PATIENTDELET)
    {
        qDebug() << "patient delete requested";

        QVariantList keys = value.model ();
        qDebug() << "Keys size:" << keys.size();

        qDebug() << "Keys received:" << keys;

        deletePatients(keys);
    }
}
void PatientList::deletePatients(const QVariantList &keys)
{
    if (keys.isEmpty())
        return;

    QSqlDatabase database = DatabaseManager::instance().getWriteConnection();

    if (!database.transaction()) {
        qWarning() << "Failed to start transaction";
        return;
    }

    QSqlQuery query(database);
    query.prepare("UPDATE med_device.patientsetting "
                  "SET isDelete = :deleteTime "
                  "WHERE id = :id");

    QString deleteTime = QDateTime::currentDateTime()
                             .toString("yyyy-MM-dd HH:mm:ss");

    for (const QVariant &key : keys)
    {
        query.bindValue(":deleteTime", deleteTime);
        query.bindValue(":id", key);

        if (!query.exec()) {
            qWarning() << "Delete failed:" << query.lastError().text();
            database.rollback();
            return;
        }
    }

    database.commit();

    qDebug() << "Patients soft deleted:" << keys;


    extractPatientData();
}

void PatientList::extractPatientData()
{
    QVariantList resultList;

    QSqlDatabase database = DatabaseManager::instance().getReadConnection();

    QSqlQuery query(database);
    query.prepare(
        "SELECT * FROM med_device.patientsetting "
        "WHERE isDelete IS NULL "
        "AND timeDischarge IS NOT NULL "
        "ORDER BY timeDischarge DESC;"
    );



    if (!query.exec())
    {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }

    while (query.next())
    {
        QString key = query.value("id").toString();
        QString patientID = query.value("patientNo").toString();
        QString fname = query.value("firstName").toString();
        QString lname = query.value("lastName").toString();
        QString dischargeTime = query.value("timeDischarge").toString();

        //        qDebug() << "key: " << key.leftJustified (3, ' ')
        //                 << "\tPatientID" << patientID.leftJustified (5, ' ')
        //                 << "\tname: " << fname.leftJustified (12, ' ')
        //                 << "\tfamily: " << lname.leftJustified (12, ' ')
        //                 << "\tdischarge time" << dischargeTime;

        QVariantMap row;
        row["patientId"] = patientID;//query.value("patientNo");
        row["name"] = fname + " " + lname;
        row["dischargeTime"] = dischargeTime;
        row["key"] = key;
        //row["gender"] = query.value("gender");
        resultList.append(row);
    }


    RepPatientList myResult;
    myResult.setTimestamp (QDateTime::currentMSecsSinceEpoch());
    myResult.setPatientList (resultList);
    Q_EMIT sendPatientList (myResult);

    //qDebug() << "Fetched" << myResult.patientList ()<< "rows";
}
