#ifndef DSBFA_H
#define DSBFA_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"

class DSBfa: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    AUTO_PROPERTY(bool, isBfa, IsBfa)
    REP_PROPERTY(RepBfaSetting,bfaSetting,BfaSetting,MANUAL_EMIT)
    QML_EMIT(RepBfaSetting,bfaSetting)


public:
    explicit DSBfa(QObject *parent = nullptr);


Q_SIGNALS:
    // Receive from Server to  //ui
    void bfaResultChanged (RepBfa value);

public slots:
    /* receive from server. */
    void inDataBFA(RepBfa value);


private:

};

#endif // DSBFA_H
