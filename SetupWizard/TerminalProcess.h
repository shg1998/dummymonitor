// terminalprocess.h
#pragma once
#include <QProcess>
#include <QDebug>
#include <QtConcurrent>       // <-- اضافه شود

class TerminalProcess : public QProcess
{
    Q_OBJECT
    Q_PROPERTY(QString output READ output NOTIFY outputChanged)

public:
    explicit TerminalProcess(QObject *parent = nullptr)
        : QProcess(parent), m_setupRunning(false)
    {
        connect(this, &QProcess::readyReadStandardOutput, [this]() {
            m_output += readAllStandardOutput();
            emit outputChanged();
        });
        connect(this, &QProcess::readyReadStandardError, [this]() {
            m_output += readAllStandardError();
            emit outputChanged();
        });
    }

    Q_INVOKABLE void startShell() {
        start("/bin/bash", QStringList() << "-i");
    }

    Q_INVOKABLE void writeCommand(const QString &cmd) {
        write(cmd.toUtf8() + "\n");
    }

    Q_INVOKABLE void finish() {
        if (m_setupRunning)
            return;
        m_setupRunning = true;

        QString script = R"(
           set -e

           echo "=== START SETUP ==="

           # تابع fail
           fail() {
             echo "ERROR: $1"
             exit 1
           }

           # 1. expand filesystem
           echo "Expanding filesystem..."

           raspi-config nonint do_expand_rootfs || fail "Expand command failed"

           # چک اضافه (اختیاری ولی حرفه‌ای)
           if [ $? -ne 0 ]; then
             fail "Expand returned non-zero"
           fi

           echo "Expand step OK"

           # 2. اجرای سرویس‌ها
           echo "Starting services..."

           cd /home/Monitor || fail "cd failed"

           chmod +x startAllService.sh || fail "chmod failed"

           ./startAllService.sh || fail "Service script failed"

           echo "Services started OK"

           # 3. sync
           sync || fail "sync failed"

           echo "Sync done"

           # 4. ساخت setup_done فقط در صورت موفقیت کامل
           DIR="/root/.config/SAADAT.CO"
           FILE="$DIR/setup_done"

           mkdir -p "$DIR" || fail "mkdir failed"
           echo "done" > "$FILE" || fail "write file failed"

           echo "Setup_done created"

           echo "=== FINISHED SUCCESSFULLY ==="
           )";

        QtConcurrent::run([this, script]() {
            QProcess proc;
            proc.start("/bin/bash", QStringList() << "-c" << script);
            proc.waitForFinished(-1);
            int exitCode = proc.exitCode();
            bool success = (exitCode == 0 && proc.exitStatus() == QProcess::NormalExit);

            QMetaObject::invokeMethod(this, [this, success]() {
                m_setupRunning = false;
                if (success) {
                    qDebug() << "Setup succeeded, rebooting...";
                    QProcess::startDetached("reboot");
                } else {
                    qDebug() << "Setup failed! setup_done NOT created. Reboot cancelled.";
                }
                emit setupFinished(success);
            }, Qt::QueuedConnection);
        });
    }

    QString output() const { return m_output; }

signals:
    void outputChanged();
    void setupFinished(bool success);

private:
    QString m_output;
    bool m_setupRunning;
};
