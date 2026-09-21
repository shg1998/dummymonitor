#include "parameterlist.h"
#include "databasemanager.h"
#include "enumeration/enibp.h"
#include <QMetaEnum>

Parameterlist::Parameterlist(QObject *parent)
    : QObject{parent}
{

}

void Parameterlist::getNibpResultData(RepNibpResult value)
{
    Q_UNUSED(value);

    qDebug() << "getNibpResultData -> called";

    QTimer::singleShot(2000, this, [this]() {
        loadLast20Trend();

    });
}

void Parameterlist::getPatientSettingData(RepPatientSetting value)
{

    qDebug()<<"m_currentPatientId: "<<m_currentPatientId;

    qint64 newPatientId = value.id();

    if (m_currentPatientId != newPatientId) {
        m_currentPatientId = newPatientId;

        loadLast20Trend();
    }
}

void Parameterlist::loadLast20Trend()
{

    qDebug() << "loadLast20Trend -> patientId:"
             << m_currentPatientId;

    QSqlDatabase database =
            DatabaseManager::instance().getReadConnection();

    if (!database.isOpen()) {
        qWarning() << "Database is not open";
        return;
    }

    QSqlQuery query(database);

    query.prepare(R"(
 SELECT
        id,
        timestamp,
        hr,
        nibpDia,
        nibpMean,
        nibpSys,
        nibpTime,
        nibpMsgError,
        nibpModuleStatus,
        nibpPulseRate,
        pId,
        pr,
        prSource,
        rr,
        spo2
    FROM ttrend
    WHERE pId = :patientId
      AND nibpTime IS NOT NULL
      AND nibpTime <> 0
    ORDER BY nibpTime DESC, id DESC
    LIMIT 20
        )");

    query.bindValue(":patientId", m_currentPatientId);

    if (!query.exec()) {
        qWarning() << "Trend query failed:"
                   << query.lastError().text();
        return;
    }

    m_medicalDataPoints.clear();
    m_medicalDataPoints.reserve(20);

    while (query.next()) {

        QVariantMap data;

        data["id"]        = query.value("id");
        data["timestamp"] = query.value("timestamp");
        data["nibpTime"]  = query.value("nibpTime");

        QVariant hr  = query.value("hr");

        data["hr"] = (hr.isNull() || hr.toInt() == ECG_INVALID_NUMBER) ? QVariant("--") : hr;


        QVariant sys  = query.value("nibpSys");
        QVariant dia  = query.value("nibpDia");
        QVariant mean = query.value("nibpMean");

        // مقادیر معتبر فقط وقتی سیس/دیا/مین هر سه واقعا مثبت باشند؛
        // مقدار literal صفر (که هنگام خطای بورد ذخیره می‌شود) دیگر به شکل "0/0(0)" نمایش داده نمی‌شود
        bool nibpValid = sys.toInt() > 0 && dia.toInt() > 0 && mean.toInt() > 0;

        int msgError = query.value("nibpMsgError").isNull() ? 0 : query.value("nibpMsgError").toInt();

        // متن نهایی ستون NIBP همینجا (سرور) ساخته می‌شود تا هر مصرف‌کننده‌ای
        // (کارت زنده مانیتور، لیست تنظیمات، چاپ رکوردر) دقیقا یک متن یکسان ببیند -
        // نیازی به تکرار منطق تبدیل خطا در QML/C++ هر مصرف‌کننده نیست.
        QString nibpText;
        if (msgError != EnumNIBP::NIBP_ERROR_MESSAGE_N0_ERROR) {
            static const QMetaEnum me = QMetaEnum::fromType<EnumNIBP::NIBP_ERROR_MESSAGE>();
            QString key = QString::fromLatin1(me.valueToKey(msgError));
            nibpText = key.isEmpty() ? "ERROR" : key.replace("NIBP_ERROR_MESSAGE_", "");
        } else {
            nibpText = nibpValid
                    ? QString("%1/%2(%3)").arg(sys.toInt()).arg(dia.toInt()).arg(mean.toInt())
                    : QString("--");
        }
        data["nibp"] = nibpText;

        // مقادیر خام برای نمایش‌هایی که ستون‌های SYS/DIA/MAP جدا نیاز دارند
        data["nibpSys"]  = nibpValid ? sys  : QVariant(-1);
        data["nibpDia"]  = nibpValid ? dia  : QVariant(-1);
        data["nibpMean"] = nibpValid ? mean : QVariant(-1);

        // کد خطا/وضعیت خام هم همچنان ارسال می‌شود (برای رنگ/بولد کردن سمت UI)
        data["nibpMsgError"]     = msgError;
        data["nibpModuleStatus"] = query.value("nibpModuleStatus").isNull() ? 0 : query.value("nibpModuleStatus").toInt();

        data["pId"]       = query.value("pId");

        // اولویت با PR خود ماژول NIBP (nibpPulseRate) - قبلا این مقدار اصلا خوانده/ذخیره نمی‌شد.
        // اگر نامعتبر بود، به PR عمومی (که معمولا از SpO2 می‌آید) برمی‌گردیم.
        // یادداشت متن "Source" عمداً حذف شده (درخواست UI) - فقط عدد خالص نمایش داده می‌شود.
        QVariant nibpPr = query.value("nibpPulseRate");
        QVariant pr = query.value("pr");

        if (!nibpPr.isNull() && nibpPr.toInt() > 0) {
            data["pr"] = QString::number(nibpPr.toInt());
        } else if (!pr.isNull() && pr.toInt() > 0) {
            data["pr"] = QString::number(pr.toInt());
        } else {
            data["pr"] = "--";
        }

        QVariant rr  = query.value("rr");

        data["rr"]        = (rr.isNull() ||
                             rr.toInt() == RESP_BLANK_NUMBER ||
                             rr.toInt() == RESP_INVALID_NUMBER)
                            ? QVariant("--")
                            : rr;


        QVariant spo2  = query.value("spo2");


        data["spo2"]      =  (spo2.isNull() ||
                              spo2.toInt() == SPO2_INVALID_NUMBER)
                             ? QVariant("--")
                             : spo2;

        m_medicalDataPoints.append(data);
    }

    qDebug() << "Loaded trend records:"
             << m_medicalDataPoints.size();

    // -------------------------
    // Send to UI
    // -------------------------

    RepDBCom sendToUi;
    sendToUi.setTarget (DBCOMTARGET_PatientList_NOACTION);

    sendToUi.setModel(m_medicalDataPoints);

    emit sendOutDBComData(sendToUi);
}
