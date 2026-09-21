#include "temp.h"

Temp::Temp(QObject *parent)
    : QObject{parent}
{}

void Temp::getTempResultParam(RepTempResult value)
{
    _lastTempParamResult = value;
}

void Temp::getTempSettingData(RepTempSetting value)
{

}

RepTempResult Temp::lastTempParamResult() const { return _lastTempParamResult; }

