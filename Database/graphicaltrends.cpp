#include "graphicaltrends.h"
#include "qdebug.h"
#include "qsqlerror.h"
#include "qsqlquery.h"
#include "qsqlrecord.h"
#include "qvariant.h"
#include "databasemanager.h"

GraphicalTrends::GraphicalTrends(QObject *parent)
    : QObject(parent),
      m_refreshTimer(new QTimer(this)),
      m_dataMutex(),
      m_currentPatientId(-1),
      m_samplingInterval(60),
      m_isLoading(false),
      m_targetPointCount(1000),
      m_currentTimeRequest(QDateTime::currentDateTime()),
      m_isAtEndTime(true),
      m_startTimeCalculated(false),
      m_isAutoFollowMode(false),  // حالت دنبال کردن خودکار
      m_autoFollowThresholdSecs(300)  // آستانه 5 دقیقه
{
    //    m_database = DatabaseManager::instance().getReadConnection();

    //    if (!m_database.isValid() || !m_database.isOpen()) {
    //        qWarning() << "Database connection not available in GraphicalTrends";
    //        return;
    //    }

    // تنظیم تایمر refresh
    m_refreshTimer->setSingleShot(false);
    m_refreshTimer->setInterval(10000);
    connect(m_refreshTimer, &QTimer::timeout, this, &GraphicalTrends::conditionalRefresh);

    // تایمر در ابتدا متوقف است
    // فقط زمانی روشن می‌شود که در انتهای داده‌ها باشیم
}

void GraphicalTrends::getDbComData(RepDBCom value)
{
    qDebug() << "=== getDbComData Called ===";
    qDebug() << "currentTime:" << value.currentTime();
    qDebug() << "interval:" << value.interval();

    if (m_currentPatientId < 0) {
        qDebug() << "No active patient";
        return;
    }

    if (m_isLoading) {
        qDebug() << "Already loading, ignoring request";
        return;
    }

    if(value.target () == DBCOMTARGET_GRAPHICALTRENDS_CLOSE){
        m_refreshTimer->stop ();
        m_isAutoFollowMode = false;
        m_startTimeCalculated = false;
        m_isAtEndTime = false;
        return;
    }
    else if(value.target () == DBCOMTARGET_GRAPHICALTRENDS_OPEN){
        //  if (!m_startTimeCalculated)
        {
            goToLatestDataOnStartup();
        }
        //  return;
    }
    else if(value.target () == DBCOMTARGET_GRAPHICALTRENDS_NOACTION){
        // اگر هنوز timeline محاسبه نشده، ابتدا آن را محاسبه کن
        if (!m_startTimeCalculated) {
            qDebug() << "First NOACTION - calculating initial timeline";
            calculateInitialTimeRange();
        }

        // بررسی معتبر بودن زمان ورودی
        QDateTime inputTime = value.currentTime();
        if (inputTime.isValid() && inputTime.date().year() >= 2000) {
            QDateTime previousTimeRequest = m_currentTimeRequest;
            m_currentTimeRequest = inputTime;
            checkUserMovedAwayFromEnd(previousTimeRequest);
        } else {
            qDebug() << "Invalid input time:" << inputTime << "- keeping current:" << m_currentTimeRequest;

            // اگر زمان فعلی هم نامعتبر است، از آخرین داده بیمار استفاده کن
            if (!m_currentTimeRequest.isValid()) {
                if (m_patientLastDataTime.isValid()) {
                    m_currentTimeRequest = m_patientLastDataTime;
                } else {
                    m_currentTimeRequest = QDateTime::currentDateTime();
                }
            }
        }

        if(value.interval() >= 5) {
            m_samplingInterval = value.interval();
        }
    }
    calculateTimeWindow();
    loadDataWithDatabaseSampling();
}

