#ifndef GAS_H
#define GAS_H
#include<QtSerialPort/QSerialPort>
#include<QtSerialPort/QtSerialPort>
#include<QtSerialPort/QSerialPortInfo>

#include <QObject>
#include <QVector>

#include "module/Simulator/gassimulator.h"
#include "types.h"
#include "rep_ipcGlobal_merged.h"

#include <enumeration/egas.h>

using namespace EnumGAS;
class GAS: public QObject
{
    Q_OBJECT
public:
    explicit  GAS(QObject *parent = 0);

    void Run();
    void Stop();


public Q_SLOTS:
    /* receive from server. */
    void DeviceStatus(RepDeviceSetting value);
    void getGasSettingData(RepGasSetting value);

    //Demo
    void getSimulatorGASData(RepGas value);
    void getSimulatorGASParamData(RepGasParamResult value);

Q_SIGNALS:
    void sendOutGASData(RepGas value);
    void sendOutGASParamData(RepGasParamResult value);

private slots:
    void openSerialPort();
    void closeSerialPort();
    void sendDefaultGASData();
    void sendDisconnectedParam();
    void onSensorTimeout();

    void writeData(const QByteArray &data);
    void handleError(QSerialPort::SerialPortError error);
    void showStatusMessage(const QString &message);
    void readData();
    void dataAnalyst();
    bool checkSUM(quint8 len);
    void writetoFile(const QVector<float> &data);
    void sendCommand(quint8 id, quint8 param);
    //Demo
    void simulatorGAS();




private:
    QTimer *_defaultDataTimer;
    QTimer *_watchdogTimer;

    QTimer *_simulatorGas;
    GasSimulator _GasSimulator;

    RepGasParamResult myGasParamData;
    RepGasSetting myGasSetting;


    // GASOutData  _OutData;
    QSerialPort *serial;
    QQueue<uint8_t> Qdata;
    QQueue<uint8_t> GasPacket;
    //
    QVector<float> file;
    qint16 contfile =0;


};

#endif // GAS_H
