#include "rawecgrecorder.h"
#include "usbstorage.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QMetaObject>
#include <QStorageInfo>
#include <QVariantList>
#include <QtConcurrent>

const QString RawEcgRecorder::kDir = QStringLiteral("/home/Monitor/ecg_records");

RawEcgRecorder::RawEcgRecorder(QObject *parent)
    : QObject(parent)
{
    m_tick.setInterval(1000);
    connect(&m_tick, &QTimer::timeout, this, [this]() { onTick(); });
}

RawEcgRecorder::~RawEcgRecorder()
{
    if (m_active) {         // the service is going down: keep what has been recorded
        flush();
        m_file.close();
    }
}

void RawEcgRecorder::getDbComData(RepDBCom value)
{
    if (value.target() != EnumDB::DBCOMTARGET_RawEcgRecord_OPEN)
        return;

    const QString cmd = value.requestType();
    qDebug() << "[RECORD] request:" << cmd;

    if      (cmd == QLatin1String("start"))   startRecording();
    else if (cmd == QLatin1String("stop"))    { if (m_active) stopRecording(QStringLiteral("stopped")); else sendStatus(QStringLiteral("not_recording")); }
    else if (cmd == QLatin1String("copy"))    copyToUsb(false);
    else if (cmd == QLatin1String("move"))    copyToUsb(true);
    else if (cmd == QLatin1String("delete"))  deleteAll();
    else                                      sendStatus(QStringLiteral("status"));
}

void RawEcgRecorder::getEcgRawChosenData(RepEcgRawChosen value)
{
    if (!m_active)
        return;

    const QVector<ECG_RAWDATA_TYPE> &samples = value.ecgRawSignal();
    for (const ECG_RAWDATA_TYPE s : samples) {
        if (!m_first)
            m_buf += ',';
        m_first = false;
        m_buf += QByteArray::number(static_cast<uint>(s));
    }
    m_samples += samples.size();

    if (m_buf.size() >= 32 * 1024 && !flush())
        stopRecording(QStringLiteral("error"));
}

bool RawEcgRecorder::flush()
{
    if (m_buf.isEmpty() || !m_file.isOpen())
        return true;

    const bool ok = (m_file.write(m_buf) == m_buf.size());
    if (!ok)
        qWarning() << "[RECORD] write failed:" << m_file.errorString();
    m_buf.clear();
    return ok;
}

QStringList RawEcgRecorder::finishedFiles() const
{
    QStringList out;
    const QString running = m_active ? QFileInfo(m_file.fileName()).fileName() : QString();
    const QFileInfoList list = QDir(kDir).entryInfoList({ QStringLiteral("ecg_raw_*.txt") },
                                                        QDir::Files, QDir::Name);
    for (const QFileInfo &fi : list)
        if (fi.fileName() != running)
            out << fi.absoluteFilePath();
    return out;
}

void RawEcgRecorder::startRecording()
{
    if (m_active) { sendStatus(QStringLiteral("already")); return; }
    if (m_busy)   { sendStatus(QStringLiteral("busy"));    return; }

    QDir().mkpath(kDir);
    if (QStorageInfo(kDir).bytesAvailable() < kMinFreeBytes) {
        qWarning() << "[RECORD] not enough free space";
        sendStatus(QStringLiteral("no_space"));
        return;
    }

    m_stamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss"));
    m_file.setFileName(kDir + QStringLiteral("/ecg_raw_") + m_stamp + QStringLiteral(".txt"));
    if (!m_file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qWarning() << "[RECORD] cannot create" << m_file.fileName() << m_file.errorString();
        sendStatus(QStringLiteral("error"));
        return;
    }

    m_buf.clear();
    m_first   = true;
    m_samples = 0;
    m_active  = true;
    m_elapsed.start();
    m_tick.start();
    sendStatus(QStringLiteral("started"));
}

void RawEcgRecorder::stopRecording(const QString &state)
{
    if (!m_active)
        return;

    m_tick.stop();
    flush();
    m_file.close();
    m_active = false;

    const qint64 durationSec = (m_elapsed.elapsed() + 500) / 1000;
    const QString oldPath = m_file.fileName();
    QString finalState = state;
    QString extra;

    if (m_samples == 0) {
        QFile::remove(oldPath);                     // nothing came from the board: no empty file
        if (state == QLatin1String("stopped") || state == QLatin1String("limit"))
            finalState = QStringLiteral("no_signal");
    } else {
        extra = QStringLiteral("ecg_raw_%1_%2s_%3smp.txt").arg(m_stamp).arg(durationSec).arg(m_samples);
        if (!QFile::rename(oldPath, kDir + QLatin1Char('/') + extra))
            extra = QFileInfo(oldPath).fileName();
    }

    qDebug() << "[RECORD] finished:" << finalState << extra << m_samples << "samples," << durationSec << "s";
    sendStatus(finalState, extra);
}

