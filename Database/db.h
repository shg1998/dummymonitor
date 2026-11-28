#ifndef DB_H
#define DB_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include <QSqlDatabase>
#include <QTimer>
#include <QMutex>
#include <atomic>
#include <QHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDataStream>

#include <enumeration/epatient.h>
#include "TimeBuffer.h"
#include "enumeration/ealarm.h"
#include "enumeration/edb.h"
#include <QElapsedTimer>


using namespace EnumPATIENT;

extern QElapsedTimer gMonotonicTimer;


class DB : public QObject
{
    Q_OBJECT
public:
    explicit DB(QObject *parent = nullptr);
    ~DB();

    // Get current patient ID
    qint64 getCurrentPatientId() const { return m_currentPatientId; }

public Q_SLOTS:
    // Receive data from server
    void getNibpResultData(RepNibpResult value);
    void getRespResultData(RepRespResult value);
    void getRespParamResultData(RepRespParamResult value);
    void getTempResultData(RepTempResult value);
    void getEcgResultData(RepEcgResult value);
    void getEcgParamResultData(RepEcgParamResult value);
    void getEcgRawChosenData(RepEcgRawChosen value);
    void getSpO2ResultData(RepSpO2Result value);
    void getSpO2ParamResultData(RepSpO2ParamResult value);
    void getIbp1ResultData(RepIbpSignalResult value);
    void getIbp1ParamResultData(RepIbpParamResult value);
    void getAlarmResultData(RepAlarmResult value);
    void getDeviceSettingData(RepDeviceSetting value);
    void getPatientSettingData(RepPatientSetting value);
    void getGasResultData(RepGasResult value);
    void getGasParamResultData(RepGasParamResult value);

Q_SIGNALS:
    // Send to server
    void sendOutDeviceData(RepDeviceSetting value);
    void sendOutPatientSetting(RepPatientSetting value);

private slots:
    QString getPreciseTimestamp();
    void saveAllDataToDatabase();
    void startAutoSave();
    void stopAutoSave();
    void setAutoSaveInterval(int milliseconds);

    // Core database methods
    void initializeFromRep();
    void createDatabase(const QString &host, const QString &user, const QString &pass, const QString &dbName);
    void optimizeDatabaseSettings();
    void prepareBatchStatements();
    void flushPendingBatches();
    bool deploySqlFile();

    // Table creation and update methods
    void createTableWithoutFK(const QString &tableName, const QMap<QString, QString> &fields);
    void addForeignKeys(const QString &tableName, const QMap<QString, QString> &fkMap);
    void updateExistingTableWithoutFK(const QString &tableName, const QMap<QString, QString> &fields);
    bool createCleanupEvent();

    // Specialized insert methods
    bool insertPatientSettingData(const RepPatientSetting &data, const QString &timestamp);
    bool insertTTrendData(const RepTTrend &data, const QString &timestamp);
    bool insertTrendEventSignalData(const RepTrendEventSignal &data, const QString &timestamp);
    bool insertDisclosureData(const RepDisclosure &data, const QString &timestamp);

    // Data serialization methods
    QByteArray serializeRespData(const QVector<RESP_DATA_TYPE> &data);
    QByteArray serializeEcgData(const QVector<QVector<ECG_DATA_TYPE>> &data);
    QByteArray serializeUint8Vector(const QVector<quint8> &data);
    QByteArray serializeGasData(const QVector<Gas_DATA_TYPE> &data);
    QByteArray serializeIbpData(const QVector<quint8> &data);

    // Map serialization methods
    QString serializeIntBoolMap(const QMap<int, bool> &data);
    QString serializeIntIntMap(const QMap<int, int> &data);
    QString serializeIntFloatMap(const QMap<int, float> &data);
    QString serializeIntVectorData(const QVector<QVector<int>> &data);
    QString serializeStringStringMap(const QMap<QString, QString> &data);
    QString serializeAlarmBoxItems(const QList<QMap<int, QVariant>> &data);

