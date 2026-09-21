#ifndef RECPRINT_H
#define RECPRINT_H

#include <QObject>
#include "recorder.h"
#include "printer.h"

class RecPrint : public QObject
{
    Q_OBJECT
    public:
        explicit RecPrint(QObject *parent = nullptr);
    signals:
        void sendData(RecOutData);

    public slots:
        void getData(RecInData In);

    private:
        Recorder Record;
        Printer Print;
        RecInData Data;

};

#endif // RECPRINT_H
