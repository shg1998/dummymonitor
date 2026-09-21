#ifndef PARAMETERLIST_H
#define PARAMETERLIST_H

#include <QObject>

#include "rep_ipcGlobal_merged.h"

#include "enumeration/edb.h"

using namespace EnumDB;
class Parameterlist: public QObject
{
    Q_OBJECT
public:
    explicit Parameterlist(QObject *parent = nullptr);

public Q_SLOTS:
    // Receive data from server
    void getNibpResultData(RepNibpResult value);
    void getPatientSettingData(RepPatientSetting value);

signals:
    void sendOutDBComData(RepDBCom data);

private:
    void loadLast20Trend();

    qint64 m_currentPatientId = -1;

    QVariantList m_medicalDataPoints;
};

#endif // PARAMETERLIST_H
