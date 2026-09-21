#include "testmanager.h"
#include <QtConcurrentRun>
#include <QProcess>
#include <QDebug>

TestManager::TestManager(QObject *parent) : QObject(parent) {
    alarmPlaylist.addMedia(QUrl(SOUND_LEVEL_1));
    alarmPlaylist.setPlaybackMode(QMediaPlaylist::CurrentItemOnce);
    alarmPlayer.setPlaylist(&alarmPlaylist);
    alarmPlaylist.setCurrentIndex(0);
    alarmPlayer.setVolume(8);
}

void TestManager::executeCommand(const QString &command)
{
    QtConcurrent::run([=]() {
        QProcess process;
        process.start("/bin/bash", QStringList() << "-c" << command);
        process.waitForFinished(5000);

        QString result;
        result = "";
        emit testResultReady(result);
    });
}

void TestManager::testCyanLed()
{
    executeCommand("/bin/sh -c \"raspi-gpio set 16 op dl\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 26 op dl\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 11 op dh\"");
}

void TestManager::testYellowLed()
{
    executeCommand("/bin/sh -c \"raspi-gpio set 11 op dl\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 26 op dl\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 16 op dh\"");
}

void TestManager::testRedLed()
{
    executeCommand("/bin/sh -c \"raspi-gpio set 16 op dl\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 11 op dl\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 26 op dh\"");
}

void TestManager::testRecorder()
{
    executeCommand("/bin/sh -c \"raspi-gpio set 10 op\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 10 dl\"");
    executeCommand("/bin/sh -c \"raspi-gpio set 10 dh\"");

    executeCommand("/bin/sh -c \"stty -F /dev/ttyUSB0 115200 cs8 -cstopb -parenb crtscts\"");

    for(int i=0; i<10;i++)
        executeCommand("printf '\x1B\x40\x0A\x0A\x0A' > /dev/ttyUSB0");
}

void TestManager::testSound()
{
    alarmPlayer.stop();
    alarmPlayer.play ();
}
