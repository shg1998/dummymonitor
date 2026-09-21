#ifndef SMN_H
#define SMN_H

#include <QObject>
#include <QTimer>
#include <QEventLoop>
#include <QThread>
#include <QDebug>
#include "enumeration/esmn.h"
#include "qmutex.h"
#include "types.h"
#include <QFile>
#include "downsample.h"
#include <enumeration/eecg.h>

using namespace EnumECG;
using namespace EnumSMN;

Q_GLOBAL_STATIC(CentralObject, _CObject);


class SMN: public QObject
{
    Q_OBJECT
public:
    explicit SMN(QObject *parent = 0);
    ~SMN();


signals:
    void workRequested();
    void valueChanged(QByteArray value);
    void finished();


public slots:
    void getSMN_ECG (const struct CentralObject_ECG&);
    void getSMN_SPO2(const struct CentralObject_SPO2&);
    void getSMN_NIBP(const struct CentralObject_NIBP&);
    void getSMN_Resp(const struct CentralObject_RESP&);
    void getSMN_TEMP(const struct CentralObject_TEMP&);
    void getSMN_IBP(const struct CentralObject_IBP&, int chanel);
    void getSMN_ALARM(const struct CentralObject_Alarm&);
    void doWork();
    void requestWork();
    void abort();


private slots:
    QByteArray SMNPacket();
    // QByteArray signalconvert(QVector<QVector<quint8> > data);
    QString codeSMN(int Dec,int count);
    void writetoFile(const QString &data);
    QString hex(int Dec);
    void remove();
    void removeAll();

private:
    char seq;
    uint8_t HostToSmn_CheckSum;

    bool _abort;
    bool _working;
    QMutex mutex;
    int contfile;

};

#endif // SMN_H
