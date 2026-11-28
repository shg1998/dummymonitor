#include "audiomanager.h"
#include "qdatetime.h"

#include <QDebug>
#include <QFile>
#include <QMetaObject>
#include <QMutexLocker>
#include <QtGlobal>

#include <cmath>
#include <cstring>

namespace
{

constexpr int AUDIO_BUFFER_DURATION_US = 100000;
constexpr int AUDIO_HEALTH_INTERVAL_MS = 1000;
constexpr int AUDIO_STALL_LIMIT = 3;
constexpr int AUDIO_RECOVERY_MAX_DELAY_MS = 5000;

quint16 readLe16(
        const QByteArray &data,
        int offset)
{
    const auto *bytes =
            reinterpret_cast<const uchar *>(
                data.constData() + offset);

    return quint16(bytes[0]) |
            (quint16(bytes[1]) << 8);
}

quint32 readLe32(
        const QByteArray &data,
        int offset)
{
    const auto *bytes =
            reinterpret_cast<const uchar *>(
                data.constData() + offset);

    return quint32(bytes[0]) |
            (quint32(bytes[1]) << 8) |
            (quint32(bytes[2]) << 16) |
            (quint32(bytes[3]) << 24);
}

}

AudioManager::AudioManager(QObject *parent)
    : QIODevice(parent),
      clips(Timer + 1)
{
    recoveryTimer.setSingleShot(true);

    connect(
        &recoveryTimer,
        &QTimer::timeout,
        this,
        &AudioManager::recoverOutput
    );

    healthTimer.setInterval(
        AUDIO_HEALTH_INTERVAL_MS
    );

    connect(
        &healthTimer,
        &QTimer::timeout,
        this,
        &AudioManager::checkOutputHealth
    );
}

AudioManager::~AudioManager()
{
    shuttingDown = true;

    recoveryTimer.stop();
    healthTimer.stop();

    if (audioOutput)
    {
        disconnect(
            audioOutput,
            nullptr,
            this,
            nullptr
        );

        audioOutput->stop();
        delete audioOutput;
        audioOutput = nullptr;
    }

    close();
}

void AudioManager::start()
{
    if (started || shuttingDown)
    {
        return;
    }

    started = true;

//    qInfo() << "AudioManager starting";

    attemptInitialize();
}

bool AudioManager::isReady() const
{
    return ready;
}

AudioManager::Health AudioManager::health() const
{
    return currentHealth;
}

void AudioManager::attemptInitialize()
{
    if (!started || shuttingDown)
    {
        return;
    }

    recoveryTimer.stop();
    healthTimer.stop();

    setReady(false);
    setHealth(Health::Initializing);

    destroyOutput();
    clearTracks();

    outputDevice = QAudioDeviceInfo();
    outputFormat = QAudioFormat();

    for (QVector<qint16> &clip : clips)
    {
        clip.clear();
    }

//    qInfo() << "AudioManager initialization attempt:"
//            << recoveryAttempt + 1;

    if (!selectOutputFormat())
    {
        scheduleRecovery(
            QStringLiteral(
                "No usable ALSA output device or PCM format"
            )
        );
        return;
    }

    if (!loadClips())
    {
        scheduleRecovery(
            QStringLiteral(
                "One or more audio clips could not be loaded"
            )
        );
        return;
    }

    if (!open(QIODevice::ReadOnly))
    {
        scheduleRecovery(
            QStringLiteral(
                "Audio PCM source QIODevice could not be opened"
            )
        );
        return;
    }

    if (!startOutput())
    {
        const QString errorName =
                audioOutput
                ? audioErrorName(audioOutput->error())
                : QStringLiteral("UnknownError");

        scheduleRecovery(
            QStringLiteral(
                "QAudioOutput could not start: %1"
            ).arg(errorName)
        );
        return;
    }

    renderedFrames.store(
        0,
        std::memory_order_relaxed
    );

    lastRenderedFrames = 0;
    stalledChecks = 0;
    stableProgressChecks = 0;

    setReady(true);
    setHealth(Health::Ready);

    healthTimer.start();

//    qInfo() << "AudioManager ready:"
//            << "device"
//            << outputDevice.deviceName()
//            << "rate"
//            << outputFormat.sampleRate()
//            << "channels"
//            << outputFormat.channelCount()
//            << "buffer"
//            << audioOutput->bufferSize();
}

