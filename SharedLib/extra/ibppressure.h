#pragma once

namespace IbpPressure {

// Matches EnumIBP::IBP_UNIT_TYPE: mmHg=0, KPa=1, cmH2O=2.
inline double fromMmHg(double pressureMmHg, int unit)
{
    switch (unit) {
    case 1:
        return pressureMmHg * 0.1333224;

    case 2:
        return pressureMmHg * (133.3224 / 98.0665);

    default:
        return pressureMmHg;
    }
}

inline int decimals(int unit)
{
    return unit == 1 ? 1 : 0;
}

}