    // Patient management
    void updateCurrentPatientId();
    void updateExistingPatientData(const RepPatientSetting &value);
    void dischargePatient(const RepPatientSetting &value);
    void updatePatientDischargeStatus(const RepPatientSetting &value, int dischargeStatus, qint64 patientIdToUse, const QDateTime &dischargeTime);
    void clearTemporaryData();
    qint64 getPatientIdFromValue(const RepPatientSetting &value);

    // TTrend management
    void clearTTrendData();
    void updateTTrendFromData();

    // Disclosure management
    void clearDisclosureData();
    void checkAndSaveDisclosure();  // NEW: بررسی و ذخیره بر اساس تعداد

    // Composite indexes
    void createCompositeIndexes(const QString &tableName, const QMap<QString, QString> &fields);

private:
    // Database connection
   // QSqlDatabase m_db;

    // Auto-save timer
    QTimer *m_autoSaveTimer;

    QDateTime m_lastSaveTime;
    QElapsedTimer m_preciseTimer;
    qint64 m_baseTimestamp;

    // Thread safety
    QMutex *m_batchMutex;

    // Performance settings
    int m_batchSize;
    int m_maxBatchWaitTime;

    // Prepared statements for better performance
    QHash<QString, QString> m_preparedStatements;

    // Global patient ID management
    qint64 m_currentPatientId;
    QMutex m_patientIdMutex;

    // Data storage variables
    RepNibpResult _NibpResult;
    RepRespResult _RespResult;
    RepTempResult _TempResult;
    RepEcgResult _EcgResult;
    RepEcgParamResult _EcgParamResult;
    RepSpO2Result _SpO2Result;
    RepSpO2ParamResult _SpO2ParamResult;
    RepIbpResult _IbpResult;
    RepAlarmResult _AlarmResult;
    RepDeviceSetting _DeviceSetting;
    std::atomic<bool> m_standby{false};    // UI standby: results are not stored
    RepPatientSetting _PatientSetting;
    RepGasResult _GasResult;
    RepGasParamResult _GasParamResult;
    RepTTrend _TTrend;
    RepDisclosure _Disclosure;

    // NEW: Buffers برای جمع‌آوری داده‌های Disclosure بر اساس تعداد
    QVector<QVector<ECG_DATA_TYPE>> _disclosureEcgBuffer;
    QVector<quint8> _disclosureSpo2Buffer;
    QVector<RESP_DATA_TYPE> _disclosureRespBuffer;
    QVector<quint8> _disclosureIbpBuffer;
    QVector<Gas_DATA_TYPE> _disclosureGasBuffer;
    QMutex _disclosureBufferMutex;

    // NEW: تنظیمات ذخیره‌سازی بر اساس تعداد
    static const int DISCLOSURE_ECG_THRESHOLD = 24000;  // 1 دقیقه داده ECG
    static const int DISCLOSURE_SPO2_THRESHOLD = 5279;  // تقریباً 1 دقیقه SpO2
    static const int DISCLOSURE_RESP_THRESHOLD = 6000;  // تقریباً 1 دقیقه Resp
    static const int DISCLOSURE_IBP_THRESHOLD = 12000;   // تقریباً 1 دقیقه IBP
    static const int DISCLOSURE_GAS_THRESHOLD = 3000;   // تقریباً 1 دقیقه Gas

    // Update flags with thread safety
    volatile bool _patientSettingUpdated = false;
    volatile bool _ttrendUpdated = false;

    // for event
    TimeBuffer<QVector<QVector<ECG_DATA_TYPE>>> ecgBuffer   {16};
    TimeBuffer<QVector<RESP_DATA_TYPE>>         respBuffer  {16};
    TimeBuffer<QVector<Gas_DATA_TYPE>>          gasBuffer   {16};
    TimeBuffer<QVector<SPO2_DATA_TYPE>>         spo2Buffer  {16};
    TimeBuffer<QVector<quint8>>                 ibp1Buffer  {16};

    struct PendingEvent
    {
        int     trigCondition;
        QString trigMessage;
        qint64 triggerTime;
        qint64 endTime;

