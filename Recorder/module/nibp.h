#ifndef NIBP_H
#define NIBP_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>

class Nibp : public QObject
{
    Q_OBJECT
public:
    explicit Nibp(QObject *parent = nullptr);
    RepNibpResult lastNibpParamResult() const;

public Q_SLOTS:

    void getNibpResult(RepNibpResult value);
    void getNibpSetting(RepNibpSetting value);

signals:

private:
    RepNibpResult _lastNibpParamResult;
};

#endif // NIBP_H
