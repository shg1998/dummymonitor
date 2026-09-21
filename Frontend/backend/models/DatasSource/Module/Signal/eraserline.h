#ifndef ERASERLINE_H
#define ERASERLINE_H

#include "qvector.h"
template <typename T>
std::pair<QVector<T>, QVector<T>> processEraserLine(const QVector<T>& inputData, int splitIndex, int eraserLine=8) {
    QVector<T> outputData1, outputData2;

    // تقسیم داده‌ها
    for (int i = 0; i < inputData.count(); ++i) {
        if (i <= splitIndex) {
            outputData1.append(inputData[i]);
        } else {
            outputData2.append(inputData[i]);
        }
    }

    // حذف داده‌ها از ابتدا و انتها
    if (outputData1.size() > 1) {
        outputData1.removeLast();
    }
    for (int i = 0; i < eraserLine; ++i) {
        if (outputData2.size() > 1) {
            outputData2.removeFirst();
        }
    }

    return {outputData1, outputData2};
}

#endif // ERASERLINE_H