bool AudioManager::selectOutputFormat()
{
    const QList<QAudioDeviceInfo> devices =
            QAudioDeviceInfo::availableDevices(
                QAudio::AudioOutput
            );

    QAudioDeviceInfo alsaFallback;

    for (const QAudioDeviceInfo &device : devices)
    {
        if (device.realm().compare(
                    QStringLiteral("alsa"),
                    Qt::CaseInsensitive) != 0)
        {
            continue;
        }

        if (alsaFallback.isNull())
        {
            alsaFallback = device;
        }

        if (device.deviceName().contains(
                    QStringLiteral("Headphones"),
                    Qt::CaseInsensitive))
        {
            outputDevice = device;
            break;
        }
    }

    if (outputDevice.isNull())
    {
        outputDevice = alsaFallback;
    }

    if (outputDevice.isNull())
    {
        qWarning()
                << "AudioManager: no ALSA output device";
        return false;
    }

    const QList<int> sampleRates =
    {
        48000,
        44100,
        24000,
        10000
    };

    const QList<int> channelCounts =
    {
        2,
        1
    };

    for (int sampleRate : sampleRates)
    {
        for (int channelCount : channelCounts)
        {
            QAudioFormat candidate;

            candidate.setCodec(
                QStringLiteral("audio/pcm")
            );

            candidate.setSampleRate(sampleRate);
            candidate.setChannelCount(channelCount);
            candidate.setSampleSize(16);

            candidate.setSampleType(
                QAudioFormat::SignedInt
            );

            candidate.setByteOrder(
                QAudioFormat::LittleEndian
            );

            if (outputDevice.isFormatSupported(
                        candidate))
            {
                outputFormat = candidate;

//                qInfo()
//                        << "AudioManager selected output:"
//                        << outputDevice.realm()
//                        << outputDevice.deviceName()
//                        << sampleRate
//                        << channelCount;

                return true;
            }
        }
    }

    const QAudioFormat preferred =
            outputDevice.preferredFormat();

    qWarning()
            << "AudioManager unsupported format:"
            << "codec" << preferred.codec()
            << "rate" << preferred.sampleRate()
            << "channels"
            << preferred.channelCount()
            << "size"
            << preferred.sampleSize()
            << "type"
            << int(preferred.sampleType());

    return false;
}

bool AudioManager::loadClips()
{
    bool result = true;

    result = loadWav(
                AlarmHigh,
                QStringLiteral(
                    ":/sounds/sound/high_.wav"
                )) && result;

    result = loadWav(
                AlarmMedium,
                QStringLiteral(
                    ":/sounds/sound/medium_.wav"
                )) && result;

    result = loadWav(
                AlarmLow,
                QStringLiteral(
                    ":/sounds/sound/low_.wav"
                )) && result;

    result = loadWav(
                Initial,
                QStringLiteral(
                    ":/sounds/sound/initialSound.wav"
                )) && result;

    result = loadWav(
                Beat,
                QStringLiteral(
                    ":/sounds/sound/HeartBeat.wav"
                )) && result;

    result = loadWav(
                Touch,
                QStringLiteral(
                    ":/sounds/sound/touch.wav"
                )) && result;

    result = loadWav(
                Timer,
                QStringLiteral(
                    ":/sounds/sound/monitorTouch_2.wav"
                )) && result;

    return result;
}

