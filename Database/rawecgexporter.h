#ifndef RAWECGEXPORTER_H
#define RAWECGEXPORTER_H

#include <QObject>
#include <QString>
#include <atomic>

#include "rep_ipcGlobal_merged.h"
#include "enumeration/edb.h"

// Maintenance > Export: writes the raw ECG of the stored ECG alarms (table `alarmrawecg`) to a CSV file on the USB flash.
//
//   request  (UI -> DB) : RepDBCom.target = DBCOMTARGET_RawEcgExport_OPEN
//   response (DB -> UI) : RepDBCom.target = DBCOMTARGET_RawEcgExport_NOACTION
//                         requestType = "ok" | "no_usb" | "no_data" | "busy" | "error"
//                         model       = [exported row count, file name]
//
// CSV columns: DateTime, AlarmName, rawData (samples separated by a space, one row per alarm).
// The job runs in a worker thread so the service keeps recording while the (slow) USB write is going on.
class RawEcgExporter : public QObject
{
    Q_OBJECT
public:
    explicit RawEcgExporter(QObject *parent = nullptr);

    void getDbComData(RepDBCom value);

signals:
    void sendOutDBComData(RepDBCom data);

private:
    struct Result {
        QString state;      // see above
        int     rows = 0;
        QString fileName;
    };

    Result runExport();
    void   reply(const Result &r);

    std::atomic<bool> m_running{false};

};

#endif // RAWECGEXPORTER_H
