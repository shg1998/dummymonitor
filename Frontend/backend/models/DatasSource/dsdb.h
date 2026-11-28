#ifndef DSDB_H
#define DSDB_H

#include <QObject>
#include <QQmlPropertyMap>
#include "extra/propertyhelper.h"
#include "rep_ipcGlobal_merged.h"

#include "enumeration/edb.h"


using namespace EnumDB;

class DSDB : public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP

    REP_PROPERTY(RepDBCom,dbCom,DBCom,MANUAL_EMIT)
    QML_EMIT(RepDBCom,dbCom)
public:
    explicit DSDB(QObject *parent = nullptr);


    Q_INVOKABLE void getParameterList();


public Q_SLOTS:
    // Receive from Server to  //ui
    void getDBCom(RepDBCom value);



signals:
    void tabularTrendsChanged (RepDBCom value);
    void graphicalTrendsChanged (RepDBCom value);
    void eventTrendsChanged (RepDBCom value);
    void disclosureDataChanged (RepDBCom value);
    void parameterListDataChanged (RepDBCom value);
    void rawEcgExportChanged (RepDBCom value);      // Maintenance > Export: result of the USB export
    void rawEcgRecordChanged (RepDBCom value);      // Maintenance > Export > Recording: status / result


private Q_SLOTS:

private:

    RepDBCom m_PatientList;

};

#endif // DSDB_H
