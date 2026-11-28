#pragma once
#include "qglobal.h"

struct TimedSample
{
    float  value = 128.0f;
    bool   isPace = false;
    qint64 timestampMs = 0;
};
