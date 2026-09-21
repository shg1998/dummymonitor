#ifndef DSSIGNAL_H
#define DSSIGNAL_H
#include "qdatetime.h"
#include "qthread.h"
#include <QObject>
#include <QTimer>
class DataGenerator : public QObject {
    Q_OBJECT
public:
    explicit DataGenerator(QObject *parent = nullptr) : QObject(parent) {}

signals:
    void newDataPoint(qreal timestamp, qreal value);

public slots:
    void start() {
        qsrand(static_cast<uint>(QTime::currentTime().msec()));
        while (!QThread::currentThread()->isInterruptionRequested()) {
            QThread::msleep(100);
            emit newDataPoint(QDateTime::currentDateTime().toMSecsSinceEpoch(), qrand() % 100);
        }
    }
};
#endif // DSSIGNAL_H
