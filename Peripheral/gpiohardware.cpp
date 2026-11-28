#include "gpiohardware.h"

#include <gpiod.h>

#include <QDebug>

#include <cerrno>
#include <cstring>

namespace
{
constexpr char GPIO_CHIP_NAME[] = "gpiochip0";
constexpr char GPIO_CONSUMER_NAME[] = "BedPrph";

constexpr int PIN_RED = 26;
constexpr int PIN_YELLOW = 16;
constexpr int PIN_CYAN = 11;

constexpr int GPIO_RETRY_MAX_DELAY_MS = 5000;
}

GpioHardware::GpioHardware(QObject *parent)
    : QObject(parent)
{
    retryTimer.setSingleShot(true);

    connect(
        &retryTimer,
        &QTimer::timeout,
        this,
        &GpioHardware::retryInitialization);
}

GpioHardware::~GpioHardware()
{
    retryTimer.stop();
    release();
}

void GpioHardware::initialize()
{
    if (initialized)
    {
        return;
    }

    retryTimer.stop();
    setHealth(Health::Initializing);

    release();

    gpioChip = gpiod_chip_open_by_name(GPIO_CHIP_NAME);

    if (!gpioChip)
    {
        fail(QStringLiteral(
                 "Cannot open GPIO chip %1: %2")
             .arg(QString::fromLatin1(GPIO_CHIP_NAME))
             .arg(QString::fromLocal8Bit(std::strerror(errno))));
        return;
    }

    if (!requestLine(PIN_RED, &redLine, GPIO_CONSUMER_NAME) ||
            !requestLine(PIN_YELLOW, &yellowLine, GPIO_CONSUMER_NAME) ||
            !requestLine(PIN_CYAN, &cyanLine, GPIO_CONSUMER_NAME))
    {
        fail(QStringLiteral("Cannot request one or more GPIO lines"));
        return;
    }

    initialized = true;
    retryAttempt = 0;
    currentError.clear();

    setHealth(Health::Ready);

//    qInfo() << "GpioHardware ready:"
//            << GPIO_CHIP_NAME
//            << "red" << PIN_RED
//            << "yellow" << PIN_YELLOW
//            << "cyan" << PIN_CYAN;

    Q_EMIT readyChanged(true);
}

bool GpioHardware::requestLine(
        int lineOffset,
        gpiod_line **line,
        const char *consumerName)
{
    if (!gpioChip || !line)
    {
        return false;
    }

    *line = gpiod_chip_get_line(gpioChip, lineOffset);

    if (!*line)
    {
        qWarning() << "Cannot get GPIO line:"
                   << lineOffset
                   << strerror(errno);
        return false;
    }

    if (gpiod_line_request_output(
                *line,
                consumerName,
                0) < 0)
    {
        qWarning() << "Cannot request GPIO output:"
                   << lineOffset
                   << strerror(errno);
        *line = nullptr;
        return false;
    }

    return true;
}

bool GpioHardware::isReady() const
{
    return initialized &&
            currentHealth == Health::Ready;
}

GpioHardware::Health GpioHardware::health() const
{
    return currentHealth;
}

QString GpioHardware::lastError() const
{
    return currentError;
}

bool GpioHardware::setLine(int lineOffset, bool on)
{
    if (!isReady())
    {
        qWarning() << "GPIO command ignored; hardware is not ready:"
                   << lineOffset
                   << on;
        return false;
    }

    gpiod_line *line = nullptr;

    switch (lineOffset)
    {
    case PIN_RED:
        line = redLine;
        break;

    case PIN_YELLOW:
        line = yellowLine;
        break;

    case PIN_CYAN:
        line = cyanLine;
        break;

    default:
        fail(QStringLiteral("Unknown GPIO line: %1")
             .arg(lineOffset));
        return false;
    }

    return setLineValue(line, lineOffset, on);
}

bool GpioHardware::setLineValue(
        gpiod_line *line,
        int lineOffset,
        bool on)
{
    if (!line)
    {
        fail(QStringLiteral("GPIO line is null: %1")
             .arg(lineOffset));
        return false;
    }

    if (gpiod_line_set_value(line, on ? 1 : 0) < 0)
    {
        fail(QStringLiteral(
                 "GPIO write failed for line %1: %2")
             .arg(lineOffset)
             .arg(QString::fromLocal8Bit(std::strerror(errno))));
        return false;
    }

    return true;
}

void GpioHardware::release()
{
    const bool wasReady = initialized;

    retryTimer.stop();

    if (redLine)
    {
        gpiod_line_release(redLine);
        redLine = nullptr;
    }

    if (yellowLine)
    {
        gpiod_line_release(yellowLine);
        yellowLine = nullptr;
    }

    if (cyanLine)
    {
        gpiod_line_release(cyanLine);
        cyanLine = nullptr;
    }

    if (gpioChip)
    {
        gpiod_chip_close(gpioChip);
        gpioChip = nullptr;
    }

    initialized = false;

    if (wasReady)
    {
        Q_EMIT readyChanged(false);
    }
}

void GpioHardware::setHealth(Health value)
{
    if (currentHealth == value)
    {
        return;
    }

    currentHealth = value;
    Q_EMIT healthChanged(currentHealth);
}

void GpioHardware::fail(const QString &message)
{
    currentError = message;
    qWarning() << "GpioHardware error:" << message;

    Q_EMIT hardwareError(message);

    release();
    setHealth(Health::Unavailable);

    scheduleRetry();
}

void GpioHardware::scheduleRetry()
{
    const int shift = qMin(retryAttempt, 4);
    const int delay = qMin(
                GPIO_RETRY_MAX_DELAY_MS,
                250 * (1 << shift));

    ++retryAttempt;

//    qInfo() << "GpioHardware retry scheduled:"
//            << delay
//            << "ms"
//            << "attempt"
//            << retryAttempt;

    setHealth(Health::Recovering);
    retryTimer.start(delay);
}

void GpioHardware::retryInitialization()
{
    initialize();
}
