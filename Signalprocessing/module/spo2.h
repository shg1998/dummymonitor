#ifndef SPO2_H
#define SPO2_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"
#include "enumeration/espo2.h"
#include "enumeration/edevice.h"

using namespace EnumSPO2;
using namespace EnumDevice;
class Spo2: public QObject
{
    Q_OBJECT
public:
    explicit Spo2(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */
    void sendOutDeviceData(RepDeviceSetting value);
    void sendOutSpo2SignalData(RepSpO2Result value);
    void sendOutSpo2ParamData(RepSpO2ParamResult value);

public Q_SLOTS:
    /* receive from server. */
    void getRainbowData(RepRainbow value);
    void getIDeviceSettingData(RepDeviceSetting value);

private slots:
    void getSpo2SignalData(quint8 w1,quint8 w2);
    float masimoRound_10(quint16 Input,quint16 Limit,quint16 Divide,quint8 DigitPoint);
    RepSpO2Result deCodeSpo2Signal(quint8 w1,quint8 w2);
    void writetoFile(const QVector<quint8> &data);




private:

    int PLETHSignalAverage;
    uint8_t SPO2SignalBack;

    SPO2PARAM Spo2Param;

    DeviceConfig deviceconfig = {};

    //file
    QVector<quint8> file;
    qint16 contfile =0;
    int timestampCounter;


};

#endif // SPO2_H
