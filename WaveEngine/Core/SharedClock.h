#pragma once
#include <QtGlobal>
#include <time.h>

// یک کلاک monotonic که بین همه‌ی process های روی یک ماشین مشترکه
// (بر خلاف QElapsedTimer که نقطه‌ی صفرش مخصوص هر instance/processه).
//
// این کلاس هیچ state ای نداره -- مستقیم از CLOCK_MONOTONIC کرنل
// می‌خونه، پس:
//   - نیازی به singleton یا هماهنگی بین process ها نداره
//   - AB و WaveEngine (که دو process/سرویس جدا هستن) با صداکردن
//     همین تابع، مقادیر کاملاً قابل‌مقایسه می‌گیرن -- چون منبع
//     هر دو یکیه (خود کرنل لینوکس)
//   - تحت‌تاثیر NTP sync یا تغییر دستی ساعت سیستم قرار نمی‌گیره
//
// نکته: این پیاده‌سازی مخصوص لینوکسه (POSIX clock_gettime).
// اگه پروژه قراره روی ویندوز/macOS هم اجرا بشه خبر بدید تا
// نسخه‌ی cross-platform (با QDeadlineTimer یا معادلش) بنویسیم.
class SharedClock
{
public:
    static qint64 nowMs()
    {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        return qint64(ts.tv_sec) * 1000 + qint64(ts.tv_nsec) / 1000000;
    }
};

inline qint64 SharedClockNowMs()
{
    return SharedClock::nowMs();
}
