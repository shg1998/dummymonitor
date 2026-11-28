#ifndef BFA_H
#define BFA_H
#include<QtSerialPort/QSerialPort>
#include<QtSerialPort/QtSerialPort>
#include<QtSerialPort/QSerialPortInfo>

#include <QObject>
#include <QVector>

#include "module/Simulator/bfasimulator.h"
#include "types.h"
#include "rep_ipcGlobal_merged.h"


#define BFA_CONNECTION_TIMEOUT_MS         2000
#define BFA_CONNECTION_CHECK_INTERVAL_MS   100


class BFA: public QObject
{
    Q_OBJECT
public:
    explicit  BFA(QObject *parent = 0);

    void Run();
    void Stop();
    void DeviceStatus(RepDeviceSetting value);

    void setHeartbeatInterval(int milliseconds);
    void resetConnectionState();
    bool isDataFlowing();

Q_SIGNALS:
    void sendOutBFAData(RepBfa value);

public Q_SLOTS:
    void getSimulatorBfaData(RepBfa value);

private slots:
    void openSerialPort();
    void closeSerialPort();
    void writeData(const QByteArray &data);
    void handleError(QSerialPort::SerialPortError error);
    void showStatusMessage(const QString &message);
    void readData();
    void dataAnalyst();
    bool checkSUM(quint8 len);
    void calc_crc(quint8 Data);

    void simulatorBFA();

    void sendHeartbeatPacket();
       void checkConnection();
       void sendTestPacket();




private:
    QTimer *_simulatorBFA;
    BFASimulator _BFASimulator;

    QSerialPort *serial;
    QQueue<uint8_t> Qdata;
    QQueue<uint8_t> BFAPacket;
    qint16 CRC_temp=0;

    QTimer *_heartbeatTimer;
        QTimer *_connectionCheckTimer;
        bool _isConnected;
        int _heartbeatInterval;
        qint64 _lastDataReceived;
        int _connectionTimeout;
};

#endif // BFA_H