        QVector<TimePacket<QVector<QVector<ECG_DATA_TYPE>>>> ecgBefore;
        QVector<TimePacket<QVector<RESP_DATA_TYPE>>>         respBefore;
        QVector<TimePacket<QVector<Gas_DATA_TYPE>>>          gasBefore;
        QVector<TimePacket<QVector<SPO2_DATA_TYPE>>>         spo2Before;
        QVector<TimePacket<QVector<quint8>>>                 ibp1Before;

        QVector<TimePacket<QVector<QVector<ECG_DATA_TYPE>>>> ecgAfter;
        QVector<TimePacket<QVector<RESP_DATA_TYPE>>>         respAfter;
        QVector<TimePacket<QVector<Gas_DATA_TYPE>>>          gasAfter;
        QVector<TimePacket<QVector<SPO2_DATA_TYPE>>>         spo2After;
        QVector<TimePacket<QVector<quint8>>>                 ibp1After;
    };

    QMutex m_pendingMutex;
    QList<std::shared_ptr<PendingEvent>> m_pendingEvents;

    // ---- Raw ECG (RepEcgRawChosen) snapshot around each ECG alarm -> table `alarmrawecg` ----
    // Window: RAW_ALARM_BEFORE_SEC before the alarm + RAW_ALARM_AFTER_MS after it.
    // One row per alarm (pId, timestamp, alarmName, rawData = qCompress'ed QVector<quint16>).
    // The CSV is produced on demand by RawEcgExporter (Maintenance > Export); old rows are removed by delete_old_data.sql.
    static const int    RAW_ALARM_BEFORE_SEC     = 120;
    static const int    RAW_ALARM_AFTER_MS       = 10000;

    TimeBuffer<QVector<ECG_RAWDATA_TYPE>> ecgRawBuffer {RAW_ALARM_BEFORE_SEC};

    struct PendingRawAlarm
    {
        int     condition;
        QString alarmName;
        qint64  patientId;      // patient at the moment of the alarm
        qint64  triggerTime;    // wall clock (ms since epoch)
        QVector<TimePacket<QVector<ECG_RAWDATA_TYPE>>> before;
    };

    void onRawAlarmTriggered(int almCdtn);
    void finalizeRawAlarm(std::shared_ptr<PendingRawAlarm> alarm);
    bool insertAlarmRawEcgData(qint64 patientId, const QString &timestamp, const QString &alarmName,
                               const QVector<ECG_RAWDATA_TYPE> &rawData);
    static QString alarmConditionName(int condition);

    bool isAlarmTriggered = false;
    void onAlarmTriggered(int almCdtn, QString almMsg);
    void finalizeTriggeredEvent(std::shared_ptr<PendingEvent> event);
    void saveEventRespToFile(const std::shared_ptr<PendingEvent>& event);
    void saveEventEcgToFile(const std::shared_ptr<PendingEvent>& event);
    int  findMainSignal(int alarmCondition);
    void dumpEcgInputToFile();
    static QVector<QVector<ECG_DATA_TYPE>> toChannelMajor(const QVector<QVector<ECG_DATA_TYPE>>& in);

};

template <typename T>
QVector<TimePacket<T>> combineSnapshots(const QVector<TimePacket<T>>& before,
                                        const QVector<TimePacket<T>>& after)
{
    QVector<TimePacket<T>> combined;
    combined.reserve(before.size() + after.size());

    if (before.isEmpty()) return after;
    if (after.isEmpty()) return before;

    auto lastTimeBefore = before.back().timestamp;
    int startIndexAfter = 0;

    // حذف نمونه‌های overlapping از ابتدای after
    while (startIndexAfter < after.size() && after[startIndexAfter].timestamp <= lastTimeBefore) {
        startIndexAfter++;
    }

    // اضافه کردن before
    for (const auto &pkt : before) {
        combined.append(pkt);
    }

    // اضافه کردن after بدون overlapping
    for (int i = startIndexAfter; i < after.size(); ++i) {
        combined.append(after[i]);
    }

    return combined;
}

#endif // DB_H
