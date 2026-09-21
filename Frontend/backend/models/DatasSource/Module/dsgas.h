#ifndef DSGAS_H
#define DSGAS_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "extra/propertyhelper.h"
#include "rep_ipcGlobal_merged.h"

class DSGas: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    AUTO_PROPERTY(bool, isGas, IsGas)
    REP_PROPERTY(RepGasSetting,gasSetting,GasSetting,MANUAL_EMIT)
    QML_EMIT(RepGasSetting,gasSetting)
public:
   explicit DSGas(QObject *parent = nullptr);

Q_SIGNALS:
    // Receive from Server to  //ui
    void gasResultChanged (RepGasParamResult value);

public slots:
    /* receive from server. */
    void inDataGasParam (RepGasParamResult value);

private:
};

#endif // DSGAS_H
