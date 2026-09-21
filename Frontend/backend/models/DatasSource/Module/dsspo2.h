#ifndef DSSPO2_H
#define DSSPO2_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"
#include "enumeration/edevice.h"
#include "enumeration/espo2.h"
#include "enumeration/edb.h"


using namespace EnumDevice;
using namespace EnumSPO2;
using namespace  EnumDB;

class DSSpo2: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    REP_PROPERTY(RepSpo2Setting,spo2Setting,Spo2Setting,MANUAL_EMIT)
    QML_EMIT(RepSpo2Setting,spo2Setting)


public:
    explicit DSSpo2(QObject *parent = nullptr);

    Q_INVOKABLE void updateParam();

Q_SIGNALS:
    // Receive from Server to  //ui
    void spo2ResultChanged (RepSpO2Result value);
    void spo2ParamResultChanged(RepSpO2ParamResult value);


public Q_SLOTS:
    /* receive from server. */
    void getSpo2Result(RepSpO2Result value);
    void getSpo2ResultParam(RepSpO2ParamResult value);


    // Revice from db
    void getSpo2Setting(RepSpo2Setting value);




private Q_SLOTS:


private:
    QVector<quint8> m_spo2DataBuff;
    QVector<QPointF> m_dataSpO2;
    int m_downSampleNum;
    int m_columnPoint;
    qreal m_countSpO2;
    qreal m_countSpO2_Sync;
    int m_numPositiveSlope;
    int m_numNegativeSlope;

    QVector<quint8> m_bestPoint;

    float MaxY;
    qreal SweepSync;


    bool _demo;

    RepSpO2Result m_SpO2Result;

};

#endif // DSSPO2_H
