// myclient.h

#ifndef TCP_H
#define TCP_H

#include <QThread>
#include <QTcpSocket>
#include <QTimer>
#include <QDate>
#include <QTime>
#include <QHash>
#include <QDebug>
#include "DataSource/module/protocol/SMN/smn.h"
#include "qtcpserver.h"
#include "rep_ipcGlobal_merged.h"

#include "enumeration/enetwork.h"

using namespace EnumNETWORK;

class TCP : public QThread
{
    Q_OBJECT
public:
    explicit TCP(QObject *parent = 0);
    ~TCP();

    void getNetworkSetting(RepNetworkSetting value);
    void getPatientSetting(RepPatientSetting value);
    void setStandby(bool value);    // UI standby: nothing is sent to Central until Resume Monitor
    void cleanup(); // متد جدید برای پاکسازی

signals:
    void onDisconnectSocket();
    // true while the Central station is connected to this monitor
    void centralConnectionChanged(bool connected);
    // command of the Central that another service has to execute (target 1 = NIBP : command 1 start, 2 stop)
    void remoteCommand(int target, int command);

public slots:
    void serverRun(int port);
    void serverStop();
    void handleSocketError(QAbstractSocket::SocketError socketError); // هندل خطا
    // closes every Central connection (the Central side is gone / does not know us any more).
    // The server keeps listening, so the Central can connect again as soon as it is identified.
    void dropConnections();
    // closes only the connections that were accepted before this time (ms since epoch)
    void dropConnectionsBefore(qint64 ms);

private slots:
    void newConnection();
    void readyRead();
    void disconnected();
    void TaskResult(QByteArray value);
    void onBytesWritten();
    void onWatchdog();

private:
    bool isCentral = false;
    bool serverWanted = false;
    int serverPort = 0;
    QTcpServer *server;
    QList<QTcpSocket*> clientSockets; // لیست برای مدیریت چندین کلاینت
    QHash<QTcpSocket*, QByteArray> rxBuffers;     // not yet complete packets received from the Central
    QHash<QTcpSocket*, qint64> lastWriteProgress; // last time the socket accepted/sent data (ms since epoch)
    QHash<QTcpSocket*, qint64> acceptedAt;        // when the connection was accepted (ms since epoch)
    QThread *thread;
    SMN *worker;
    CentralAdress _CentralAdress;
    QTimer *watchdog;

    void cleanupSockets(); // پاکسازی سوکت‌ها
    void updateCentralConnection();
    void configureSocket(QTcpSocket *socket);
    void removeSocket(QTcpSocket *socket);
    void dropSocket(QTcpSocket *socket);
    void parseCentralData(QTcpSocket *socket);
    void handleCentralCode(int code, const QByteArray &data);
    void applyCentralTime();
    QDate pendingDate;
    QTime pendingTime;
    int statTick = 0;
    qint64 sentPackets = 0;
    qint64 skippedPackets = 0;
    qint64 rxBytes = 0;
    qint64 lastWriteAt = 0;                 // main thread write jitter diagnostics
    qint64 minWriteGap = 1000000, maxWriteGap = 0;
    bool centralConnected = false;
    bool standby = false;
};
#endif // TCP_H
