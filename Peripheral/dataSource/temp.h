#ifndef TEMP_H
#define TEMP_H

#include <QObject>
#include <QTimer>
#include <global.h>

class temp : public QObject
{
    Q_OBJECT
    public:
        explicit temp(QObject *parent = nullptr);

    signals:

    private slots:
        void readTemp();

    private:
        QTimer Timer;

};

#endif // TEMP_H
