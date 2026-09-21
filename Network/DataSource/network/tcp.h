// myclient.h

#ifndef TCP_H
#define TCP_H

#include <QThread>
#include <QTcpSocket>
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
    void cleanup(); // متد جدید برای پاکسازی

signals:
    void onDisconnectSocket();

public slots:
    void serverRun(int port);
    void serverStop();
    void handleSocketError(QAbstractSocket::SocketError socketError); // هندل خطا

private slots:
    void newConnection();
    void readyRead();
    void disconnected();
    void TaskResult(QByteArray value);

private:
    bool isCentral;
    QTcpServer *server;
    QList<QTcpSocket*> clientSockets; // لیست برای مدیریت چندین کلاینت
    QThread *thread;
    SMN *worker;
    CentralAdress _CentralAdress;

    void cleanupSockets(); // پاکسازی سوکت‌ها
};
#endif // TCP_H
