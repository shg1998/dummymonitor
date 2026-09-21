// DisplayCalibration.h
#pragma once

#include <QGuiApplication>
#include <QScreen>
#include <QSettings>
#include <QDebug>

struct DisplayCalibration
{
    static float pixelPerMM()
    {
        // اول: اگه یه مقدار دستی کالیبره‌شده ذخیره شده، همونو استفاده کن
        // (برای سخت‌افزارهایی که EDID درست کار نمی‌کنه، یا برای
        // دقت نهاییِ کالیبراسیون با کولیس)
        QSettings settings(
                    "/home/Manitor/display.conf",
                    QSettings::IniFormat);

        if(settings.contains("Display/PixelPerMM"))
        {
            float manual =
                    settings.value("Display/PixelPerMM").toFloat();

            qDebug() << "[Calibration] Using manual override:"
                      << manual << "px/mm";

            return manual;
        }

        // دوم: اگه دستی ست نشده، از EDID (QScreen) تلاش کن
        QScreen *screen = QGuiApplication::primaryScreen();

        if(screen)
        {
            QSizeF physicalMM = screen->physicalSize();
            QRect  geometryPx = screen->geometry();

            if(physicalMM.width() > 10.0)   // یه چک عقلانی حداقلی
            {
                float autoDetected =
                        geometryPx.width() / physicalMM.width();

                qDebug() << "[Calibration] Auto-detected via EDID:"
                          << autoDetected << "px/mm"
                          << "(physical size:" << physicalMM << ")";

                return autoDetected;
            }
        }

        // سوم: fallback امن (باید در تولید هرگز به این‌جا نرسه)
        qWarning() << "[Calibration] No EDID and no manual override! "
                      "Falling back to default 8.0 px/mm — "
                      "SWEEP SPEED WILL BE WRONG.";

        return 8.0f;
    }

    static void saveManualOverride(float pixelPerMM)
    {
        QSettings settings(
                    "/home/Manitor/display.conf",
                    QSettings::IniFormat);

        settings.setValue("Display/PixelPerMM", pixelPerMM);
        settings.sync();
    }
};