bool AudioManager::loadWav(
        Clip clip,
        const QString &resourcePath)
{
    QFile file(resourcePath);

    if (!file.open(QIODevice::ReadOnly))
    {
        qWarning()
                << "AudioManager cannot open clip:"
                << resourcePath;

        return false;
    }

    const QByteArray wav = file.readAll();

    if (wav.size() < 44 ||
        wav.mid(0, 4) != "RIFF" ||
        wav.mid(8, 4) != "WAVE")
    {
        qWarning()
                << "AudioManager invalid WAV header:"
                << resourcePath;

        return false;
    }

    int audioFormat = 0;
    int sourceChannels = 0;
    int sourceRate = 0;
    int bitsPerSample = 0;

    QByteArray pcm;

    int offset = 12;

    while (offset + 8 <= wav.size())
    {
        const QByteArray chunkId =
                wav.mid(offset, 4);

        const quint32 chunkSize =
                readLe32(wav, offset + 4);

        const int chunkData = offset + 8;

        if (chunkData + qint64(chunkSize) >
                wav.size())
        {
            qWarning()
                    << "AudioManager invalid WAV chunk:"
                    << resourcePath;

            return false;
        }

        if (chunkId == "fmt " &&
            chunkSize >= 16)
        {
            audioFormat =
                    readLe16(wav, chunkData);

            sourceChannels =
                    readLe16(
                        wav,
                        chunkData + 2
                    );

            sourceRate =
                    int(readLe32(
                            wav,
                            chunkData + 4
                        ));

            bitsPerSample =
                    readLe16(
                        wav,
                        chunkData + 14
                    );
        }
        else if (chunkId == "data")
        {
            pcm = wav.mid(
                chunkData,
                int(chunkSize)
            );
        }

        offset =
                chunkData +
                int(chunkSize) +
                int(chunkSize & 1U);
    }

    if (audioFormat != 1 ||
        sourceChannels < 1 ||
        sourceRate <= 0 ||
        bitsPerSample != 16 ||
        pcm.isEmpty())
    {
        qWarning()
                << "AudioManager unsupported WAV:"
                << resourcePath
                << "format" << audioFormat
                << "channels" << sourceChannels
                << "rate" << sourceRate
                << "bits" << bitsPerSample
                << "bytes" << pcm.size();

        return false;
    }

    clips[int(clip)] =
            convertToOutputRate(
                pcm,
                sourceRate,
                sourceChannels
            );

    if (clips[int(clip)].isEmpty())
    {
        qWarning()
                << "AudioManager empty converted clip:"
                << resourcePath;

        return false;
    }

    return true;
}

QVector<qint16>
AudioManager::convertToOutputRate(
        const QByteArray &pcm,
        int sourceRate,
        int sourceChannels) const
{
    const int bytesPerFrame =
            sourceChannels *
            int(sizeof(qint16));

    const int sourceFrames =
            pcm.size() / bytesPerFrame;

    if (sourceFrames <= 0)
    {
        return {};
    }

    QVector<qint16> monoSource(
        sourceFrames
    );

    for (int frame = 0;
         frame < sourceFrames;
         ++frame)
    {
        qint32 sum = 0;

        for (int channel = 0;
             channel < sourceChannels;
             ++channel)
        {
            const int sampleOffset =
                    frame * bytesPerFrame +
                    channel * 2;

            sum += qint16(
                readLe16(
                    pcm,
                    sampleOffset
                )
            );
        }

        monoSource[frame] =
                qint16(
                    sum / sourceChannels
                );
    }

    const int outputFrames =
            qMax(
                1,
                int(std::ceil(
                        double(sourceFrames) *
                        double(
                            outputFormat.sampleRate()
                        ) /
                        double(sourceRate)
                    ))
            );

    QVector<qint16> converted(
        outputFrames
    );

    const double sourceStep =
            double(sourceRate) /
            double(outputFormat.sampleRate());

    for (int frame = 0;
         frame < outputFrames;
         ++frame)
    {
        const double sourcePosition =
                frame * sourceStep;

        const int left =
                qMin(
                    int(sourcePosition),
                    sourceFrames - 1
                );

        const int right =
                qMin(
                    left + 1,
                    sourceFrames - 1
                );

        const double fraction =
                sourcePosition - left;

        const double sample =
                monoSource[left] *
                (1.0 - fraction) +
                monoSource[right] *
                fraction;

        converted[frame] =
                qint16(
                    qBound(
                        -32768,
                        int(std::lround(sample)),
                        32767
                    )
                );
    }

    return converted;
}

bool AudioManager::startOutput()
{
    if (shuttingDown ||
        outputDevice.isNull() ||
        !outputFormat.isValid() ||
        !isOpen())
    {
        return false;
    }

    audioOutput =
            new QAudioOutput(
                outputDevice,
                outputFormat,
                this
            );

    audioOutput->setBufferSize(
        outputFormat.bytesForDuration(
            AUDIO_BUFFER_DURATION_US
        )
    );

    connect(
        audioOutput,
        &QAudioOutput::stateChanged,
        this,
        &AudioManager::handleOutputStateChanged
    );

    renderedFrames.store(
        0,
        std::memory_order_relaxed
    );

    audioOutput->start(this);

//    qInfo()
//            << "AudioManager output start:"
//            << "state"
//            << audioStateName(
//                audioOutput->state()
//            )
//            << "error"
//            << audioErrorName(
//                audioOutput->error()
//            )
//            << "buffer"
//            << audioOutput->bufferSize();

    if (audioOutput->error() !=
            QAudio::NoError)
    {
        return false;
    }

    if (audioOutput->state() ==
            QAudio::StoppedState)
    {
        return false;
    }

    return true;
}

