#ifndef TESTMANAGER_H
#define TESTMANAGER_H

#include "QtMultimedia/qmediaplayer.h"
#include "QtMultimedia/qmediaplaylist.h"
#include <QObject>
#include <QString>

#define SOUND_LEVEL_1       "qrc:/sounds/high_.wav"


class TestManager : public QObject
{
    Q_OBJECT
public:
    explicit TestManager(QObject *parent = nullptr);

public slots:
    void testCyanLed();
    void testYellowLed();
    void testRedLed();
    void testRecorder();
    void testSound();

signals:
    void testResultReady(const QString &result);

private:
    QMediaPlaylist alarmPlaylist;
    QMediaPlayer alarmPlayer;
    void executeCommand(const QString &command);
};

#endif // TESTMANAGER_H
