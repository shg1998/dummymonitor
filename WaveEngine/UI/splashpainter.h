#pragma once

#include <QSvgRenderer>
#include <QString>
#include <QSize>

class QPainter;

// صفحه‌ی راه‌اندازی (splash) که در همین پنجره‌ی WaveEngine (BedUIS) رسم می‌شود.
// چرا اینجا؟ BedUIS اولین پنجره‌ای است که بعد از بوت روی صفحه می‌آید (بدون کامپایل QML)،
// پس splash خیلی زودتر از Frontend دیده می‌شود.
//
// همه‌ی انیمیشن‌های تکراری تابعی از «ساعت دیواری» (ms since epoch) هستند، نه از زمان شروع پروسه؛
// splash داخل Frontend (QSplashView.qml) هم از همان ساعت استفاده می‌کند تا هنگام جابجایی بین دو
// پنجره، حلقه و خط ECG هم‌فاز بمانند و پرشی دیده نشود.
//
// لوگو: همان فایل Frontend/icons/iconpack/about/company-logo.svg (از طریق src.qrc) - با
// جایگزین کردن آن فایل، هر دو splash عوض می‌شوند. اگر لود نشد، نشان پیش‌فرض رسم می‌شود.
class SplashPainter
{
public:
    SplashPainter();

    // sinceStartMs: مدت از شروع splash (برای انیمیشن ورود عناصر)
    void paint(QPainter &p, const QSize &size, qint64 nowMs, qint64 sinceStartMs, bool interfaceLoading);

private:
    void drawLogo(QPainter &p, const QRectF &box);

    QSvgRenderer m_logo;
    bool m_logoOk = false;
    QString m_fontFamily;
};