void GraphicalTrends::checkUserMovedAwayFromEnd(const QDateTime &previousTime)
{
    // اگر زمان درخواست قبلی معتبر نباشد، skip کن
    if (!previousTime.isValid()) return;

    // اگر زمان درخواست تغییر کرده (کاربر دستی جابجا شده)
    if (m_currentTimeRequest != previousTime) {
        qDebug() << "User time request changed from" << previousTime.toString("hh:mm:ss")
                 << "to" << m_currentTimeRequest.toString("hh:mm:ss");

        // بررسی آیا از انتهای داده‌ها دور شده
        bool wasAtEnd = m_isAtEndTime;
        checkIfAtEndTime();

        if (wasAtEnd && !m_isAtEndTime) {
            qDebug() << "User moved away from end - stopping auto-follow";
            m_isAutoFollowMode = false;
            m_refreshTimer->stop();
        }
        else if (!wasAtEnd && m_isAtEndTime) {
            qDebug() << "User moved to end - starting auto-follow";
            m_isAutoFollowMode = false;
            m_refreshTimer->start();
        }
    }
}

void GraphicalTrends::goToLatestDataOnStartup()
{
    qDebug() << "=== Going to Latest Data on Startup ===";

    if (!m_patientLastDataTime.isValid()) {
        updatePatientLastDataTime();
    }

    if (m_patientLastDataTime.isValid()) {
        m_currentTimeRequest = m_patientLastDataTime;
        m_isAtEndTime = true;
        m_isAutoFollowMode = false;

        qDebug() << "Set current time to latest data:" << m_currentTimeRequest.toString("hh:mm:ss");

        // بارگذاری داده‌های اولیه
        conditionalRefresh();

        // شروع تایمر برای دنبال کردن خودکار (در انتها)
        m_refreshTimer->start();
    }
}

void GraphicalTrends::calculateTimeWindow()
{
    // محاسبه window بر اساس sampling interval و target points
    int totalSecondsNeeded = (m_targetPointCount - 1) * m_samplingInterval;
    int halfPoints = m_targetPointCount / 2;
    int secondsBack = halfPoints * m_samplingInterval;
    int secondsForward = (m_targetPointCount - halfPoints - 1) * m_samplingInterval;

    qDebug() << "Window calculation:";
    qDebug() << "  Target points:" << m_targetPointCount;
    qDebug() << "  Sampling interval:" << m_samplingInterval << "seconds";
    qDebug() << "  Total seconds needed:" << totalSecondsNeeded;
    qDebug() << "  Seconds back:" << secondsBack << "forward:" << secondsForward;

    // محاسبه window اولیه
    QDateTime idealStart = m_currentTimeRequest.addSecs(-secondsBack);
    QDateTime idealEnd = m_currentTimeRequest.addSecs(secondsForward);

    // بررسی محدودیت‌های timeline بیمار
    if (m_patientFirstDataTime.isValid() && m_patientLastDataTime.isValid()) {
        // اگر window از ابتدای timeline بیمار کمتر باشد
        if (idealStart < m_patientFirstDataTime) {
            qDebug() << "Window start before patient data, adjusting forward";
            m_startTime = m_patientFirstDataTime;
            m_endTime = m_startTime.addSecs(totalSecondsNeeded);

            if (m_endTime > m_patientLastDataTime) {
                m_endTime = m_patientLastDataTime;
            }
        }
        // اگر window از انتهای timeline بیمار بیشتر باشد
        else if (idealEnd > m_patientLastDataTime) {
            qDebug() << "Window end after patient data, adjusting backward";
            m_endTime = m_patientLastDataTime;
            m_startTime = m_endTime.addSecs(-totalSecondsNeeded);

            if (m_startTime < m_patientFirstDataTime) {
                m_startTime = m_patientFirstDataTime;
            }
        }
        else {
            m_startTime = idealStart;
            m_endTime = idealEnd;
        }
    }
    else {
        m_startTime = idealStart;
        m_endTime = idealEnd;
    }

    checkIfAtEndTime();

    qDebug() << "Final window:" << m_startTime << "to" << m_endTime;
    qDebug() << "Window duration:" << m_startTime.secsTo(m_endTime) << "seconds";
}

