#ifndef DSTEMP_H
#define DSTEMP_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

 #include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"
#include "enumeration/edb.h"

using namespace  EnumDB;

class DSTemp: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    REP_PROPERTY(RepTempSetting,tempSetting,TempSetting,MANUAL_EMIT)
    QML_EMIT(RepTempSetting,tempSetting)

public:
    explicit DSTemp(QObject *parent = nullptr);


Q_SIGNALS:
    // Receive from Server to  //ui
    void tempResultChanged (RepTempResult value);


public Q_SLOTS:
    /* receive from server. */
    void getTempResult (RepTempResult value);
    void getTempSetting (RepTempSetting value);


};

#endif // DSTEMP_H
