#ifndef NIBP_H
#define NIBP_H

#include <QTimer>
#include<QtSerialPort/QSerialPort>
#include<QtSerialPort/QtSerialPort>
#include<QtSerialPort/QSerialPortInfo>
#include <QThread>
#include "types.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/enibp.h"
#include "enumeration/epatient.h"
#include "taskscheduler.h"
using namespace EnumNIBP;
using namespace EnumPATIENT;

struct NIBPConfig{
        int INTERVL;
        int INTERVLAUTOTIME;
        int INITIALPRESSURE;
        int PATIENTMODE;
};
struct NIBPResult{
        int MODULSTATUS;
        int MSGERROR;
        int SYS;
        int DIA;
        int MAP;
        int PR;
        QDateTime NEXTTIME;
};


class QQuickView;

class NIBP: public QObject
{
    Q_OBJECT
    public:
        explicit NIBP(QObject *parent = 0);
        ~NIBP();

        void Run();
        void Stop();
        void initConnections(void);
        void DeviceStatus(RepDeviceSetting value);
        void NibpSetting(RepNibpSetting value);
        void PatientSetting(RepPatientSetting value);


    Q_SIGNALS:

    void sendOutNIBPData(RepNibpResult value);
    void sendOutNIBPRtcpData(RepNibpRtcpResult value);
    void sendOutNIBPSetting(RepNibpSetting value);


    public slots:
        void setCommand(qint8 id);

    private slots:
        void openSerialPort();
        void closeSerialPort();
        void writeData(const QByteArray &data);
        void handleError(QSerialPort::SerialPortError error);
        void showStatusMessage(const QString &message);
        void readData();
        bool checkSUM(QByteArray Packet, QString len);
        void dataAnalyst(QByteArray NibpData);
      //  void getData();
        void StartNibp();
        QVector<QString> RegEx(QByteArray value);
        void setPressure();
        void stopScheduler();
        void sendResult();


    private:
        QSerialPort *serial;
        RepNibpSetting nibpconfig;
        RepPatientSetting nibpPatient;
        NIBPResult nibpresult = {};
        QByteArray Qdata;

        QThread *workerThread = nullptr;
        TaskScheduler *scheduler = nullptr;
};

#endif // NIBP_H
