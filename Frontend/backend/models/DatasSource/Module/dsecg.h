#ifndef DSECG_H
#define DSECG_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>
#include <QMap>
#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"
#include <QtConcurrent>

#include <enumeration/edevice.h>
#include <enumeration/eecg.h>
#include <enumeration/edb.h>
#include <enumeration/eecg.h>
#include <types.h>

using namespace EnumDevice;
using namespace EnumECG;
using namespace  EnumDB;


class DSEcg: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    Q_PROPERTY(QVariantList stValue READ stValue WRITE setStValue NOTIFY stValueChanged FINAL)
    AUTO_PROPERTY(int,stCurrentLead,StCurrentLead)
    Q_PROPERTY(QMap<QString, QVariant> arrPerMinValue READ arrPerMinValue WRITE setArrPerMinValue NOTIFY ArrPerMinValueChanged FINAL)
    Q_PROPERTY(bool canRelearn READ canRelearn  WRITE setCanRelearn  NOTIFY canRelearnChanged FINAL)

    REP_PROPERTY(RepEcgSetting,ecgSetting,EcgSetting,MANUAL_EMIT)
    QML_EMIT(RepEcgSetting,ecgSetting)

    public:
        explicit DSEcg(QObject *parent = nullptr);
    bool canRelearn() const;
    void setCanRelearn(bool newRelearn);

    QMap<QString, QVariant> arrPerMinValue() const;
    void setArrPerMinValue(const QMap<QString, QVariant> &newArrPerMinValue);

    QVariantList stValue() const;
    void setStValue(const QVariantList &newStValue);


    Q_INVOKABLE bool isWire10();

    Q_INVOKABLE void updateParam();

Q_SIGNALS:
    // Receive from Server to  //ui
    void ecgParamResultChanged(RepEcgParamResult value);
    void ecgResultChanged(RepEcgResult value);
    void canRelearnChanged(bool newCanRelearn);
    void bufferSTUpdated(QVector<QVector<int>> data);
    void ArrPerMinValueChanged();
    void stDataUpdated(const QVector<int> &newData);

    void stValueChanged();

public Q_SLOTS:
    // Receive from Server to  //ui
    void getEcgResult(RepEcgResult value);
    void getEcgResultParam(RepEcgParamResult value);
    void getECGFlagData(RepEcgFlag value);

    // Revice from db
    void getEcgSetting(RepEcgSetting value);






private Q_SLOTS:


private:
    QTimer m_stTimer;
    bool m_canRelearn;
    QMap<QString, QVariant> m_arrPerMinValue;
    QMap<int, QVariant> m_stData;
    QVariantList m_stValue;
    QVector<QVector<int>> m_lastStBeatTemplate;
    bool _isWire10=false;


    RepEcgParamResult m_EcgParamResult;


};

#endif // DSECG_H
