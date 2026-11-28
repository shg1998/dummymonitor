#ifndef ALVAND_HEARTRATESELECTOR_H
#define ALVAND_HEARTRATESELECTOR_H

namespace HeartRateSelection {

enum Source {
    None = -1,
    Auto = 0,
    Ecg = 1,
    Spo2 = 2,
    Ibp1 = 3,
    Ibp2 = 4
};

struct Result {
    int source = None;
    int value = -1;
    bool valid = false;
};

inline bool validIbp(int value)
{
    return value != 9998 && value != 9999;
}

inline Result select(
    int requested,
    int ecg,
    int spo2,
    int ibp1,
    int ibp2)
{
    // Preserve the current QEcgItem validity rules.
    const Result samples[] = {
        {Ecg,  ecg,  ecg != -1},
        {Spo2, spo2, spo2 != 0},
        {Ibp1, ibp1, validIbp(ibp1)},
        {Ibp2, ibp2, validIbp(ibp2)}
    };

    // Auto: first valid source in priority order.
    // Manual: only the explicitly selected source.
    for (const auto &sample : samples) {
        if ((requested == Auto || requested == sample.source)
                && sample.valid) {
            return sample;
        }
    }

    return {};
}

inline int displaySource(
    int requested,
    const Result &selected)
{
    if (selected.valid) {
        return selected.source;
    }

    // Auto without valid data: ECG color (green).
    // Manual without valid data: selected source color.
    return requested == Auto ? Ecg : requested;
}

} // namespace HeartRateSelection

#endif // ALVAND_HEARTRATESELECTOR_H