void AudioManager::destroyOutput()
{
    healthTimer.stop();

    if (audioOutput)
    {
        disconnect(
            audioOutput,
            nullptr,
            this,
            nullptr
        );

        audioOutput->stop();
        audioOutput->deleteLater();
        audioOutput = nullptr;
    }

    if (isOpen())
    {
        close();
    }
}

void AudioManager::clearTracks()
{
    QMutexLocker locker(&tracksMutex);

    ++alarmGeneration;

    alarmTrack.active = false;
    alarmTrack.samples.clear();
    alarmTrack.position = 0.0;

    beatTrack.active = false;
    beatTrack.samples.clear();
    beatTrack.position = 0;

    touchTrack.active = false;
    touchTrack.samples.clear();
    touchTrack.position = 0;

    timerTrack.active = false;
    timerTrack.samples.clear();
    timerTrack.position = 0;
}

void AudioManager::handleOutputStateChanged(
        QAudio::State state)
{
    if (!audioOutput || shuttingDown)
    {
        return;
    }

    const QAudio::Error error =
            audioOutput->error();

//    qInfo()
//            << "AudioManager output state:"
//            << audioStateName(state)
//            << "error"
//            << audioErrorName(error);

    if (error != QAudio::NoError)
    {
        const QString reason =
                QStringLiteral(
                    "Audio output error: state=%1 error=%2"
                )
                .arg(audioStateName(state))
                .arg(audioErrorName(error));

        QTimer::singleShot(
            0,
            this,
            [this, reason]()
            {
                scheduleRecovery(reason);
            }
        );

        return;
    }

    if (state == QAudio::StoppedState ||
        state == QAudio::SuspendedState)
    {
        const QString reason =
                QStringLiteral(
                    "Unexpected audio state: %1"
                ).arg(audioStateName(state));

        QTimer::singleShot(
            0,
            this,
            [this, reason]()
            {
                scheduleRecovery(reason);
            }
        );
    }
}

void AudioManager::scheduleRecovery(
        const QString &reason)
{
    if (shuttingDown ||
        recoveryTimer.isActive())
    {
        return;
    }

    setReady(false);
    setHealth(Health::Recovering);

    clearTracks();
    destroyOutput();

    const int shift =
            qMin(recoveryAttempt, 4);

    const int delay =
            qMin(
                AUDIO_RECOVERY_MAX_DELAY_MS,
                250 * (1 << shift)
            );

    ++recoveryAttempt;

    const QString message =
            QStringLiteral(
                "%1; attempt=%2 retryDelay=%3ms"
            )
            .arg(reason)
            .arg(recoveryAttempt)
            .arg(delay);

    qWarning()
            << "AudioManager recovery:"
            << message;

    Q_EMIT outputError(message);

    recoveryTimer.start(delay);
}

void AudioManager::recoverOutput()
{
    if (shuttingDown)
    {
        return;
    }

//    qInfo()
//            << "AudioManager recovery attempt:"
//            << recoveryAttempt;

    attemptInitialize();
}

void AudioManager::checkOutputHealth()
{
    if (!ready ||
        !audioOutput ||
        shuttingDown)
    {
        return;
    }

    const QAudio::State state =
            audioOutput->state();

    const QAudio::Error error =
            audioOutput->error();

    if (error != QAudio::NoError)
    {
        scheduleRecovery(
            QStringLiteral(
                "Health check detected error: %1"
            ).arg(audioErrorName(error))
        );

        return;
    }

    if (state == QAudio::StoppedState ||
        state == QAudio::SuspendedState)
    {
        scheduleRecovery(
            QStringLiteral(
                "Health check detected state: %1"
            ).arg(audioStateName(state))
        );

        return;
    }

    const quint64 currentFrames =
            renderedFrames.load(
                std::memory_order_relaxed
            );

    if (currentFrames == lastRenderedFrames)
    {
        ++stalledChecks;
        stableProgressChecks = 0;

        qWarning()
                << "AudioManager no render progress:"
                << "count" << stalledChecks
                << "state"
                << audioStateName(state)
                << "frames"
                << currentFrames;

        if (stalledChecks >=
                AUDIO_STALL_LIMIT)
        {
            setHealth(Health::Stalled);

            scheduleRecovery(
                QStringLiteral(
                    "Audio output stalled with no render progress"
                )
            );
        }

        return;
    }

    lastRenderedFrames = currentFrames;
    stalledChecks = 0;

    ++stableProgressChecks;

    if (stableProgressChecks >= 2)
    {
        recoveryAttempt = 0;
        stableProgressChecks = 2;
    }

    if (currentHealth != Health::Ready)
    {
        setHealth(Health::Ready);
    }
}

