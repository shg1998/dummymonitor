#ifndef DOWNSAMPLE_H
#define DOWNSAMPLE_H

#include "qvector.h"
#include <limits>

template <typename T>
std::pair<T, T> findBest(const QVector<T>& arry, int sampleNumber)
{
    static const auto defaultPair = std::make_pair(T{}, T{});
    if (arry.isEmpty()) {
        return defaultPair; // Return default values if empty
    }

    Q_ASSERT(sampleNumber <= arry.size());
    sampleNumber = std::clamp(sampleNumber, 0, arry.size());


    int numPositiveSlope  = 0;
    int numNegativeSlope  = 0;
    T min = std::numeric_limits<T>::max();
    T max = std::numeric_limits<T>::lowest();

    for (int i = 0; i < sampleNumber; i++) {
        if (max <= arry[i]) {
            max = arry[i];
            numPositiveSlope++;
        }
        if (min >= arry[i]) {
            min = arry[i];
            numNegativeSlope++;
        }
    }

    return (numPositiveSlope > numNegativeSlope)
            ? std::make_pair(min, max)
            : std::make_pair(max, min);
}
template <typename T>
QVector<QVector<T>> findBest(const QVector<QVector<T>>& arry, int SampleNumber){

    if (arry.isEmpty()) {
        return QVector<QVector<T>>{};
    }

    QVector<QVector<T>> bestPoints;
    bestPoints.resize(arry.size ());
    for (qint16 i = 0; i < arry.size (); i++) {

        auto [firstValue, secondValue] = findBest(arry[i],SampleNumber);
        bestPoints[i].append(firstValue);
        bestPoints[i].append(secondValue);
    }

    return bestPoints;
}


#endif // DOWNSAMPLE_H
