#ifndef RAWECGRECORDER_H
#define RAWECGRECORDER_H

#include <QByteArray>
#include <QElapsedTimer>
#include <QFile>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QVariant>
#include <atomic>

#include "rep_ipcGlobal_merged.h"
#include "enumeration/edb.h"

// Maintenance > Export > Recording: manual recording of the raw ECG (RepEcgRawChosen, lead II) into a text file.
//
//   request  (UI -> DB) : RepDBCom.target = DBCOMTARGET_RawEcgRecord_OPEN, RepDBCom.requestType =
//                           "start"   begin a recording (max kMaxSeconds, stops by itself after that)
//                           "stop"    end the running recording
//                           "status"  just send the status
//                           "copy"    copy the finished recordings to the USB flash
//                           "move"    copy to the USB flash, then delete from this device what was copied (verified by size)
//                           "delete"  delete all the finished recordings
//   response (DB -> UI) : RepDBCom.target = DBCOMTARGET_RawEcgRecord_NOACTION, once a second while recording and after every request
//                           requestType = "status" | "started" | "stopped" | "limit" | "no_signal" | "already" | "not_recording" | "no_space" |
//                                         "error" | "busy" | "recording" | "no_files" | "no_usb" | "copy_ok" | "move_ok" |
//                                         "copy_fail" | "deleted"
//                           model = [recording(bool), elapsedSec, samples, fileCount, totalBytes, extra]
//                                   extra = number of files copied / deleted, or the file name of a finished recording
//
// File: <kDir>/ecg_raw_<yyyyMMdd_HHmmss>_<duration>s_<samples>smp.txt, only numbers, samples separated by ',' (one line).
// Sample rate = samples / duration. Copy / delete run in a worker thread.
class RawEcgRecorder : public QObject
{
    Q_OBJECT
public:
    explicit RawEcgRecorder(QObject *parent = nullptr);
    ~RawEcgRecorder() override;

    void getDbComData(RepDBCom value);
    void getEcgRawChosenData(RepEcgRawChosen value);

signals:
    void sendOutDBComData(RepDBCom data);

private:
    static const QString kDir;                       // where the recordings are kept on this device
    static const int     kMaxSeconds    = 30 * 60;   // a recording stops by itself after this
    static const qint64  kMinFreeBytes  = 200LL * 1024 * 1024;   // refuse to start with less free space

    void startRecording();
    void stopRecording(const QString &state);        // state: "stopped" | "limit"
    void onTick();
    bool flush();                                    // false when writing to the file failed
    void copyToUsb(bool removeAfter);
    void deleteAll();
    void sendStatus(const QString &state, const QVariant &extra = QVariant());
    QStringList finishedFiles() const;               // full paths, the running recording excluded

    bool          m_active  = false;
    bool          m_first   = true;                  // no ',' before the first sample
    qint64        m_samples = 0;
    QFile         m_file;
    QByteArray    m_buf;
    QElapsedTimer m_elapsed;
    QString       m_stamp;                           // yyyyMMdd_HHmmss of the start
    QTimer        m_tick;

    std::atomic<bool> m_busy{false};                 // copy / delete is running
};

#endif // RAWECGRECORDER_H
