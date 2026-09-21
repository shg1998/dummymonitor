#ifndef TABULARTRENDS_H
#define TABULARTRENDS_H

#include <QObject>
#include <QTimer>
#include <QDateTime>
#include <QVariantList>
#include <QVariantMap>
#include <QHash>
#include <QMutex>
#include <QSqlDatabase>

#include "rep_ipcGlobal_merged.h"
#include "enumeration/edb.h"
#include "enumeration/eibp.h"

using namespace EnumDB;
using namespace EnumIBP;
static const QStringList ibpLabelNames = {
    "IBP",  // IBP_LABEL_IBP
    "ART",  // IBP_LABEL_ART
    "PAP",  // IBP_LABEL_PAP
    "CVP",  // IBP_LABEL_CVP
    "LAP",  // IBP_LABEL_LAP
    "RAP",  // IBP_LABEL_RAP
    "LVP",  // IBP_LABEL_LVP
    "RVP",  // IBP_LABEL_RVP
    "ICP"   // IBP_LABEL_ICP
};
class TabularTrends : public QObject
{
    Q_OBJECT

public:
    explicit TabularTrends(QObject *parent = nullptr);

public slots:
    /**
     * @brief دریافت درخواست داده از UI
     * @param value شامل زمان درخواستی و interval
     */
    void getDbComData(RepDBCom value);

    /**
     * @brief دریافت تنظیمات بیمار جدید
     * @param value شامل ID بیمار
     */
    void getPatientSettingData(RepPatientSetting value);

    /**
     * @brief تنظیم interval نمونه‌برداری
     * @param seconds فاصله زمانی بین نمونه‌ها (ثانیه)
     */
    void setSamplingInterval(int seconds);

    /**
     * @brief اجبار به بارگذاری مجدد داده‌ها
     */
    void forceRefresh();

signals:
    /**
     * @brief ارسال داده‌های بارگذاری شده به UI
     * @param data داده‌های آماده نمایش
     */
    void sendOutDBComData(RepDBCom data);

    /**
     * @brief اطلاع شروع بارگذاری
     */
    void loadingStarted();

    /**
     * @brief اطلاع پایان بارگذاری
     */
    void loadingFinished();

    /**
     * @brief اطلاع وضعیت بارگذاری
     * @param loadedPoints تعداد نقاط بارگذاری شده
     * @param totalRecords مجموع رکوردهای موجود
     * @param errorCount تعداد خطاها
     */
    void dataLoaded(int loadedPoints, int totalRecords, int errorCount);

private slots:
    /**
     * @brief محاسبه بازه زمانی اولیه بیمار
     */
    void calculateInitialTimeRange();

    /**
     * @brief بارگذاری خودکار در صورت نیاز
     */
    void conditionalRefresh();

    void setAutoFollowMode(bool enabled);

    void goToLatestDataOnStartup();

    void checkUserMovedAwayFromEnd(const QDateTime &previousTime);

private:
    // === Database & Connection ===
   // QSqlDatabase m_database;

    /**
     * @brief بهینه‌سازی تنظیمات پایگاه داده برای Raspberry Pi
     */
    void optimizeDatabaseConnection();

    // === Data Loading ===
    /**
     * @brief بارگذاری داده با نمونه‌برداری در سطح پایگاه داده
     */
    void loadDataWithDatabaseSampling();

    /**
     * @brief تکمیل نقاط خالی تا رسیدن به target count
     * @param existingData داده‌های موجود
     * @return داده‌های تکمیل شده
     */
    QVariantList fillMissingDataPoints(const QVariantList &existingData);

    /**
     * @brief یافتن نزدیک‌ترین نقطه داده به زمان هدف
     * @param targetTime زمان مورد نظر
     * @param existingData داده‌های موجود
     * @return نزدیک‌ترین داده یا null
     */
    QVariantMap findClosestDataPoint(const QDateTime &targetTime, const QVariantList &existingData);

    // === Time Management ===
    /**
     * @brief محاسبه پنجره زمانی بارگذاری
     */
    void calculateTimeWindow();

    /**
     * @brief بررسی اینکه آیا در انتهای timeline بیمار هستیم
     */
    void checkIfAtEndTime();

    /**
     * @brief بروزرسانی آخرین زمان داده بیمار
     */
    void updatePatientLastDataTime();
    void updatePatientFirstDataTime();

    void updatePatientTimeBounds();

    // === Data Processing ===
    /**
     * @brief ایجاد نقطه داده خالی
     * @return نقطه داده با مقادیر null
     */
    QVariantMap createNullDataPoint();

    /**
     * @brief فرمت کردن مقادیر عددی
     * @param value مقدار خام
     * @param type نوع داده ("int" یا "float")
     * @return رشته فرمت شده
     */
    QString formatValue(const QVariant &value, const QString &type);

    QString formatIBP(const QVariant &sys, const QVariant &dia, const QVariant &mean);
    QString formatPPV( const QVariant &ppv);
    /**
     * @brief فرمت کردن مقادیر فشار خون
     * @param sys فشار سیستولیک
     * @param dia فشار دیاستولیک
     * @return رشته فرمت شده (مثل "120/80")
     */
    QString formatNIBP(const QVariant &sys, const QVariant &dia, const QVariant &mean);

    QString formatTemperature(const QVariant &T1, const QVariant &T2);
    QString formatCo2(const QVariant &Et, const QVariant &Fi);

    /**
     * @brief بررسی وجود داده معتبر در نقطه
     * @param point نقطه داده
     * @return true اگر داده معتبر داشته باشد
     */
    bool hasValidData(const QVariantMap &point);

    // === Loading Management ===
    /**
     * @brief پایان موفقیت‌آمیز بارگذاری
     */
    void finishLoading();

    /**
     * @brief پایان بارگذاری با خطا
     */
    void finishLoadingWithError();

private:
    // === Core Data ===
    QVariantList m_medicalDataPoints;     ///< داده‌های نهایی برای نمایش
    QMutex m_dataMutex;                   ///< محافظت از داده‌ها در multi-threading

    // === Patient & Time ===
    qint64 m_currentPatientId;            ///< شناسه بیمار فعلی
    QDateTime m_currentTimeRequest;       ///< زمان درخواستی از UI
    QDateTime m_patientFirstDataTime;     ///< اولین داده بیمار
    QDateTime m_patientLastDataTime;      ///< آخرین داده بیمار
    QDateTime m_startTime;                ///< شروع پنجره زمانی
    QDateTime m_endTime;                  ///< پایان پنجره زمانی

    // === Sampling Configuration ===
    int m_samplingInterval;               ///< فاصله نمونه‌برداری (ثانیه)
    int m_targetPointCount;               ///< تعداد هدف نقاط (حداکثر 60)

    // === Status Flags ===
    bool m_isLoading;                     ///< در حال بارگذاری
    bool m_isAtEndTime;                   ///< آیا در انتهای timeline هستیم
    bool m_startTimeCalculated;           ///< آیا timeline محاسبه شده

    // === Performance ===
    QTimer *m_refreshTimer;               ///< تایمر بروزرسانی خودکار
    int m_totalRecords;                   ///< مجموع رکوردهای بارگذاری شده

    bool m_isAutoFollowMode;
    int m_autoFollowThresholdSecs;
};
#endif // TABULARTRENDS_H
