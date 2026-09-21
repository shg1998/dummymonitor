// recordcoordinator.h
#ifndef RECORDCOORDINATOR_H
#define RECORDCOORDINATOR_H

#include <QObject>
#include <QDateTime>
#include <QTimer>

class RecorderCoordinator : public QObject
{
    Q_OBJECT
public:
    static RecorderCoordinator* instance();

    void setStartTime(const QDateTime& start);
    void setEndTime(const QDateTime& end);
    void startMonitoring();  // شروع پایش زمان (با تایمر)
    void setRecordingEnabled (const bool enabled);

signals:
    void recordingStarted();   // وقتی زمان شروع رسید
    void recordingStopped();   // وقتی زمان پایان رسید

private slots:
    void checkTime();

private:
    RecorderCoordinator(QObject* parent = nullptr);
    static RecorderCoordinator* m_instance;
    QDateTime m_startTime;
    QDateTime m_endTime;
    QTimer* m_timer;
    bool m_startEmitted;
    bool m_stopEmitted;
    bool m_recordingEnabled = false;
};

#endif