void GraphicalTrends::loadDataWithDatabaseSampling()
{
    if (m_isLoading) return;

    qDebug() << "=== Loading Data with Database Sampling ===";

    if (m_isAutoFollowMode) {
        updatePatientTimeBounds();
    }

    qDebug() << "Sampling interval:" << m_samplingInterval << "seconds";
    qDebug() << "Target points:" << m_targetPointCount;
    qDebug() << "Auto-follow mode:" << m_isAutoFollowMode;

    m_isLoading = true;
    m_medicalDataPoints.clear();

    emit loadingStarted();
    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    QSqlQuery query(database);

    // کوئری بهینه‌شده با جدول ttrend
    QString sql = QString(R"(
        SELECT
            t.timestamp,
            t.etCo2,
            t.fiCo2,
            t.hr,
            t.ibp1Dia,
            t.ibp1Label,
            t.ibp1Mean,
            t.ibp1Ppv,
            t.ibp1Sys,
            t.nibpDia,
            t.nibpMean,
            t.nibpSys,
            t.nibpTime,
            t.pr,
            t.prSource,
            t.rr,
            t.rrSource,
            t.spo2,
            t.t1,
            t.t2
        FROM med_device.ttrend t FORCE INDEX (idx_ttrend_pid_timestamp)
        WHERE t.pId = ?
          AND t.timestamp BETWEEN ? AND ?
          AND MOD(UNIX_TIMESTAMP(t.timestamp), ?) = 0
        ORDER BY t.timestamp
        LIMIT ?
    )");

    query.prepare(sql);
    query.addBindValue(m_currentPatientId);
    query.addBindValue(m_startTime);
    query.addBindValue(m_endTime);
    query.addBindValue(m_samplingInterval);
    query.addBindValue(m_targetPointCount);

    qDebug() << "Query parameters:";
    qDebug() << "  Patient ID:" << m_currentPatientId;
    qDebug() << "  Start time:" << m_startTime.toString("yyyy-MM-dd hh:mm:ss");
    qDebug() << "  End time:" << m_endTime.toString("yyyy-MM-dd hh:mm:ss");
    qDebug() << "  Sampling interval (MOD):" << m_samplingInterval;
    qDebug() << "  Target points (LIMIT):" << m_targetPointCount;

    QElapsedTimer queryTimer;
    queryTimer.start();

    if (!query.exec()) {
        qWarning() << "Database sampling query failed:" << query.lastError().text();
        finishLoadingWithError();
        return;
    }

    // پردازش نتایج
    QVariantList result;
    int recordCount = 0;

    while (query.next() && m_isLoading) {
        recordCount++;

        QDateTime timestamp = query.value("timestamp").toDateTime();
        QVariantMap dataPoint;

        dataPoint["timestamp"] = timestamp;

        // Heart Rate
        dataPoint["hr"] = formatValue(query.value("hr"), "int");

        // NIBP
        dataPoint["nibp"] = formatNIBP(query.value("nibpSys"), query.value("nibpDia"),query.value("nibpMean"));
        dataPoint["nibpTime"] = query.value("nibpTime");

        // SPO2 and Pulse Rate
        dataPoint["spo2"] = formatValue(query.value("spo2"), "int");

        int prSourceIndex = query.value("prSource").toInt();
        QString prSource = prSourceIndex == 0 ? "Spo2":"IBP";
        dataPoint["pr"] = query.value("pr");//formatValue(query.value("pr"), "int")+"\nSource: "+prSource;


        // Respiratory Rate
        int rrSourceIndex = query.value("rrSource").toInt();
        QString rrSource = rrSourceIndex == 0 ? "ECG":"Co2";
        dataPoint["rr"] = query.value("rr");//formatValue(query.value("rr"), "int")+"\nSource: "+rrSource;


        // IBP
        dataPoint["ibp"] = formatIBP(query.value("ibp1Sys"), query.value("ibp1Dia"),query.value("ibp1Mean"));

        int ibpIndex = query.value("ibp1Label").toInt();
        //        if (ibpIndex >= 0 && ibpIndex < ibpLabelNames.size())
        //            dataPoint["ibpLabel"] = ibpLabelNames[ibpIndex];
        //        else
        dataPoint["ibpLabel"] = "IBP";

        dataPoint["ppv"] = formatPPV(query.value("ibp1Ppv"));

        // CO2 Values
        dataPoint["Co2"] = formatCo2(query.value("etCo2"), query.value("fiCo2"));

        // Temperature values
        dataPoint["Temperature"] = formatTemperature(query.value("t1"), query.value("t2"));

        result.append(dataPoint);

        //        if (recordCount <= 5) {
        //            qDebug() << "Record" << recordCount << "at" << timestamp.toString("hh:mm:ss")
        //                     << "HR:" << dataPoint["hr"].toString()
        //                     << "NIBP:" << dataPoint["nibp"].toString()
        //                     << "ibp1Ppv:" << dataPoint["ibp1Ppv"].toString()
        //                     << "SPO2:" << dataPoint["spo2"].toString();
        //        }
    }

    m_medicalDataPoints = result;
    m_totalRecords = result.size();

    //    qDebug() << "=== Database Sampling Complete ===";
    //    qDebug() << "Retrieved records:" << recordCount;
    //    qDebug() << "Final data points:" << result.size();
    //    qDebug() << "Query execution time:" << queryTimer.elapsed() << "ms";

    if (result.size() < m_targetPointCount / 2) {
        qDebug() << "Warning: Low data density, consider reducing sampling interval";
    }

    finishLoading();
}

