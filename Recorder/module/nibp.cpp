#include "nibp.h"

Nibp::Nibp(QObject *parent)
    : QObject{parent}
{}

void Nibp::getNibpResult(RepNibpResult value)
{
    _lastNibpParamResult = value;
}

void Nibp::getNibpSetting(RepNibpSetting value)
{

}

RepNibpResult Nibp::lastNibpParamResult() const { return _lastNibpParamResult; }
