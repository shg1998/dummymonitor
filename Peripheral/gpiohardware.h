#ifndef GPIOHARDWARE_H
#define GPIOHARDWARE_H

#include <QObject>
#include <QTimer>
#include <QString>

struct gpiod_chip;
struct gpiod_line;

class GpioHardware : public QObject
{
    Q_OBJECT

public:
    enum class Health
    {
        NotInitialized,
        Initializing,
        Ready,
        Recovering,
        Unavailable,
        CommandFailed
    };

    explicit GpioHardware(QObject *parent = nullptr);
    ~GpioHardware() override;

    void initialize();

    bool isReady() const;
    Health health() const;
    QString lastError() const;

    bool setLine(int lineOffset, bool on);

    void release();

Q_SIGNALS:
    void readyChanged(bool ready);
    void healthChanged(GpioHardware::Health health);
    void hardwareError(QString message);

private Q_SLOTS:
    void retryInitialization();

private:
    bool requestLine(
            int lineOffset,
            gpiod_line **line,
            const char *consumerName);

    bool setLineValue(
            gpiod_line *line,
            int lineOffset,
            bool on);

    void setHealth(Health value);
    void fail(const QString &message);
    void scheduleRetry();

    gpiod_chip *gpioChip = nullptr;

    gpiod_line *redLine = nullptr;
    gpiod_line *yellowLine = nullptr;
    gpiod_line *cyanLine = nullptr;

    Health currentHealth = Health::NotInitialized;
    QString currentError;

    QTimer retryTimer;
    int retryAttempt = 0;

    bool initialized = false;
};

#endif // GPIOHARDWARE_H
