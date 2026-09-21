#include "recprint.h"

RecPrint::RecPrint(QObject *parent)
    : QObject{parent}
{

    connect(&Record, SIGNAL(sendData(RecOutData)), this, SIGNAL(sendData(RecOutData)));
    connect(&Print,  SIGNAL(sendData(RecOutData)), this, SIGNAL(sendData(RecOutData)));
}

void RecPrint::getData(RecInData In)
{
    if(In.RecSetting.PrintModinfo.TargetDrive==OUTPUT_RECORDER)
    Record.getData (In);
    else if(In.RecSetting.PrintModinfo.TargetDrive==OUTPUT_LASER_PRINTER)
    Print.getData (In);


}
