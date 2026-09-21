#ifndef DOWNSAMPLE_H
#define DOWNSAMPLE_H

#include <QString>
#include <QVector>
#include <limits>
#include <utility>
#include <QVariant>
#include <QVariantList>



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
template <class T>
QString findBest(T arry,int sample,int DS)
{
    QString myData;
    for (int j = 0; j < sample ; j++) {

        int m_numPositiveSlope = 0;
        int m_numNegativeSlope = 0;
        int min = std::numeric_limits<int>::max();
        int max = std::numeric_limits<int>::lowest();

        for(int i=0;i< DS;i++){
            if(max <= arry[i]){
                max = arry[i];
                m_numPositiveSlope++;
            }
            if (min >= arry[i]) {
                min = arry[i];
                m_numNegativeSlope++;
            }
        }
        QString hexMax,hexMin;
        hexMin = QString::number( min,16);
        hexMax = QString::number( max,16);

        if(hexMin.size()<2)
            hexMin = QString(2-hexMin.size(), '0')+hexMin;

        if(hexMax.size()<2)
            hexMax = QString(2-hexMax.size(), '0')+hexMax;

        if(m_numPositiveSlope > m_numNegativeSlope)
        {
            myData.append (hexMin);
            myData.append (hexMax);
        }
        else
        {
            myData.append (hexMax);
            myData.append (hexMin);
        }

        arry.remove(0,DS);
    }

    return myData;
}



#endif // DOWNSAMPLE_H