void AudioManager::setReady(bool value)
{
    if (ready == value)
    {
        return;
    }

    ready = value;

    Q_EMIT readyChanged(ready);
}

void AudioManager::setHealth(Health value)
{
    if (currentHealth == value)
    {
        return;
    }

    currentHealth = value;

    Q_EMIT healthChanged(currentHealth);
}

int AudioManager::normalizedVolume(int volume)
{
    return qBound(0, volume, 100);
}

void AudioManager::startTrack(
        Track &track,
        Clip clip,
        int volume,
        double playbackRate)
{
    track.samples = clips.value(int(clip));
    track.position = 0.0;
    track.playbackRate = qBound(0.25, playbackRate, 4.0);
    track.volume = normalizedVolume(volume);
    track.active = !track.samples.isEmpty();
}

quint64 AudioManager::playAlarm(
        Clip clip,
        int volume)
{
    if (!ready)
    {
        qWarning()
                << "AudioManager alarm pending:"
                << "output is not ready";

        return 0;
    }

    QMutexLocker locker(&tracksMutex);

    ++alarmGeneration;

    startTrack(
        alarmTrack,
        clip,
        volume
    );

    alarmTrack.generation =
            alarmGeneration;

//    qInfo()
//            << "AudioManager play alarm:"
//            << int(clip)
//            << normalizedVolume(volume)
//            << alarmTrack.samples.size()
//            << alarmTrack.active;

    return alarmGeneration;
}

void AudioManager::stopAlarm()
{
    QMutexLocker locker(&tracksMutex);

    ++alarmGeneration;

    alarmTrack.active = false;
    alarmTrack.samples.clear();
    alarmTrack.position = 0.0;
}

void AudioManager::setAlarmVolume(int volume)
{
    QMutexLocker locker(&tracksMutex);

    alarmTrack.volume =
            normalizedVolume(volume);
}

void AudioManager::playBeat(int volume, int toneLevel)
{
    QMutexLocker locker(&tracksMutex);

    const int safeToneLevel =
            qBound(0, toneLevel, 6);

    const double playbackRate =
            beatPlaybackRateForToneLevel(safeToneLevel);

    const double volumeCompensation =
            beatVolumeCompensationForToneLevel(safeToneLevel);

    const int compensatedVolume =
            normalizedVolume(
                int(std::lround(
                        double(volume) *
                        volumeCompensation
                ))
            );

    startTrack(
        beatTrack,
        Beat,
        compensatedVolume,
        playbackRate
    );

//    qInfo().noquote()
//            << "[AUDIO_MANAGER][PLAY_BEAT]"
//            << "toneLevel=" << safeToneLevel
//            << "playbackRate=" << playbackRate
//            << "inputVolume=" << volume
//            << "compensation=" << volumeCompensation
//            << "outputVolume=" << compensatedVolume;
}

double AudioManager::beatVolumeCompensationForToneLevel(int toneLevel)
{
    static const double compensation[] =
    {
        1.00,  // level 0: SpO2 >= 98
        1.00,  // level 1: SpO2 95..97
        1.00,  // level 2: SpO2 90..94
        1.15,  // level 3: SpO2 85..89
        1.25,  // level 4: SpO2 80..84
        1.40,  // level 5: SpO2 75..79
        1.30   // level 6: SpO2 < 75
    };

    const int safeLevel =
            qBound(0, toneLevel, 6);
    return compensation[safeLevel];
}

void AudioManager::playTouch(int volume)
{
    if (!ready)
    {
        return;
    }

    QMutexLocker locker(&tracksMutex);

    startTrack(
        touchTrack,
        Touch,
        volume
    );
}

void AudioManager::playTimer(int volume)
{
    if (!ready)
    {
        return;
    }

    QMutexLocker locker(&tracksMutex);

    startTrack(
        timerTrack,
        Timer,
        volume
    );
}

