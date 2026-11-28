#include "rawecgexporter.h"
#include "databasemanager.h"
#include "usbstorage.h"

#include <QDataStream>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMetaObject>
#include <QProcess>
#include <QSqlError>
#include <QSqlQuery>
#include <QStorageInfo>
#include <QVariantList>
#include <QtConcurrent>

RawEcgExporter::RawEcgExporter(QObject *parent)
    : QObject(parent)
{
}

void RawEcgExporter::getDbComData(RepDBCom value)
{
    if (value.target() != EnumDB::DBCOMTARGET_RawEcgExport_OPEN)
        return;

    if (m_running.exchange(true)) {
        Result busy;
        busy.state = QStringLiteral("busy");
        reply(busy);
        return;
    }

    qDebug() << "[EXPORT] raw ECG export requested";

    // The export reads the table and writes to a (slow) USB flash: do it off the main thread.
    QtConcurrent::run([this]() {
        const Result r = runExport();
        m_running = false;
        QMetaObject::invokeMethod(this, [this, r]() { reply(r); }, Qt::QueuedConnection);
    });
}

void RawEcgExporter::reply(const Result &r)
{
    qDebug() << "[EXPORT] result:" << r.state << r.rows << r.fileName;

    RepDBCom answer;
    answer.setTarget(EnumDB::DBCOMTARGET_RawEcgExport_NOACTION);
    answer.setTimestamp(QDateTime::currentMSecsSinceEpoch());   // keeps two equal answers from being merged by the property
    answer.setRequestType(r.state);
    answer.setModel(QVariantList{ r.rows, r.fileName });
    emit sendOutDBComData(answer);
}

RawEcgExporter::Result RawEcgExporter::runExport()
{
    Result res;

    const QString connName = QStringLiteral("rawecg_export_%1").arg(QDateTime::currentMSecsSinceEpoch());
    {
        QSqlDatabase db = DatabaseManager::instance().createDedicatedReadConnection(connName);
        if (!db.isValid() || !db.isOpen()) {
            qWarning() << "[EXPORT] cannot open a database connection";
            res.state = QStringLiteral("error");
            QSqlDatabase::removeDatabase(connName);
            return res;
        }

        // 1) what is there to export (ids only: the blobs are read one row at a time to keep the memory small)
        QList<qint64> ids;
        {
            QSqlQuery q(db);
            q.setForwardOnly(true);
            if (!q.exec(QStringLiteral("SELECT id FROM alarmrawecg ORDER BY `timestamp`, id"))) {
                qWarning() << "[EXPORT] id query failed:" << q.lastError().text();
                res.state = QStringLiteral("error");
            } else {
                while (q.next())
                    ids << q.value(0).toLongLong();
            }
        }

        if (res.state.isEmpty() && ids.isEmpty())
            res.state = QStringLiteral("no_data");

        // 2) USB flash
        bool mountedByUs = false;
        if (res.state.isEmpty() && !UsbStorage::mount(mountedByUs))
            res.state = QStringLiteral("no_usb");

        // 3) the file
        if (res.state.isEmpty()) {
            const QString baseName = QStringLiteral("alarm_raw_ecg_%1.csv")
                    .arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss")));
            const QString finalPath = UsbStorage::kPath + QLatin1Char('/') + baseName;
            const QString tmpPath   = finalPath + QStringLiteral(".part");

            QFile file(tmpPath);
            if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                qWarning() << "[EXPORT] cannot create" << tmpPath << file.errorString();
                res.state = QStringLiteral("error");
            } else {
                file.write("DateTime,AlarmName,rawData\n");

                QSqlQuery q(db);
                q.setForwardOnly(true);
                q.prepare(QStringLiteral("SELECT `timestamp`, alarmName, rawData FROM alarmrawecg WHERE id = ?"));

                bool ok = true;
                int written = 0;
                for (qint64 id : ids) {
                    q.bindValue(0, id);
                    if (!q.exec()) {
                        qWarning() << "[EXPORT] row query failed:" << q.lastError().text();
                        ok = false;
                        break;
                    }
                    if (!q.next())
                        continue;       // removed by the cleanup in the meantime

                    QVector<quint16> samples;
                    const QByteArray raw = qUncompress(q.value(2).toByteArray());
                    if (!raw.isEmpty()) {
                        QDataStream stream(raw);
                        stream >> samples;
                    }

                    QByteArray line;
                    line.reserve(samples.size() * 6 + 96);
                    line += q.value(0).toDateTime().toString(QStringLiteral("yyyy-MM-dd hh:mm:ss")).toUtf8();
                    line += ',';
                    line += q.value(1).toString().toUtf8();
                    line += ",\"";
                    for (int i = 0; i < samples.size(); ++i) {
                        if (i) line += ' ';
                        line += QByteArray::number(static_cast<uint>(samples[i]));
                    }
                    line += "\"\n";

                    if (file.write(line) != line.size()) {
                        qWarning() << "[EXPORT] write failed:" << file.errorString();
                        ok = false;
                        break;
                    }
                    ++written;
                }
                q.finish();

                ok = ok && file.flush();
                file.close();

                if (ok) {
                    QFile::remove(finalPath);
                    ok = QFile::rename(tmpPath, finalPath);
                }
                if (!ok) {
                    QFile::remove(tmpPath);
                    res.state = QStringLiteral("error");
                } else {
                    res.state    = QStringLiteral("ok");
                    res.rows     = written;
                    res.fileName = baseName;
                }
            }
        }

        if (mountedByUs)
            UsbStorage::umount();            // flash can be pulled out safely
        else if (res.state == QLatin1String("ok"))
            UsbStorage::sync();

        db.close();
    }
    QSqlDatabase::removeDatabase(connName);

    return res;
}
