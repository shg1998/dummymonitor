#ifndef TEMP_H
#define TEMP_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>

class Temp : public QObject
{
    Q_OBJECT
public:
    explicit Temp(QObject *parent = nullptr);
    RepTempResult  lastTempParamResult() const;

public Q_SLOTS:
                // Receive from Server to  //ui

    void getTempResultParam(RepTempResult value);
    void getTempSettingData(RepTempSetting value);

signals:

private:
    RepTempResult _lastTempParamResult;
};

#endif // TEMP_H
