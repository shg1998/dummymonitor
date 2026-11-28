#ifndef BEATROUTER_H
#define BEATROUTER_H

#include <QObject>

#include "types.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/eecg.h"

class BeatRouter : public QObject
{
    Q_OBJECT

public:
    explicit BeatRouter(QObject *parent = nullptr);

public Q_SLOTS:
    void getEcgSetting(RepEcgSetting value);
    void getHeartBeat(RepHeartBeat value);

    void getEcgParamResult(RepEcgParamResult value);
    void getSpO2ParamResult(RepSpO2ParamResult value);
    void getIbp1ParamResult(RepIbpParamResult value);
    void getIbp2ParamResult(RepIbpParamResult value);
    void resetValidity();

Q_SIGNALS:
    void sendOutHeartBeat(RepHeartBeat value);

private:
    bool isSelectedSource(int source) const;

    int m_hrSource {EnumECG::ECG_SOURCE_AUTO};

    bool m_ecgValid {false};
    bool m_spo2Valid {false};
    bool m_ibp1Valid {false};
    bool m_ibp2Valid {false};
};

#endif // BEATROUTER_H
