#ifndef PACE_H
#define PACE_H
#include "qset.h"
template <typename T>
void paceRemove(QVector<T>& data, const QSet<int>& removeXValues)
{
    QVector<T> filteredData;
    filteredData.reserve(data.size());  // تخصیص ظرفیت اولیه برای بهینه‌سازی


    for (int k = 0; k < data.length(); k++) {
        if (!removeXValues.contains(int(data[k].x()))) {
            filteredData.append(data[k]);
        }
    }

    // به‌روز کردن داده‌ها
    data = filteredData;
}

#endif // PACE_H