void RawEcgRecorder::onTick()
{
    if (!m_active)
        return;

    if (!flush()) {
        stopRecording(QStringLiteral("error"));
        return;
    }
    if (m_elapsed.elapsed() >= kMaxSeconds * 1000LL) {
        stopRecording(QStringLiteral("limit"));
        return;
    }
    if (QStorageInfo(kDir).bytesAvailable() < kMinFreeBytes / 4) {
        stopRecording(QStringLiteral("no_space"));
        return;
    }
    sendStatus(QStringLiteral("status"));
}

void RawEcgRecorder::copyToUsb(bool removeAfter)
{
    if (m_active) { sendStatus(QStringLiteral("recording")); return; }
    if (m_busy.exchange(true)) { sendStatus(QStringLiteral("busy")); return; }

    const QStringList files = finishedFiles();
    if (files.isEmpty()) {
        m_busy = false;
        sendStatus(QStringLiteral("no_files"));
        return;
    }

    // mounting and writing to the (slow) flash must not stop the other jobs of the service
    QtConcurrent::run([this, files, removeAfter]() {
        QString state;
        int copiedCount = 0;

        bool mountedByUs = false;
        if (!UsbStorage::mount(mountedByUs)) {
            state = QStringLiteral("no_usb");
        } else {
            const QString destDir = UsbStorage::kPath + QStringLiteral("/ecg_raw_records");
            QDir().mkpath(destDir);

            bool allOk = true;
            QStringList verified;
            for (const QString &src : files) {
                const QString dst  = destDir + QLatin1Char('/') + QFileInfo(src).fileName();
                const qint64  size = QFileInfo(src).size();

                // the name holds start time, duration and sample count: the same name and size is the same recording
                bool good = QFileInfo::exists(dst) && QFileInfo(dst).size() == size;
                if (!good) {
                    QFile::remove(dst);
                    good = QFile::copy(src, dst) && QFileInfo(dst).size() == size;
                    if (!good)
                        QFile::remove(dst);             // no half-written file on the flash
                }
                if (good) { verified << src; ++copiedCount; }
                else      { allOk = false; qWarning() << "[RECORD] copy failed:" << src; }
            }
            UsbStorage::sync();

            if (removeAfter) {
                for (const QString &src : verified)     // only what is on the flash with the right size
                    QFile::remove(src);
            }

            state = allOk ? (removeAfter ? QStringLiteral("move_ok") : QStringLiteral("copy_ok"))
                          : QStringLiteral("copy_fail");

            if (mountedByUs)
                UsbStorage::umount();                   // flash can be pulled out safely
        }

        QMetaObject::invokeMethod(this, [this, state, copiedCount]() {
            m_busy = false;
            sendStatus(state, copiedCount);
        }, Qt::QueuedConnection);
    });
}

void RawEcgRecorder::deleteAll()
{
    if (m_active) { sendStatus(QStringLiteral("recording")); return; }
    if (m_busy)   { sendStatus(QStringLiteral("busy"));      return; }

    int removed = 0;
    for (const QString &f : finishedFiles())
        if (QFile::remove(f))
            ++removed;

    qDebug() << "[RECORD] deleted" << removed << "file(s)";
    sendStatus(QStringLiteral("deleted"), removed);
}

void RawEcgRecorder::sendStatus(const QString &state, const QVariant &extra)
{
    qint64 totalBytes = 0;
    const QStringList files = finishedFiles();
    for (const QString &f : files)
        totalBytes += QFileInfo(f).size();

    RepDBCom answer;
    answer.setTarget(EnumDB::DBCOMTARGET_RawEcgRecord_NOACTION);
    answer.setTimestamp(QDateTime::currentMSecsSinceEpoch());   // keeps two equal answers from being merged by the property
    answer.setRequestType(state);
    answer.setModel(QVariantList{ m_active,
                                  static_cast<qint64>(m_active ? m_elapsed.elapsed() / 1000 : 0),
                                  static_cast<qint64>(m_samples),
                                  static_cast<int>(files.size()),
                                  totalBytes,
                                  extra });
    emit sendOutDBComData(answer);
}