qint32 AudioManager::takeSample(Track &track, bool *finished)
{
    if (!track.active ||
        track.samples.isEmpty() ||
        track.position >= double(track.samples.size()))
    {
        return 0;
    }

    const int leftIndex = qMin(
                int(track.position),
                track.samples.size() - 1);

    const int rightIndex = qMin(
                leftIndex + 1,
                track.samples.size() - 1);

    const double fraction =
            track.position - double(leftIndex);

    const double leftSample =
            double(track.samples.at(leftIndex));

    const double rightSample =
            double(track.samples.at(rightIndex));

    const double interpolatedSample =
            leftSample +
            ((rightSample - leftSample) * fraction);

    const qint32 sample =
            qint32(std::lround(interpolatedSample)) *
            track.volume / 100;

    track.position += track.playbackRate;

    if (track.position >= double(track.samples.size()))
    {
        track.active = false;
        track.position = 0.0;

        if (finished)
        {
            *finished = true;
        }
    }

    return sample;
}

qint64 AudioManager::readData(
        char *data,
        qint64 maxLength)
{
    if (!data || maxLength <= 0)
    {
        return 0;
    }

    std::memset(
        data,
        0,
        size_t(maxLength)
    );

    const int channelCount =
            outputFormat.channelCount();

    if (channelCount <= 0)
    {
        return maxLength;
    }

    const int frameBytes =
            channelCount *
            int(sizeof(qint16));

    const qint64 frameCount =
            maxLength / frameBytes;

    quint64 finishedAlarmGeneration = 0;

    {
        QMutexLocker locker(&tracksMutex);

        for (qint64 frame = 0;
             frame < frameCount;
             ++frame)
        {
            bool alarmEnded = false;

            qint32 mixed =
                    takeSample(
                        alarmTrack,
                        &alarmEnded
                    );

            mixed += takeSample(beatTrack);
            mixed += takeSample(touchTrack);
            mixed += takeSample(timerTrack);

            if (alarmEnded)
            {
                finishedAlarmGeneration =
                        alarmTrack.generation;
            }

            const qint16 outputSample =
                    qint16(
                        qBound(
                            -32768,
                            mixed,
                            32767
                        )
                    );

            for (int channel = 0;
                 channel < channelCount;
                 ++channel)
            {
                const qint64 byteOffset =
                        frame * frameBytes +
                        channel * 2;

                data[byteOffset] =
                        char(
                            quint16(outputSample) &
                            0xffU
                        );

                data[byteOffset + 1] =
                        char(
                            (quint16(outputSample) >>
                             8) &
                            0xffU
                        );
            }
        }
    }

    renderedFrames.fetch_add(
        quint64(frameCount),
        std::memory_order_relaxed
    );

    if (finishedAlarmGeneration != 0)
    {
        QMetaObject::invokeMethod(
            this,
            [this, finishedAlarmGeneration]()
            {
                Q_EMIT alarmFinished(
                    finishedAlarmGeneration
                );
            },
            Qt::QueuedConnection
        );
    }

    return maxLength;
}

qint64 AudioManager::writeData(
        const char *,
        qint64)
{
    return -1;
}

QString AudioManager::audioStateName(
        QAudio::State state)
{
    switch (state)
    {
    case QAudio::ActiveState:
        return QStringLiteral("ActiveState");

    case QAudio::SuspendedState:
        return QStringLiteral("SuspendedState");

    case QAudio::StoppedState:
        return QStringLiteral("StoppedState");

    case QAudio::IdleState:
        return QStringLiteral("IdleState");
    }

    return QStringLiteral("UnknownState");
}

QString AudioManager::audioErrorName(
        QAudio::Error error)
{
    switch (error)
    {
    case QAudio::NoError:
        return QStringLiteral("NoError");

    case QAudio::OpenError:
        return QStringLiteral("OpenError");

    case QAudio::IOError:
        return QStringLiteral("IOError");

    case QAudio::UnderrunError:
        return QStringLiteral("UnderrunError");

    case QAudio::FatalError:
        return QStringLiteral("FatalError");
    }

    return QStringLiteral("UnknownError");
}

double AudioManager::beatPlaybackRateForToneLevel(int toneLevel)
{
    // هر سطح تقریباً دو نیم‌پرده با سطح کناری اختلاف دارد.
    // سطح صفر زیرترین و سطح شش بم‌ترین صدا است.
    static const double playbackRates[] =
    {
        1.414214,  // level 0: SpO2 >= 98
        1.259921,  // level 1: SpO2 95..97
        1.122462,  // level 2: SpO2 90..94
        1.000000,  // level 3: SpO2 85..89
        0.890899,  // level 4: SpO2 80..84
        0.793701,  // level 5: SpO2 75..79
        0.707107   // level 6: SpO2 < 75
    };

    const int safeLevel = qBound(0, toneLevel, 6);
    return playbackRates[safeLevel];
}
