#pragma once
#include "qglobal.h"

struct TimedSample
{
    quint8 value = 128;
    bool   isPace = false;
    qint64 timestampMs = 0;
};
