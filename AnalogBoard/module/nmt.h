#ifndef NMT_H
#define NMT_H
#include<QtSerialPort/QSerialPort>
#include<QtSerialPort/QtSerialPort>
#include<QtSerialPort/QSerialPortInfo>
#include <QObject>
#include "rep_ipcGlobal_merged.h"

class NMT: public QObject
{
    Q_OBJECT
public:
    explicit NMT(QObject *parent = 0);

    void Run();
    void Stop();

    public Q_SLOTS:

    Q_SIGNALS:

    private slots:
    void openSerialPort();
    void closeSerialPort();
    void writeData(const QByteArray &data);
    void handleError(QSerialPort::SerialPortError error);
    void showStatusMessage(const QString &message);
    void readData_1();
    void readData();
    void dataAnalyst(const QByteArray &frame);
    bool checkSUM(quint8 len);
    void writetoFile(const QVector<float> &data);

    private:
     QSerialPort *serial;
     QByteArray rxBuffer;
};

#endif // NMT_H
