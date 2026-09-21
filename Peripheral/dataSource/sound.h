#ifndef SOUND_H
#define SOUND_H

#include "audiomanager.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/ealarm.h"
#include "enumeration/eperiph.h"

#include <QObject>
#include <QTimer>

#define AUDIO_OFF 10

#define NOTIFICATION 20
#define RE_ALARM      30
#define REMINDER_OFF  40

#define PERIPHERAL_TEST 600

class Sound : public QObject
{
    Q_OBJECT

public:
    explicit Sound(QObject *parent = nullptr);

public Q_SLOTS:
    void start();

    void getVolume(RepVolume value);
    void getAlarmNotifier(RepNotifier value);
    void getEcgParamResult(RepEcgParamResult value);

    void playSound();

private:
    void handleAudioReadyChanged(bool ready);

    void startInitialSound();
    void waitForInterval(quint64 generation);

    void setMedia(int level);

    void playBeat();
    void playTouch();
    void playTimer();

    void applyAlarmCommand(
            const RepNotifier &value);

    void logDroppedTransient(
            const char *name);

    AudioManager audioManager;
    QTimer *alarmTimer = nullptr;

    int beatVolume = 0;
    int touchVolume = 0;
    int alarmVolume = 8;
    int timerVolume = 15;

    int currentSoundLevel = AUDIO_OFF;
    int interBurstInterval = 1;
    int reminderStatus = REMINDER_OFF;

    quint64 currentAlarmGeneration = 0;
    quint64 droppedTransientCount = 0;

    bool audioReady = false;

    bool initialTestAccepted = false;
    bool initialTestPending = false;
    bool initialSoundPlaying = false;

    bool hasPendingAlarmCommand = false;
    RepNotifier pendingAlarmCommand;

    bool hasDesiredAlarmCommand = false;
    RepNotifier desiredAlarmCommand;
};

#endif // SOUND_H
