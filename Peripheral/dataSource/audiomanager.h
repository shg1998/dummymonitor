#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <QAudioDeviceInfo>
#include <QAudioFormat>
#include <QAudioOutput>
#include <QIODevice>
#include <QMutex>
#include <QString>
#include <QTimer>
#include <QVector>

#include <atomic>

class AudioManager : public QIODevice
{
    Q_OBJECT

public:
    enum Clip
    {
        AlarmHigh = 0,
        AlarmMedium,
        AlarmLow,
        Initial,
        Beat,
        Touch,
        Timer
    };

    enum class Health
    {
        NotInitialized,
        Initializing,
        Ready,
        Recovering,
        Unavailable,
        Stalled
    };
    Q_ENUM(Health)

    explicit AudioManager(QObject *parent = nullptr);
    ~AudioManager() override;

    void start();

    bool isReady() const;
    Health health() const;

    quint64 playAlarm(Clip clip, int volume);
    void stopAlarm();
    void setAlarmVolume(int volume);

    void playBeat(int volume, int toneLevel);
    void playTouch(int volume);
    void playTimer(int volume);

Q_SIGNALS:
    void alarmFinished(quint64 generation);

    void readyChanged(bool ready);
    void healthChanged(AudioManager::Health health);
    void outputError(QString message);

protected:
    qint64 readData(char *data, qint64 maxLength) override;
    qint64 writeData(
            const char *data,
            qint64 maxLength) override;

private Q_SLOTS:
    void handleOutputStateChanged(QAudio::State state);
    void recoverOutput();
    void checkOutputHealth();

private:
    struct Track
    {
        QVector<qint16> samples;

        double position = 0.0;
        double playbackRate = 1.0;

        int volume = 0;
        bool active = false;
        quint64 generation = 0;
    };
    void attemptInitialize();

    bool selectOutputFormat();
    bool loadClips();

    bool loadWav(
            Clip clip,
            const QString &resourcePath);

    QVector<qint16> convertToOutputRate(
            const QByteArray &pcm,
            int sourceRate,
            int sourceChannels) const;

    bool startOutput();
    void destroyOutput();
    void clearTracks();

    void scheduleRecovery(const QString &reason);

    void setReady(bool value);
    void setHealth(Health value);

    void startTrack(
            Track &track,
            Clip clip,
            int volume,
            double playbackRate = 1.0);

    qint32 takeSample(
            Track &track,
            bool *finished = nullptr);
    static double beatPlaybackRateForToneLevel(int toneLevel);
    static double beatVolumeCompensationForToneLevel(int toneLevel);

    static int normalizedVolume(int volume);

    static QString audioStateName(QAudio::State state);
    static QString audioErrorName(QAudio::Error error);

    QAudioDeviceInfo outputDevice;
    QAudioFormat outputFormat;
    QAudioOutput *audioOutput = nullptr;

    QTimer recoveryTimer;
    QTimer healthTimer;

    mutable QMutex tracksMutex;

    QVector<QVector<qint16>> clips;

    Track alarmTrack;
    Track beatTrack;
    Track touchTrack;
    Track timerTrack;

    std::atomic<quint64> renderedFrames{0};

    quint64 lastRenderedFrames = 0;
    quint64 alarmGeneration = 0;

    int stalledChecks = 0;
    int stableProgressChecks = 0;
    int recoveryAttempt = 0;

    Health currentHealth = Health::NotInitialized;

    bool started = false;
    bool ready = false;
    bool shuttingDown = false;
};

#endif // AUDIOMANAGER_H
