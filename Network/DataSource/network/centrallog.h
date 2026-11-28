#ifndef CENTRALLOG_H
#define CENTRALLOG_H

#include <QString>
#include <QStringList>
#include <QFile>
#include <QDateTime>
#include <QMutex>
#include <QMutexLocker>
#include <QTextStream>

// Diagnostic log of the Central connection. It works in release builds too (qDebug is compiled out there).
// File: /home/Monitor/central_diag.log (or /tmp/central_diag.log when that folder is not writable).
// The file is emptied when it gets bigger than 1 MB, so it can stay on for ever.
inline void centralLog(const QString &line)
{
    static QMutex mutex;
    QMutexLocker locker(&mutex);

    const QStringList paths = { "/home/Monitor/central_diag.log", "/tmp/central_diag.log" };
    for (const QString &path : paths) {
        QFile file(path);
        if (file.size() > 1024 * 1024)
            file.remove();
        if (!file.open(QIODevice::Append | QIODevice::Text))
            continue;
        QTextStream out(&file);
        out << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz") << " " << line << "\n";
        return;
    }
}

#endif // CENTRALLOG_H
