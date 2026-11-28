#include "splashpainter.h"

#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QtMath>
#include <algorithm>

namespace {

const QColor kAccent("#2DD4BF");

qreal clamp01(qreal v) { return std::max<qreal>(0.0, std::min<qreal>(1.0, v)); }

// t از 0 تا 1 در بازه‌ی [start, start+dur] نسبت به زمان s
qreal seg(qint64 s, qint64 start, qint64 dur)
{
    return clamp01(qreal(s - start) / qreal(dur));
}

qreal easeInOutQuad(qreal t)
{
    return t < 0.5 ? 2.0 * t * t : 1.0 - qPow(-2.0 * t + 2.0, 2) / 2.0;
}

QColor withAlpha(QColor c, qreal a)
{
    c.setAlphaF(clamp01(a));
    return c;
}

} // namespace

SplashPainter::SplashPainter()
{
    m_logoOk = m_logo.load(QStringLiteral(":/splash/company-logo.svg")) && m_logo.isValid();

    const int id = QFontDatabase::addApplicationFont(QStringLiteral(":/splash/Ubuntu_Condensed.ttf"));
    const QStringList families = id >= 0 ? QFontDatabase::applicationFontFamilies(id) : QStringList();
    m_fontFamily = families.isEmpty() ? QStringLiteral("sans-serif") : families.first();
}

