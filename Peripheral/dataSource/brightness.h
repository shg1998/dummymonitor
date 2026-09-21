#ifndef BRIGHTNESS_H
#define BRIGHTNESS_H

#include <QObject>
#include "rep_ipcGlobal_merged.h"

#define GPIO_BRIGHTNESS      19

class Brightness: public QObject
{
    Q_OBJECT
    public:
        explicit Brightness(QObject *parent = nullptr);

    public Q_SLOTS:
        // Receive from Server to  //ui

    Q_SIGNALS:
        // Send to Server
        void sendOutBrightnessData(RepPrph value);
};

#endif // BRIGHTNESS_H
