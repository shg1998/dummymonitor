#ifndef DSIBP_H
#define DSIBP_H


#include <QtCore/QObject>
#include <QMetaProperty>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"

#include "enumeration/eresp.h"
#include "enumeration/edevice.h"
#include "enumeration/eibp.h"
#include "enumeration/edb.h"


using namespace EnumDevice;
using namespace EnumIBP;
using namespace  EnumDB;


class DSIbp: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP

    REP_PROPERTY(RepIbpSetting,ibp1Setting,Ibp1Setting,MANUAL_EMIT)
    REP_PROPERTY(RepIbpSetting,ibp2Setting,Ibp2Setting,MANUAL_EMIT)
    REP_PROPERTY(RepIbpSetting,ibp3Setting,Ibp3Setting,MANUAL_EMIT)
    REP_PROPERTY(RepIbpSetting,ibp4Setting,Ibp4Setting,MANUAL_EMIT)

    QML_EMIT(RepIBPSetting,ibp1Setting)
    QML_EMIT(RepIBPSetting,ibp2Setting)
    QML_EMIT(RepIBPSetting,ibp3Setting)
    QML_EMIT(RepIBPSetting,ibp4Setting)



public:
    explicit DSIbp(QObject *parent = nullptr);



    Q_INVOKABLE void updateParam();


Q_SIGNALS:
    // Receive from Server to  //ui
    void ibp1ResultChanged (RepIbpParamResult value);
    void ibp2ResultChanged (RepIbpParamResult value);
    void ibp3ResultChanged (RepIbpParamResult value);
    void ibp4ResultChanged (RepIbpParamResult value);


public Q_SLOTS:
    /* receive from server. */
    void getIbp1Result (RepIbpParamResult value);
    void getIbp2Result (RepIbpParamResult value);
    void getIbp3Result (RepIbpParamResult value);
    void getIbp4Result (RepIbpParamResult value);

    void getIbp1Setting (RepIbpSetting value);
    void getIbp2Setting (RepIbpSetting value);
    void getIbp3Setting (RepIbpSetting value);
    void getIbp4Setting (RepIbpSetting value);




private Q_SLOTS:

private:

    RepIbpParamResult m_Ibp1ParamResult;
    RepIbpParamResult m_Ibp2ParamResult;
    RepIbpParamResult m_Ibp3ParamResult;
    RepIbpParamResult m_Ibp4ParamResult;


};

#endif // DSIBP_H
