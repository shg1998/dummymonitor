#include "sound.h"

#include <QDebug>

Sound::Sound(QObject *parent)
    : QObject(parent)
{
    alarmTimer = new QTimer(this);
    alarmTimer->setSingleShot(true);

    connect(
        alarmTimer,
        &QTimer::timeout,
        this,
        &Sound::playSound
    );

    connect(
        &audioManager,
        &AudioManager::alarmFinished,
        this,
        &Sound::waitForInterval
    );

    connect(
        &audioManager,
        &AudioManager::readyChanged,
        this,
        &Sound::handleAudioReadyChanged
    );

//    connect(
//        &audioManager,
//        &AudioManager::healthChanged,
//        this,
//        [](AudioManager::Health health)
//        {
//            qInfo()
//                    << "Audio health changed:"
//                    << static_cast<int>(health);
//        }
//    );

    connect(
        &audioManager,
        &AudioManager::outputError,
        this,
        [](const QString &message)
        {
            qWarning()
                    << "Audio output error:"
                    << message;
        }
    );
}

void Sound::start()
{
    audioManager.start();
}

void Sound::handleAudioReadyChanged(bool ready)
{
    audioReady = ready;

//    qInfo() << "Sound audio ready changed:"
//            << ready;

    if (!ready)
    {
        alarmTimer->stop();
        currentAlarmGeneration = 0;

        if (initialSoundPlaying)
        {
            initialSoundPlaying = false;
            initialTestPending = true;
        }

        return;
    }

    if (initialTestPending)
    {
        startInitialSound();
        return;
    }

    if (initialSoundPlaying)
    {
        return;
    }

    if (hasPendingAlarmCommand)
    {
        const RepNotifier command =
                pendingAlarmCommand;

        hasPendingAlarmCommand = false;

        applyAlarmCommand(command);
        return;
    }

    if (hasDesiredAlarmCommand)
    {
        applyAlarmCommand(
            desiredAlarmCommand
        );
    }
}

void Sound::getVolume(RepVolume value)
{
    touchVolume =
            value.keyVolume() * 6;

    beatVolume =
            value.beatVolume() * 6;

    alarmVolume =
            value.alarmVolume() * 6;

    if (!initialSoundPlaying)
    {
        audioManager.setAlarmVolume(
            alarmVolume
        );
    }
}

void Sound::getAlarmNotifier(
        RepNotifier value)
{
    switch (value.target())
    {
    case EnumPERIPH::SOUND_TARGET_ALARM:
    {
        if (value.alarmSound() ==
                PERIPHERAL_TEST)
        {
            if (initialTestAccepted)
            {
                qWarning()
                        << "Duplicate audio self-test command ignored";
                return;
            }

            initialTestAccepted = true;
            initialTestPending = true;

            hasPendingAlarmCommand = false;

            alarmTimer->stop();
            audioManager.stopAlarm();

            if (audioReady)
            {
                startInitialSound();
            }
            else
            {
                qWarning()
                        << "Audio self-test pending;"
                        << "audio output is not ready";
            }

            return;
        }

        desiredAlarmCommand = value;
        hasDesiredAlarmCommand = true;

        if (initialTestPending ||
            initialSoundPlaying)
        {
            pendingAlarmCommand = value;
            hasPendingAlarmCommand = true;
            return;
        }

        if (!audioReady)
        {
            qWarning()
                    << "Alarm command pending;"
                    << "audio output is not ready";
            return;
        }

        applyAlarmCommand(value);
        return;
    }

    case EnumPERIPH::SOUND_TARGET_BEAT:
        if (audioReady)
        {
            playBeat();
        }
        else
        {
            logDroppedTransient("beat");
        }
        return;

    case EnumPERIPH::SOUND_TARGET_TOUCH:
        if (audioReady)
        {
            playTouch();
        }
        else
        {
            logDroppedTransient("touch");
        }
        return;

    case EnumPERIPH::SOUND_TARGET_TIMER:
        if (audioReady)
        {
            //playTimer();
        }
        else
        {
            logDroppedTransient("timer");
        }
        return;

    default:
        return;
    }
}



void Sound::startInitialSound()
{
    if (!initialTestAccepted ||
        !initialTestPending ||
        initialSoundPlaying ||
        !audioReady)
    {
        return;
    }

    alarmTimer->stop();
    audioManager.stopAlarm();

    currentSoundLevel =
            PERIPHERAL_TEST;

    currentAlarmGeneration = 0;

    initialTestPending = false;
    initialSoundPlaying = true;

    currentAlarmGeneration =
            audioManager.playAlarm(
                AudioManager::Initial,
                60
            );

    if (currentAlarmGeneration == 0)
    {
        initialSoundPlaying = false;
        initialTestPending = true;

        qWarning()
                << "Audio self-test could not start;"
                << "waiting for recovery";
    }
}

void Sound::playSound()
{
    if (!audioReady)
    {
        qWarning()
                << "Alarm burst pending;"
                << "audio output is not ready";
        return;
    }

    AudioManager::Clip clip;

    switch (currentSoundLevel)
    {
    case EnumALARM::ALARM_LEVEL_1:
        clip = AudioManager::AlarmHigh;
        break;

    case EnumALARM::ALARM_LEVEL_2:
        clip = AudioManager::AlarmMedium;
        break;

    case EnumALARM::ALARM_LEVEL_3:
        clip = AudioManager::AlarmLow;
        break;

    default:
        return;
    }

    currentAlarmGeneration =
            audioManager.playAlarm(
                clip,
                alarmVolume
            );

    if (currentAlarmGeneration == 0)
    {
        qWarning()
                << "Alarm burst could not start";
    }
}

