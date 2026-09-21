#include "temp.h"
#include <QFile>

temp::temp(QObject *parent)
    : QObject{parent}
{
    connect(&Timer, SIGNAL(timeout()), this, SLOT(timerOneSec()));

    connect(&Timer, &QTimer::timeout, [=](){
        // do sth(rely on a public data structure)
        readTemp();
    });

}


void temp::readTemp()
{
    qint32 Temp = 0;
    QFile file("/sys/class/thermal/thermal_zone0/temp");
    QByteArray TempArry;

    if(file.open(QIODevice::ReadOnly))
    {
        //file.seek(0);
        TempArry = file.readAll();
        TempArry[TempArry.size()-1] = 0;
        Temp = TempArry.toInt()/1000;
    }
    file.close();

//    _InQmlData.CmdUiQml.IsChange = true;
//    _InQmlData.CmdUiQml.Command = COMMAND_CPU_TEMP;
//    _InQmlData.CmdUiQml.Value   = Temp;
//    _ObjDataToQml.encodeJson();
//    _InQmlData.CmdUiQml.IsChange= false;
    DEBUG_MSG("CPU Temp: %d", Temp);
}
