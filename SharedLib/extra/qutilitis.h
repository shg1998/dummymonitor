#ifndef QUTILITIS_H
#define QUTILITIS_H

#include <QDebug>
#include <QObject>
#include "qenumeration.h"



class Utilits {
    public:
        static QVariantList  listGenerator(int min , int max , int step);
        static QVariantList  listFGenerator(float min, float max, float step);
        static QVariantList  multiRangeListGenerator(const QList<QPair<int, int>>& ranges, const QList<int>& steps);
        template <typename funcType , class ClassName>
        static QVariantList  listConverter(const QVariantList listData, int baseUnit, int unit, funcType (ClassName::*converter)(int, int, QVariant) , ClassName& obj);

        template <typename funcType >
        static QVariantList  listConverter(const QVariantList listData, int baseUnit, int unit, funcType (*converter)(int, int, QVariant));

        static double qFRound(double value,int decimal=1);
        static QVariant intToZeroFloat(QVariant value);

        template <typename Replica >
        static QVariantMap ReplicaToPropertyMap(Replica replica);

};


template<typename Replica>
inline  QVariantMap Utilits::ReplicaToPropertyMap(Replica replica)
{

}


inline QVariantList  Utilits::listGenerator(int min, int max, int step)
{
    QVariantList  newList;
    newList.append (min);
    for(int newValue=min+step;newList.constLast ().toInt ()+step<max;newValue=newValue+step){
        newList.append(newValue);
    }
    newList.append (max);
    return newList;
}
inline QVariantList Utilits::multiRangeListGenerator(const QList<QPair<int, int>>& ranges, const QList<int>& steps) {
    QVariantList newList;

    if (ranges.size() != steps.size()) {
        qWarning() << "Ranges and steps lists must have the same size.";
        return newList;
    }

    for (int i = 0; i < ranges.size(); ++i) {
        int min = ranges[i].first;
        int max = ranges[i].second;
        int step = steps[i];

        if (newList.isEmpty() || newList.constLast().toInt() != min) {
            newList.append(min);
        }

        for (int newValue = min + step; newValue < max; newValue += step) {
            newList.append(newValue);
        }
    }

    newList.append(ranges.last().second);
    return newList;
}


inline QVariantList  Utilits::listFGenerator(float min, float max, float step)
{
    QVariantList  newList;
    newList.append (qFRound(min,1));
    for(float newValue=min+step;newList.constLast ().toFloat ()+step<max;newValue=newValue+step){
        newList.append(qFRound(newValue,1));
    }
    newList.append (qFRound(max,1));
    return newList;
}


inline double Utilits::qFRound(double value, int decimal)
{
    return QString::number(value, 'f', decimal).toDouble ();
}

inline QVariant Utilits::intToZeroFloat(QVariant value)
{
    if (value.toString ().split (".").length ()<0){

        //qDebug()<<value.toString ().split (".")[1].length ();
    }
    else{ return   QString("%1.%").arg(value.toInt (),0);}

    return value;
}

template <typename funcType , class ClassName>
inline QVariantList Utilits::listConverter(const QVariantList listData, int baseUnit, int unit, funcType (ClassName::*function)(int, int, QVariant), ClassName& obj)
{
    QVariantList newListData;
    foreach (QVariant var  , listData) {
        newListData.append ((obj.*function)(baseUnit, unit,var));
    }
    return  newListData;
}


template <typename funcType >
inline QVariantList Utilits::listConverter(const QVariantList listData, int baseUnit, int unit, funcType (*function)(int, int, QVariant))
{
    QVariantList newListData;
    foreach (QVariant var  , listData) {
        newListData.append (function(baseUnit,unit,var));
    }
    return  newListData;
}

#endif // QUTILITIS_H