void GraphicalTrends::checkIfAtEndTime()
{
    // به‌روزرسانی آخرین زمان داده بیمار
    updatePatientLastDataTime();

    if (!m_patientLastDataTime.isValid()) {
        m_isAtEndTime = true;
        return;
    }

    // بررسی اینکه آیا currentTime نزدیک آخرین داده بیمار است
    qint64 secondsFromEnd = m_currentTimeRequest.secsTo(m_patientLastDataTime);
    bool wasAtEnd = m_isAtEndTime;
    m_isAtEndTime = (qAbs(secondsFromEnd) <= m_autoFollowThresholdSecs); // ±5 دقیقه

    qDebug() << "End time check:";
    qDebug() << "  Current request:" << m_currentTimeRequest.toString("hh:mm:ss");
    qDebug() << "  Patient last data:" << m_patientLastDataTime.toString("hh:mm:ss");
    qDebug() << "  Seconds from end:" << secondsFromEnd;
    qDebug() << "  Was at end:" << wasAtEnd << "-> Is at end:" << m_isAtEndTime;

    // اگر وضعیت تغییر کرد، تایمر را کنترل کن
    if (wasAtEnd != m_isAtEndTime) {
        if (m_isAtEndTime) {
            qDebug() << "Now at end - starting auto-follow timer";
            m_isAutoFollowMode = false;
            m_refreshTimer->start();
        } else {
            qDebug() << "Moved away from end - stopping auto-follow timer";
            m_isAutoFollowMode = false;
            m_refreshTimer->stop();
        }
    }
}

void GraphicalTrends::updatePatientLastDataTime()
{
    if (m_currentPatientId < 0) return;
    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    QSqlQuery query(database);
    QString sql = "SELECT MAX(timestamp) FROM med_device.ttrend WHERE pId = ?";
    query.prepare(sql);
    query.addBindValue(m_currentPatientId);

    if (query.exec() && query.next()) {
        QDateTime maxTime = query.value(0).toDateTime();
        if (maxTime.isValid() && maxTime != m_patientLastDataTime) {
            QDateTime oldTime = m_patientLastDataTime;
            m_patientLastDataTime = maxTime;

            if (oldTime.isValid()) {
                qDebug() << "Patient last data time updated from"
                         << oldTime.toString("hh:mm:ss")
                         << "to" << maxTime.toString("hh:mm:ss");
            }
        }
    }
}