void Sound::waitForInterval(
        quint64 generation)
{
    if (generation == 0 ||
        generation != currentAlarmGeneration)
    {
        return;
    }

    currentAlarmGeneration = 0;

    if (initialSoundPlaying)
    {
        initialSoundPlaying = false;

        audioManager.setAlarmVolume(
            alarmVolume
        );

        if (hasPendingAlarmCommand)
        {
            const RepNotifier command =
                    pendingAlarmCommand;

            hasPendingAlarmCommand = false;

            applyAlarmCommand(command);
        }
        else if (hasDesiredAlarmCommand)
        {
            applyAlarmCommand(
                desiredAlarmCommand
            );
        }

        return;
    }

    switch (currentSoundLevel)
    {
    case EnumALARM::ALARM_LEVEL_1:
    case EnumALARM::ALARM_LEVEL_2:
    case EnumALARM::ALARM_LEVEL_3:
        alarmTimer->start(
            interBurstInterval * 1000
        );
        break;

    default:
        break;
    }
}

void Sound::setMedia(int level)
{
    currentSoundLevel = level;
}

void Sound::playBeat()
{
    if (beatVolume <= 0)
    {
        return;
    }

    const int toneLevel = currentBeatToneLevel();

//    qInfo().noquote()
//            << "[SOUND][BEAT_TONE]"
//            << "spo2=" << m_currentSpO2
//            << "valid=" << m_spo2Valid
//            << "toneLevel=" << toneLevel;

    audioManager.playBeat(
                beatVolume,
                toneLevel
                );
}

void Sound::playTouch()
{
    if (touchVolume <= 0 ||
        !audioReady)
    {
        return;
    }

    audioManager.playTouch(
        touchVolume
    );
}

void Sound::playTimer()
{
    if (!audioReady)
    {
        return;
    }

    audioManager.playTimer(
        timerVolume
    );
}

void Sound::applyAlarmCommand(
        const RepNotifier &value)
{
    desiredAlarmCommand = value;
    hasDesiredAlarmCommand = true;

    if (!audioReady)
    {
        return;
    }

    const int soundLevel =
            value.alarmSound();

    reminderStatus =
            value.alarmRemnderStatus();

    interBurstInterval =
            qMax(
                1,
                value.alarmInterval()
            );

    currentAlarmGeneration = 0;

    alarmTimer->stop();
    audioManager.stopAlarm();

    audioManager.setAlarmVolume(
        alarmVolume
    );

    if (reminderStatus == REMINDER_OFF)
    {
        switch (soundLevel)
        {
        case EnumALARM::ALARM_LEVEL_1:
        case EnumALARM::ALARM_LEVEL_2:
        case EnumALARM::ALARM_LEVEL_3:
            setMedia(soundLevel);
            playSound();
            break;

        case EnumALARM::ALARM_LEVEL_4:
        case AUDIO_OFF:
        default:
            setMedia(AUDIO_OFF);
            break;
        }

        return;
    }

    if (reminderStatus == NOTIFICATION)
    {
        switch (soundLevel)
        {
        case EnumALARM::ALARM_LEVEL_1:
        case EnumALARM::ALARM_LEVEL_2:
        case EnumALARM::ALARM_LEVEL_3:
            setMedia(soundLevel);

            alarmTimer->start(
                interBurstInterval * 1000
            );
            break;

        default:
            setMedia(AUDIO_OFF);
            break;
        }

        return;
    }

    setMedia(AUDIO_OFF);
}

void Sound::logDroppedTransient(
        const char *name)
{
    ++droppedTransientCount;

    if (droppedTransientCount == 1 ||
        droppedTransientCount % 200 == 0)
    {
        qWarning()
                << "Dropped transient sound:"
                << name
                << "count"
                << droppedTransientCount
                << "because audio is not ready";
    }
}

void Sound::getHeartBeat(RepHeartBeat value)
{
//    const int toneLevel = currentBeatToneLevel();
//    qInfo() << "[SOUND][HEART_BEAT]"
//            << "spo2=" << m_currentSpO2
//            << "valid=" << m_spo2Valid
//            << "level=" << toneLevel
            /*<< "source=" << value.source()
            << "timestamp=" << value.timestamp()
            << "counter=" << value.counter()*/;


    playBeat ();
}

void Sound::getSpO2ParamResult(RepSpO2ParamResult value)
{
    const float spo2 = value.spo2();

    const bool valid =
        qIsFinite(spo2) &&
        spo2 > 0.0f &&
        spo2 <= 100.0f &&
        value.sensorFailure() == 0;

    const bool oldValid = m_spo2Valid;
    const int oldLevel = currentBeatToneLevel();

    m_currentSpO2 = valid ? spo2 : 0.0f;
    m_spo2Valid = valid;

//    const int newLevel = currentBeatToneLevel();

//    if (oldValid != m_spo2Valid || oldLevel != newLevel) {
//        qInfo().noquote()
//            << "[SOUND][SPO2_TONE_STATE]"
//            << "spo2=" << m_currentSpO2
//            << "valid=" << m_spo2Valid
//            << "level=" << newLevel
//            << "sensorFailure=" << value.sensorFailure();
//    }
}


int Sound::toneLevelForSpO2(float spo2)
{
    if (spo2 >= 98.0f) {
        return 0;
    }

    if (spo2 >= 95.0f) {
        return 1;
    }

    if (spo2 >= 90.0f) {
        return 2;
    }

    if (spo2 >= 85.0f) {
        return 3;
    }

    if (spo2 >= 80.0f) {
        return 4;
    }

    if (spo2 >= 75.0f) {
        return 5;
    }

    return 6;
}


int Sound::currentBeatToneLevel() const
{
    if (!m_spo2Valid) {
        // No valid spo2 -> the tone level of 0 will be set for ECG & IBP
        return 0;
    }

    return toneLevelForSpO2(m_currentSpO2);
}
