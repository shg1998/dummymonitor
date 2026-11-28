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
    void getSMN_PATIENT(const struct CentralObject_Patient&);
    // waveform / setting inputs that are not part of the parameter structs
    void getSMN_IBP_SIGNAL(const QVector<quint8> &signal, int chanel);
    void getSMN_IBP_RAW(const QVector<quint16> &signal, int chanel);
    void getSMN_IBP_SETTING(int chanel, int highScale, int lowScale, int label, bool active);
    void resendPatient();
    void getSMN_LIMIT(int id, float high, float low, bool enabled, int level, int extra);
    void getSMN_GAS(const struct CentralObject_GAS&);
    void getSMN_NIBP_RTCP(int pressure);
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
    // _CObject is shared by every SMN instance (Ecg, Spo2, ... and the sender in TCP), so the lock
    // protecting it has to be shared as well
    static QMutex &sharedMutex();

    char seq;
    uint8_t HostToSmn_CheckSum;

    bool _abort;
    bool _working;
    QMutex &mutex;
    int contfile;

};

#endif // SMN_H