void GraphicalTrends::updatePatientFirstDataTime()
{
    if (m_currentPatientId < 0) return;
    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    QSqlQuery query(database);
    QString sql = "SELECT MIN(timestamp) FROM med_device.ttrend WHERE pId = ?";
    query.prepare(sql);
    query.addBindValue(m_currentPatientId);

    if (query.exec() && query.next()) {
        QDateTime minTime = query.value(0).toDateTime();
        if (minTime.isValid() && minTime != m_patientFirstDataTime) {
            QDateTime oldTime = m_patientFirstDataTime;
            m_patientFirstDataTime = minTime;

            if (oldTime.isValid()) {
                qDebug() << "Patient first data time updated from"
                         << oldTime.toString("yyyy-MM-dd hh:mm:ss")
                         << "to" << minTime.toString("yyyy-MM-dd hh:mm:ss");
            } else {
                qDebug() << "Patient first data time set to:"
                         << minTime.toString("yyyy-MM-dd hh:mm:ss");
            }
        }
    }
}

void GraphicalTrends::updatePatientTimeBounds()
{
    if (m_currentPatientId < 0) return;
    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    QSqlQuery query(database);
    QString sql = "SELECT MIN(timestamp), MAX(timestamp) FROM med_device.ttrend WHERE pId = ?";
    query.prepare(sql);
    query.addBindValue(m_currentPatientId);

    if (query.exec() && query.next()) {
        QDateTime minTime = query.value(0).toDateTime();
        QDateTime maxTime = query.value(1).toDateTime();

        bool firstChanged = false, lastChanged = false;

        if (minTime.isValid() && minTime != m_patientFirstDataTime) {
            QDateTime oldFirstTime = m_patientFirstDataTime;
            m_patientFirstDataTime = minTime;
            firstChanged = true;

            if (oldFirstTime.isValid()) {
                qDebug() << "Patient first data time updated from"
                         << oldFirstTime.toString("yyyy-MM-dd hh:mm:ss")
                         << "to" << minTime.toString("yyyy-MM-dd hh:mm:ss");
            }
        }

        if (maxTime.isValid() && maxTime != m_patientLastDataTime) {
            QDateTime oldLastTime = m_patientLastDataTime;
            m_patientLastDataTime = maxTime;
            lastChanged = true;

            if (oldLastTime.isValid()) {
                qDebug() << "Patient last data time updated from"
                         << oldLastTime.toString("yyyy-MM-dd hh:mm:ss")
                         << "to" << maxTime.toString("yyyy-MM-dd hh:mm:ss");
            }
        }

        if (firstChanged || lastChanged) {
            qDebug() << "Patient timeline bounds updated - First:"
                     << m_patientFirstDataTime.toString("yyyy-MM-dd hh:mm:ss")
                     << "Last:" << m_patientLastDataTime.toString("yyyy-MM-dd hh:mm:ss");
        }
    }
}

void GraphicalTrends::conditionalRefresh()
{
//    qDebug() << "=== Conditional Refresh Check ===";
//    qDebug() << "Is at end time:" << m_isAtEndTime;
//    qDebug() << "Is loading:" << m_isLoading;
//    qDebug() << "Auto-follow mode:" << m_isAutoFollowMode;

    // فقط در صورتی refresh کن که:
    // 1. در انتهای داده‌ها باشیم
    // 2. در حال loading نباشیم
    // 3. حالت auto-follow فعال باشد
    if (!m_isAtEndTime || m_isLoading || !m_isAutoFollowMode) {
        qDebug() << "Skipping refresh - conditions not met";
        return;
    }

    qDebug() << "Auto refresh at end time - updating to latest data";

    // به‌روزرسانی زمان به آخرین داده
    updatePatientTimeBounds();

    if (m_patientLastDataTime.isValid()) {
        m_currentTimeRequest = m_patientLastDataTime;
        qDebug() << "Updated current time to:" << m_currentTimeRequest.toString("hh:mm:ss");
    }

    calculateTimeWindow();
    loadDataWithDatabaseSampling();
}

