#ifndef METATYPEREGISTRAR_H
#define METATYPEREGISTRAR_H

#pragma once
#include <QMetaType>

namespace SharedLib {

inline void registerMetaTypes()
{


    qRegisterMetaTypeStreamOperators<QVector<QVector<uchar>>>("QVector<QVector<uchar>>");
    qRegisterMetaTypeStreamOperators<QVector<QVector<ushort>>>("QVector<QVector<ushort>>");
    qRegisterMetaTypeStreamOperators<QVector<QVector<int>>>("QVector<QVector<int>>");
    qRegisterMetaTypeStreamOperators<QVector<uchar>>("QVector<uchar>");
    qRegisterMetaTypeStreamOperators<QVector<ushort>>("QVector<ushort>");
    qRegisterMetaTypeStreamOperators<QList<QMap<int, QVariant>>>("QList<QMap<int, QVariant>>");
    qRegisterMetaTypeStreamOperators<QList<QMap<QString, QVariant>>>("QList<QMap<QString, QVariant>>");
    qRegisterMetaTypeStreamOperators<QMap<int, bool>>("QMap<int, bool>");
    qRegisterMetaTypeStreamOperators<QMap<int, int>>("QMap<int, int>");
    qRegisterMetaTypeStreamOperators<QList<QMap<QString, QVariantList>>>("QList<QMap<QString, QVariantList>>");
    qRegisterMetaTypeStreamOperators<QMap<int, float>>("QMap<int, float>");
    qRegisterMetaTypeStreamOperators<QMap<QString, QString>>("QMap<QString, QString>");
    qRegisterMetaTypeStreamOperators<QVector<float>>("QVector<float>");
    qRegisterMetaTypeStreamOperators<QVariantList>("QVariantList");
    qRegisterMetaTypeStreamOperators<QList<QVariantList>>("QList<QVariantList>");



}

}


#endif // METATYPEREGISTRAR_H