void SplashPainter::drawLogo(QPainter &p, const QRectF &box)
{
    if (m_logoOk) {
        // حفظ نسبت ابعاد لوگو داخل box
        QSizeF sz = m_logo.defaultSize();
        if (sz.isEmpty())
            sz = QSizeF(1, 1);
        const qreal k = std::min(box.width() / sz.width(), box.height() / sz.height());
        const QSizeF fit(sz.width() * k, sz.height() * k);
        const QRectF r(box.center().x() - fit.width() / 2.0,
                       box.center().y() - fit.height() / 2.0,
                       fit.width(), fit.height());
        m_logo.render(&p, r);
        return;
    }

    // نشان پیش‌فرض: قلب + نبض (هم‌شکل company-logo.svg موقت)
    p.save();
    p.translate(box.topLeft());
    p.scale(box.width() / 512.0, box.height() / 512.0);

    QPainterPath heart;
    heart.moveTo(256, 440);
    heart.cubicTo(120, 330, 60, 262, 60, 182);
    heart.cubicTo(60, 128, 102, 90, 154, 90);
    heart.cubicTo(194, 90, 232, 112, 256, 150);
    heart.cubicTo(280, 112, 318, 90, 358, 90);
    heart.cubicTo(410, 90, 452, 128, 452, 182);
    heart.cubicTo(452, 262, 392, 330, 256, 440);
    heart.closeSubpath();

    QLinearGradient g(0, 0, 512, 512);
    g.setColorAt(0, QColor("#5EEAD4"));
    g.setColorAt(1, QColor("#0EA5E9"));

    QPen hp(QBrush(g), 26, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(hp);
    p.setBrush(Qt::NoBrush);
    p.drawPath(heart);

    QPainterPath pulse;
    pulse.moveTo(96, 258);
    pulse.lineTo(190, 258);
    pulse.lineTo(222, 190);
    pulse.lineTo(266, 344);
    pulse.lineTo(306, 226);
    pulse.lineTo(326, 258);
    pulse.lineTo(416, 258);
    p.setPen(QPen(Qt::white, 20, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawPath(pulse);

    p.restore();
}

void SplashPainter::paint(QPainter &p, const QSize &size, qint64 nowMs, qint64 sinceStartMs, bool interfaceLoading)
{
    const qreal W = size.width();
    const qreal H = size.height();
    if (W <= 0 || H <= 0)
        return;

    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // ضریب مقیاس نسبت به 1920x1080 (هم‌ارز QSplashView.qml)
    const qreal u = std::max<qreal>(0.5, std::min(W / 1920.0, H / 1080.0));

    // ─── پس‌زمینه ───────────────────────────────────────────────────────
    QLinearGradient bg(0, 0, 0, H);
    bg.setColorAt(0.0, QColor("#0C0C10"));
    bg.setColorAt(1.0, QColor("#0B1220"));
    p.fillRect(QRectF(0, 0, W, H), bg);

    const qreal stackTop = (H - 544.0 * u) / 2.0;
    const QPointF rc(W / 2.0, stackTop + 150.0 * u);

    // ─── هاله‌ی نرم (تنفس، دوره‌ی ۳۶۰۰ms) ────────────────────────────────
    const qreal haloA = 0.065 + 0.025 * qSin(2.0 * M_PI * qreal(nowMs % 3600) / 3600.0);
    p.setPen(Qt::NoPen);
    p.setBrush(withAlpha(kAccent, haloA));
    p.drawEllipse(rc, 310.0 * u, 310.0 * u);

    // ─── حلقه + لوگو ─────────────────────────────────────────────────────
    // (بدون انیمیشن ورود مرحله‌ای؛ دقیقا مثل QSplashView.qml که در هر لحظه‌ای که روی صفحه بیاید کامل است)
    p.save();
    p.translate(rc);

    {
        // حلقه با دوره‌ی چرخش ۲۶۰۰ms (ساعت‌گرد)
        const qreal angle = 360.0 * qreal(nowMs % 2600) / 2600.0;
        const qreal r = 150.0 * u - 8.0 * u;

        p.save();
        p.rotate(angle);

        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor(255, 255, 255, 18), 2.0 * u));
        p.drawEllipse(QPointF(0, 0), r, r);

        // دنباله‌ی دنباله‌دار (comet): ۷۲ قطعه با شفافیت t² و ضخامت افزایشی
        const int segs = 72;
        const qreal span = M_PI * 1.25;
        const QRectF arcRect(-r, -r, 2 * r, 2 * r);
        for (int i = 0; i < segs; ++i) {
            const qreal t = qreal(i + 1) / segs;
            const qreal a0 = -span + i * span / segs;
            const qreal a1 = -span + (i + 1) * span / segs + 0.012;
            QPen pen(withAlpha(kAccent, t * t), (1.5 + 4.5 * t) * u);
            pen.setCapStyle(Qt::RoundCap);
            p.setPen(pen);
            // زاویه‌ی QPainter خلاف ساعت‌گرد مثبت است؛ قطعه ساعت‌گرد از a0 تا a1 می‌رود
            p.drawArc(arcRect,
                      int(qRound(-qRadiansToDegrees(a0) * 16.0)),
                      int(qRound(-qRadiansToDegrees(a1 - a0) * 16.0)));
        }

        // سر دنباله
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::white);
        p.drawEllipse(QPointF(r, 0), 5.5 * u, 5.5 * u);

        p.restore();
    }

    {
        // لوگو با تنفس (دوره‌ی ۲۲۰۰ms، مقیاس ۱ تا ۱.۰۵)
        const qreal ls = 1.025 - 0.025 * qCos(2.0 * M_PI * qreal(nowMs % 2200) / 2200.0);
        p.save();
        p.scale(ls, ls);
        const qreal lb = 172.0 * u;
        drawLogo(p, QRectF(-lb / 2.0, -lb / 2.0, lb, lb));
        p.restore();
    }
    p.restore();

    // ─── شعار ────────────────────────────────────────────────────────────
    {
        p.save();

        QFont f(m_fontFamily);
        f.setPixelSize(qRound(36.0 * u));
        f.setLetterSpacing(QFont::AbsoluteSpacing, 9.0 * u);
        const QString slogan = QStringLiteral("WE MONITOR LIFE");
        const QFontMetricsF fm(f);
        const qreal textW = fm.horizontalAdvance(slogan);
        const qreal textH = fm.height();
        const qreal lineW = 96.0 * u;
        const qreal gap = 28.0 * u;
        const qreal total = lineW * 2 + gap * 2 + textW;
        const qreal x0 = (W - total) / 2.0;
        const qreal y0 = stackTop + 336.0 * u;
        const qreal lineH = std::max<qreal>(1.0, 2.0 * u);
        const qreal ly = y0 + textH / 2.0 - lineH / 2.0;

        QLinearGradient gl(x0, 0, x0 + lineW, 0);
        gl.setColorAt(0.0, QColor(45, 212, 191, 0));
        gl.setColorAt(1.0, kAccent);
        p.fillRect(QRectF(x0, ly, lineW, lineH), gl);

        QLinearGradient gr(x0 + lineW + gap * 2 + textW, 0, x0 + total, 0);
        gr.setColorAt(0.0, kAccent);
        gr.setColorAt(1.0, QColor(45, 212, 191, 0));
        p.fillRect(QRectF(x0 + lineW + gap * 2 + textW, ly, lineW, lineH), gr);

        p.setFont(f);
        p.setPen(QColor("#E8F1F8"));
        p.drawText(QRectF(x0 + lineW + gap, y0, textW + 2, textH), Qt::AlignLeft | Qt::AlignVCenter, slogan);

        p.restore();
    }

    // ─── خط ECG که «رسم می‌شود» ──────────────────────────────────────────
    {
        p.save();

        const qreal w = 440.0 * u;
        const qreal h = 76.0 * u;
        const qreal x0 = (W - w) / 2.0;
        const qreal y0 = stackTop + 420.0 * u;

        static const qreal beat[][2] = {{0, 0}, {0.18, 0}, {0.21, -0.08}, {0.23, -0.14}, {0.25, -0.14}, {0.27, -0.08}, {0.30, 0}, {0.38, 0}, {0.41, 0.12}, {0.44, -1}, {0.47, 0.25}, {0.52, 0}, {0.58, 0}, {0.61, -0.10}, {0.64, -0.20}, {0.66, -0.20}, {0.69, -0.10}, {0.72, 0}, {1, 0}};
        const qreal mid = h * 0.58;
        const qreal amp = h * 0.42;

        QPainterPath path;
        bool first = true;
        for (int b = 0; b < 2; ++b) {
            for (const auto &pt : beat) {
                const qreal x = (b + pt[0]) / 2.0 * w;
                const qreal y = mid + pt[1] * amp;
                if (first) { path.moveTo(x, y); first = false; }
                else path.lineTo(x, y);
            }
        }

        p.translate(x0, y0);

        // مسیر کم‌رنگ کامل
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(withAlpha(kAccent, 0.22), 2.5 * u, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPath(path);

        // پیشروی نور (دوره‌ی ۲۵۰۰ms: ۱۹۰۰ رسم + ۲۵۰ مکث + ۳۵۰ محو شدن)
        const qint64 ph = nowMs % 2500;
        qreal q = 1.0;
        qreal sweepOp = 1.0;
        if (ph < 1900)
            q = easeInOutQuad(qreal(ph) / 1900.0);
        else if (ph >= 2150)
            sweepOp = 1.0 - qreal(ph - 2150) / 350.0;
        const qreal clipW = q * w;

        p.save();
        p.setClipRect(QRectF(0, -h, clipW, h * 3));
        p.setOpacity(sweepOp);
        p.setPen(QPen(withAlpha(kAccent, 0.28), 9.0 * u, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPath(path);
        p.setPen(QPen(kAccent, 3.0 * u, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPath(path);
        p.restore();

        // نور لبه‌ی جلویی
        if (clipW > 2 && clipW < w - 2) {
            p.setPen(Qt::NoPen);
            const qreal gw = 10.0 * u;
            p.setBrush(withAlpha(kAccent, 0.18));
            p.drawRoundedRect(QRectF(clipW - gw / 2.0, 0, gw, h), gw / 2.0, gw / 2.0);

            const qreal bw = std::max<qreal>(2.0, 3.0 * u);
            const qreal bh = h * 0.92;
            p.setBrush(withAlpha(Qt::white, 0.9));
            p.drawRoundedRect(QRectF(clipW - bw / 2.0, (h - bh) / 2.0, bw, bh), bw / 2.0, bw / 2.0);
        }

        p.restore();
    }

    // ─── وضعیت ───────────────────────────────────────────────────────────
    {
        p.save();

        QFont f(m_fontFamily);
        f.setPixelSize(qRound(20.0 * u));
        f.setLetterSpacing(QFont::AbsoluteSpacing, 3.0 * u);
        const int dots = int((nowMs / 420) % 4);
        const QString text = QString(interfaceLoading ? "Loading interface" : "Starting up")
                + QString(dots, QLatin1Char('.'));
        const QFontMetricsF fm(f);
        const qreal tw = fm.horizontalAdvance(text);
        const qreal th = fm.height();

        p.setFont(f);
        p.setPen(QColor("#7C8A99"));
        p.drawText(QRectF((W - tw) / 2.0, stackTop + 518.0 * u, tw + 2, th), Qt::AlignLeft | Qt::AlignVCenter, text);

        p.restore();
    }

    // محو شدن کوتاه از سیاه در ۳۵۰ms اول (فقط برای نرم شدن اولین فریم‌ها)
    const qreal fadeIn = seg(sinceStartMs, 0, 350);
    if (fadeIn < 1.0)
        p.fillRect(QRectF(0, 0, W, H), QColor(0, 0, 0, int(255.0 * (1.0 - fadeIn))));
}