void GraphicalTrends::getPatientSettingData(RepPatientSetting value)
{
    qint64 newPatientId = value.id();

    if (m_currentPatientId != newPatientId) {
        qDebug() << "Patient changed from" << m_currentPatientId << "to" << newPatientId;

        m_currentPatientId = newPatientId;
        m_startTimeCalculated = false;

        if (m_isLoading) {
            m_isLoading = false;
        }

        // متوقف کردن تایمر قبلی
        m_refreshTimer->stop();

        // ریست timeline
        m_patientFirstDataTime = QDateTime();
        m_patientLastDataTime = QDateTime();
        m_currentTimeRequest = QDateTime::currentDateTime();

        // تنظیمات اولیه برای حالت auto-follow
        m_isAtEndTime = true;
        m_isAutoFollowMode = false;

        calculateInitialTimeRange();
        goToLatestDataOnStartup();
    }
}

void GraphicalTrends::calculateInitialTimeRange()
{
    if (m_startTimeCalculated) {
        calculateTimeWindow();
        return;
    }
    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    QSqlQuery query(database);
    QString sql = "SELECT MIN(timestamp), MAX(timestamp) FROM med_device.ttrend WHERE pId = ?";
    query.prepare(sql);
    query.addBindValue(m_currentPatientId);

    if (query.exec() && query.next()) {
        QDateTime minTime = query.value(0).toDateTime();
        QDateTime maxTime = query.value(1).toDateTime();

        if (minTime.isValid()) {
            m_patientFirstDataTime = minTime;
            m_patientLastDataTime = maxTime.isValid() ? maxTime : QDateTime::currentDateTime();
            m_startTimeCalculated = true;

            // در ابتدا currentTime را به آخرین داده تنظیم کن
            m_currentTimeRequest = m_patientLastDataTime;
            m_isAtEndTime = true;
            m_isAutoFollowMode = false;

            qDebug() << "Patient timeline - First:" << m_patientFirstDataTime
                     << "Last:" << m_patientLastDataTime;
            qDebug() << "Set initial time to latest data:" << m_currentTimeRequest.toString("hh:mm:ss");
        } else {
            // بیمار بدون داده
            m_patientFirstDataTime = QDateTime::currentDateTime().addDays(-1);
            m_patientLastDataTime = QDateTime::currentDateTime();
            m_startTimeCalculated = true;
            m_isAtEndTime = true;
        }
    }

    calculateTimeWindow();
}

void GraphicalTrends::finishLoading()
{
    if (!m_isLoading) return;

    m_isLoading = false;

    qDebug() << "=== Load Finished ===";
    qDebug() << "Data points:" << m_medicalDataPoints.size();
    qDebug() << "Auto-follow mode:" << m_isAutoFollowMode;
    qDebug() << "Timer active:" << m_refreshTimer->isActive();

    emit dataLoaded(m_medicalDataPoints.size(), m_totalRecords, 0);

    // ارسال داده به UI با اطلاع‌رسانی وضعیت auto-follow
    RepDBCom sendToUi;
    sendToUi.setTarget (DBCOMTARGET_GRAPHICALTRENDS_NOACTION);
    sendToUi.setModel(m_medicalDataPoints);
    sendToUi.setCurrentTime(m_currentTimeRequest);
    sendToUi.setTimestamp(QDateTime::currentMSecsSinceEpoch());
    sendToUi.setStartPacket(m_startTime);
    sendToUi.setEndPacket(m_endTime);
    sendToUi.setStartTimeLine(m_patientFirstDataTime);
    sendToUi.setEndTimeLine(m_patientLastDataTime);

    qDebug() << "Sending to UI - Packet:" << m_startTime << "to" << m_endTime;
    qDebug() << "Timeline:" << m_patientFirstDataTime << "to" << m_patientLastDataTime;
    qDebug() << "Model size:" << m_medicalDataPoints.size();

    emit sendOutDBComData(sendToUi);
    emit loadingFinished();
}

void GraphicalTrends::finishLoadingWithError()
{
    if (!m_isLoading) return;

    m_isLoading = false;
    m_medicalDataPoints.clear();
    m_totalRecords = 0;

    qWarning() << "Loading finished with error";

    emit dataLoaded(0, 0, 0);
    emit loadingFinished();
}

