#ifndef DSRESP_H
#define DSRESP_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"
#include "types.h"
#include "enumeration/edb.h"
#include "enumeration/edevice.h"
#include "enumeration/eresp.h"

using namespace EnumDevice;
using namespace EnumRESP;
using namespace  EnumDB;

class DSResp: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    REP_PROPERTY(RepRespSetting,respSetting,RespSetting,MANUAL_EMIT)
    QML_EMIT(RepRespSetting,respSetting)

public:
    explicit DSResp(QObject *parent = nullptr);


     Q_INVOKABLE void updateParam();

Q_SIGNALS:
    // Receive from Server to  //ui
    void respResultChanged (RepRespParamResult value);

public Q_SLOTS:
    /* receive from server. */
    void getRespResult(RepRespParamResult value);
    void getRespSetting(RepRespSetting value);



private slots:


private:

    RepRespParamResult m_RespParamResult;




};

#endif // DSRESP_H
