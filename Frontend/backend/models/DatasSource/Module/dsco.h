#ifndef DSCO_H
#define DSCO_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>

#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"



class DSCo: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP

public:
    explicit DSCo(QObject *parent = nullptr);


public slots:
    /* receive from server. */
    void inDataCO (RepCo  value);

private:

};

#endif // DSCO_H
