#ifndef O3_H
#define O3_H
#include<QtSerialPort/QSerialPort>
#include<QtSerialPort/QtSerialPort>
#include<QtSerialPort/QSerialPortInfo>

#include <QObject>
#include <QVector>

#include "types.h"
#include "rep_ipcGlobal_merged.h"


class O3: public QObject
{
    Q_OBJECT
public:
    explicit O3(QObject *parent = 0);

    void Run();
    void Stop();

private slots:
    void openSerialPort();
    void closeSerialPort();
    void writeData(const QByteArray &data);
    void handleError(QSerialPort::SerialPortError error);
    void showStatusMessage(const QString &message);
    void readData();
    void dataAnalyst();

private:
QSerialPort *serial;
QQueue<uint8_t> Qdata;
QQueue<uint8_t> O3Packet;
};

#endif // O3_H
