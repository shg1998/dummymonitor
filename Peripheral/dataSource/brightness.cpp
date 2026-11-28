#include "brightness.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>

namespace
{
const QString DDCUTIL_PATH = QStringLiteral("/usr/bin/ddcutil");
const QString VCP_BRIGHTNESS = QStringLiteral("10");

constexpr int LEVEL_MIN = 10;                   /* never fully dark */
constexpr int LEVEL_MAX = 100;
constexpr int NIGHT_MODE_PERCENT = 40;          /* night mode shows 40% of the chosen level */

constexpr int PROCESS_TIMEOUT_MS = 10000;
constexpr int RETRY_MAX_DELAY_MS = 5000;
}

Brightness::Brightness(QObject *parent)
    : QObject(parent)
{
    retryTimer.setSingleShot(true);
    watchdog.setSingleShot(true);

    connect(
        &retryTimer,
        &QTimer::timeout,
        this,
        &Brightness::apply
    );

    /* a hung ddcutil is killed, which ends in finished() -> fail() -> retry */
    connect(
        &watchdog,
        &QTimer::timeout,
        &process,
        &QProcess::kill
    );

    connect(
        &process,
        QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
        this,
        &Brightness::processFinished
    );

    connect(
        &process,
        &QProcess::errorOccurred,
        this,
        [this](QProcess::ProcessError error)
        {
            /* a crash also emits finished(), only a failed start does not */
            if (error == QProcess::FailedToStart)
            {
                watchdog.stop();
                fail(QStringLiteral("Cannot start %1").arg(DDCUTIL_PATH));
            }
        }
    );
}

void Brightness::getBrightness(RepBrightness value)
{
    if (value.level() <= 0)
    {
        return;                     /* nothing sent by the UI yet */
    }

    desiredLevel = effectiveLevel(value);

    if (!retryTimer.isActive())
    {
        apply();
    }
}

int Brightness::effectiveLevel(const RepBrightness &value)
{
    int level = qBound(LEVEL_MIN, value.level(), LEVEL_MAX);

    if (value.nightMode() != 0)
    {
        level = qMax(LEVEL_MIN, level * NIGHT_MODE_PERCENT / 100);
    }

    return level;
}

/* "/sys/class/drm/card1-HDMI-A-1/ddc" -> ".../i2c-20" -> "20". Looked up on every
   call, the connector (card number, HDMI port) can differ between boards. */
QString Brightness::hdmiDdcBus()
{
    const QDir drm(QStringLiteral("/sys/class/drm"));
    const QStringList connectors =
            drm.entryList(QStringList() << QStringLiteral("card*-HDMI-A-*"),
                          QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QString &connector : connectors)
    {
        QFile status(drm.filePath(connector) + QStringLiteral("/status"));

        if (!status.open(QIODevice::ReadOnly) ||
            status.readAll().trimmed() != "connected")
        {
            continue;
        }

        const QString bus = QFileInfo(
                    drm.filePath(connector) + QStringLiteral("/ddc")
                    ).canonicalFilePath().section(QStringLiteral("i2c-"), -1);

        bool isNumber = false;
        bus.toInt(&isNumber);

        if (isNumber)
        {
            return bus;
        }
    }

    return QString();
}

void Brightness::apply()
{
    if (process.state() != QProcess::NotRunning ||
        desiredLevel < 0 ||
        desiredLevel == appliedLevel)
    {
        return;
    }

    runningLevel = desiredLevel;

    QStringList arguments;
    arguments << QStringLiteral("--noverify");

    const QString bus = hdmiDdcBus();

    if (!bus.isEmpty())
    {
        arguments << QStringLiteral("--bus") << bus;
    }

    arguments << QStringLiteral("setvcp")
              << VCP_BRIGHTNESS
              << QString::number(runningLevel);

    process.start(DDCUTIL_PATH, arguments);
    watchdog.start(PROCESS_TIMEOUT_MS);
}

void Brightness::processFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    watchdog.stop();

    if (exitStatus == QProcess::NormalExit && exitCode == 0)
    {
        appliedLevel = runningLevel;
        retryAttempt = 0;
        lastError.clear();

        apply();                    /* the user may have moved the slider meanwhile */
        return;
    }

    fail(QStringLiteral("ddcutil failed (exit %1): %2")
         .arg(exitCode)
         .arg(QString::fromLocal8Bit(process.readAllStandardError()).trimmed()));
}

void Brightness::fail(const QString &message)
{
    if (message != lastError)
    {
        lastError = message;
        qWarning() << "Brightness error:" << message;
    }

    const int delay = qMin(
                RETRY_MAX_DELAY_MS,
                250 * (1 << qMin(retryAttempt, 4)));

    ++retryAttempt;
    retryTimer.start(delay);
}