void GraphicalTrends::setSamplingInterval(int seconds)
{
    m_samplingInterval = qMax(1, seconds);
    qDebug() << "Sampling interval set to:" << m_samplingInterval;

    if (!m_isLoading) {
        QTimer::singleShot(100, this, &GraphicalTrends::loadDataWithDatabaseSampling);
    }
}

void GraphicalTrends::forceRefresh()
{
    if (m_isLoading) {
        m_isLoading = false;
    }

    calculateTimeWindow();
    loadDataWithDatabaseSampling();
}

// تابع جدید برای فعال/غیرفعال کردن دستی auto-follow
void GraphicalTrends::setAutoFollowMode(bool enabled)
{
    if (m_isAutoFollowMode != enabled) {
        m_isAutoFollowMode = enabled;
        qDebug() << "Auto-follow mode manually set to:" << enabled;

        if (enabled && m_isAtEndTime) {
            m_refreshTimer->start();
        } else {
            m_refreshTimer->stop();
        }
    }
}

QString GraphicalTrends::formatValue(const QVariant &value, const QString &type)
{
    if (value.isNull()) return "--";

    if (type == "int") {
        int intVal = value.toInt();
        return (intVal > 0) ? QString::number(intVal) : "--";
    }
    else if (type == "float") {
        float floatVal = value.toFloat();
        return (floatVal > 0) ? QString::number(floatVal, 'f', 1) : "--";
    }

    return value.toString();
}

QString GraphicalTrends::formatNIBP(const QVariant &sys, const QVariant &dia, const QVariant &mean)
{
    if (sys.isNull() || dia.isNull() || mean.isNull ()) return "--";

    int sysVal = sys.toInt();
    int diaVal = dia.toInt();
    int meanVal = mean.toInt();

    return (sysVal > 0 && diaVal > 0 && meanVal > 0) ?
                QString("%1/%2 \n %3").arg(sysVal).arg(diaVal).arg(meanVal) : "--";
}

QString GraphicalTrends::formatTemperature(const QVariant &T1, const QVariant &T2)
{
    if (T1.isNull() || T2.isNull()) return "--";

    float T1Val = T1.toFloat ();
    float T2Val = T2.toFloat();

    return (T1Val != 255 && T2Val !=  255) ?
                QString("%1/%2").arg(T1Val).arg(T2Val) : "--";
}

QString GraphicalTrends::formatCo2(const QVariant &Et, const QVariant &Fi)
{
    if (Et.isNull() || Fi.isNull()) return "--";

    int EtVal = Et.toInt();
    int FiVal = Fi.toInt();

    return (EtVal != 255 && FiVal !=  255) ?
                QString("%1/%2").arg(EtVal).arg(FiVal) : "--";
}

QString GraphicalTrends::formatIBP(const QVariant &sys, const QVariant &dia, const QVariant &mean)
{
    QVariant sysVal = sys.toInt();
    QVariant diaVal = dia.toInt();
    QVariant meanVal = mean.toInt();

    if (sys.toInt() == IBP_BLANK_NUMBER || sys.toInt() == IBP_INVALID_NUMBER) {
        sysVal = "--";
    }
    if (dia.toInt() == IBP_BLANK_NUMBER || dia.toInt() == IBP_INVALID_NUMBER) {
        diaVal = "--";
    }
    if (mean.toInt() == IBP_BLANK_NUMBER || mean.toInt() == IBP_INVALID_NUMBER) {
        meanVal = "--";
    }

    QString result = QString("%1/%2 \n (%3)")
            .arg(sysVal.toString())
            .arg(diaVal.toString())
            .arg(meanVal.toString());

    return result;
}
QString GraphicalTrends::formatPPV( const QVariant &ppv)
{
    QVariant ppvVal = ppv.toInt();

    if (ppv.toInt() == IBP_BLANK_NUMBER || ppv.toInt() == IBP_INVALID_NUMBER) {
        ppvVal = "--";
    }

    QString result = QString("%1")
            .arg(ppvVal.toString());

    return result;
}

