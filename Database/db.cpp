#include "db.h"
#include <QCoreApplication>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QSqlQuery>
#include <QSqlError>
#include <QRegularExpression>
#include <QHash>
#include <QMap>
#include <QSet>
#include <QVariant>
#include <QMetaObject>
#include <QMetaEnum>
#include <QMetaProperty>
#include <QDateTime>
#include <QSqlRecord>
#include <QThread>
#include <QMutex>
#include <QMutexLocker>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDataStream>
#include <QtCore/qbytearray.h>
#include "databasemanager.h"


QElapsedTimer gMonotonicTimer;


DB::DB(QObject *parent)
    : QObject(parent)
    , _patientSettingUpdated(false)
    , _ttrendUpdated(false)
    , m_autoSaveTimer(new QTimer(this))
    , m_batchMutex(new QMutex())
    , m_batchSize(1000)
    , m_currentPatientId(-1)
{
    qDebug() << "[DB] Initializing...";

    // بررسی و ایجاد database
    if (!DatabaseManager::instance().ensureDatabaseExists()) {
        qCritical() << "[DB] Failed to ensure database exists!";
        return;
    }

    // تست اتصال
    if (!DatabaseManager::instance().testConnection()) {
        qCritical() << "[DB] Connection test failed!";
        return;
    }

    // ایجاد جداول
    initializeFromRep();

    // بازیابی بیمار جاری (فعال، ترخیص/حذف نشده) بعد از ری‌استارت سرویس.
    // با تاخیر صفر اجرا می‌شود تا initConnections() در main.cpp فرصت اتصال سیگنال‌ها را
    // قبل از emit شدن sendOutPatientSetting داشته باشد.
    QTimer::singleShot(0, this, &DB::updateCurrentPatientId);

    // آماده‌سازی prepared statements
    prepareBatchStatements();

    // راه‌اندازی timestamp دقیق
    m_lastSaveTime = QDateTime::currentDateTime();
    m_baseTimestamp = QDateTime::currentSecsSinceEpoch();
    m_preciseTimer.start();

    qDebug() << "[DB] Base timestamp initialized:" << m_baseTimestamp
             << "=" << QDateTime::fromSecsSinceEpoch(m_baseTimestamp).toString("yyyy-MM-dd hh:mm:ss");

    // Setup auto-save timer
    m_autoSaveTimer->setSingleShot(false);
    m_autoSaveTimer->setInterval(1000);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &DB::saveAllDataToDatabase);

    startAutoSave();
    qDebug() << "DB initialized with high-performance settings.";

    static bool started = false;
    if (!started)
    {
        gMonotonicTimer.start();
        started = true;
    }



}

DB::~DB()
{
    qDebug() << "[DB] Shutting down...";

    stopAutoSave();
    flushPendingBatches();

    delete m_batchMutex;

    qDebug() << "[DB] Shutdown complete";
}
QString DB::getPreciseTimestamp()
{
    // محاسبه timestamp بر اساس زمان سپری شده از شروع
    qint64 elapsedMs = m_preciseTimer.elapsed();

    // محاسبه تعداد دقیق ثانیه‌های سپری شده (رند شده به نزدیک‌ترین ثانیه)
    qint64 secondsPassed = qRound(elapsedMs / 1000.0);

    // timestamp دقیق: baseTimestamp + secondsPassed (در واحد ثانیه)
    qint64 preciseTimestamp = m_baseTimestamp + secondsPassed;

    // تبدیل از epoch seconds به QDateTime
    QDateTime preciseDateTime = QDateTime::fromSecsSinceEpoch(preciseTimestamp);

    return preciseDateTime.toString("yyyy-MM-dd hh:mm:ss");
}
void DB::prepareBatchStatements()
{
    DatabaseManager& dbMgr = DatabaseManager::instance();

    // Patient Setting
    dbMgr.setPreparedStatement("patientsetting",
                               "INSERT INTO `patientsetting` "
                               "(timestamp, bedNo, roomNo, patientNo, gender, category, dOB, firstName, lastName, "
                               "height, weight, status, bloodType, timeDischarge) "
                               "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");

    // TTrend
    dbMgr.setPreparedStatement("ttrend",
                               "INSERT INTO `ttrend` "
                               "(timestamp, pId, hr, spo2, nibpSys, nibpDia, nibpMean, nibpTime, nibpMsgError, nibpModuleStatus, nibpPulseRate, rr, rrSource, pr, prSource, "
                               "ibp1Sys, ibp1Dia, ibp1Mean, ibp1Label, ibp1Ppv, t1, t2, etCo2, fiCo2) "
                               "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");

    // Event
    dbMgr.setPreparedStatement("trendeventsignal",
                               "INSERT INTO `trendeventsignal` "
                               "(timestamp, pId, alarmMsg, mainSignal, ecgData, signalData, respData, gasData, ibpData) "
                               "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)");

    // Raw ECG around ECG alarms
    dbMgr.setPreparedStatement("alarmrawecg",
                               "INSERT INTO `alarmrawecg` "
                               "(timestamp, pId, alarmName, rawData) "
                               "VALUES (?, ?, ?, ?)");

    // Disclosure
    dbMgr.setPreparedStatement("disclosure",
                               "INSERT INTO `disclosure` "
                               "(timestamp, pId, ecgData, spo2Data, respData, ibpData, gasData) "
                               "VALUES (?, ?, ?, ?, ?, ?, ?)");

    qDebug() << "[DB] Prepared statements registered";
}

// Insert methods remain largely the same but are optimized
bool DB::insertPatientSettingData(const RepPatientSetting &data, const QString &timestamp)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (!db.isValid() || !db.isOpen()) {
        qWarning() << "[DB] Cannot get write connection for patient setting";
        return false;
    }

    QSqlQuery query(db);

    bool shouldInsert = (data.status() == PATIENT_STATTUS_NEW) || (data.id() <= 0);

    if (!shouldInsert && data.id() > 0) {
        // به‌روزرسانی بیمار موجود
        QString updateSql =
                "UPDATE `patientsetting` SET "
                "timestamp = ?, bedNo = ?, roomNo = ?, patientNo = ?, gender = ?, category = ?, "
                "dOB = ?, firstName = ?, lastName = ?, height = ?, weight = ?, status = ?, "
                "bloodType = ?, timeDischarge = ? "
                "WHERE id = ?";

        query.prepare(updateSql);
        query.addBindValue(timestamp);
        query.addBindValue(data.bedNo());
        query.addBindValue(data.roomNo());
        query.addBindValue(data.patientNo());
        query.addBindValue(data.gender());
        query.addBindValue(data.category());
        query.addBindValue(data.dOB());
        query.addBindValue(data.firstName());
        query.addBindValue(data.lastName());
        query.addBindValue(data.height());
        query.addBindValue(data.weight());
        query.addBindValue(data.status());
        query.addBindValue(data.bloodType());
        query.addBindValue(data.timeDischarge().toString("yyyy-MM-dd hh:mm:ss"));
        query.addBindValue(data.id());

        if (query.exec()) {
            QMutexLocker locker(&m_patientIdMutex);
            m_currentPatientId = data.id();

            RepPatientSetting updatedData = data;
            updatedData.setId(m_currentPatientId);
            emit sendOutPatientSetting(updatedData);
            return true;
        }
    } else {
        // درج بیمار جدید
        QString sql = DatabaseManager::instance().getPreparedStatement("patientsetting");
        query.prepare(sql);

        query.addBindValue(timestamp);
        query.addBindValue(data.bedNo());
        query.addBindValue(data.roomNo());
        query.addBindValue(data.patientNo());
        query.addBindValue(data.gender());
        query.addBindValue(data.category());
        query.addBindValue(data.dOB());
        query.addBindValue(data.firstName());
        query.addBindValue(data.lastName());
        query.addBindValue(data.height());
        query.addBindValue(data.weight());
        query.addBindValue(data.status());
        query.addBindValue(data.bloodType());
        query.addBindValue(data.timeDischarge().toString("yyyy-MM-dd hh:mm:ss"));

        if (query.exec()) {
            QVariant lastId = query.lastInsertId();
            if (lastId.isValid()) {
                QMutexLocker locker(&m_patientIdMutex);
                m_currentPatientId = lastId.toLongLong();

                RepPatientSetting updatedData = data;
                updatedData.setId(m_currentPatientId);
                emit sendOutPatientSetting(updatedData);
                return true;
            }
        }
    }

    qWarning() << "Patient Setting operation failed:" << query.lastError().text();
    return false;
}
bool DB::insertTTrendData(const RepTTrend &data, const QString &timestamp)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (!db.isValid() || !db.isOpen()) {
        qWarning() << "[DB] Cannot get write connection for ttrend";
        return false;
    }

    QString sql = DatabaseManager::instance().getPreparedStatement("ttrend");
    QSqlQuery query(db);
    query.prepare(sql);

    query.addBindValue(timestamp);
    query.addBindValue(m_currentPatientId);
    query.addBindValue(data.hr());
    query.addBindValue(data.spo2());
    query.addBindValue(data.nibpSys());
    query.addBindValue(data.nibpDia());
    query.addBindValue(data.nibpMean());
    query.addBindValue(data.nibpTime());
    query.addBindValue(data.nibpMsgError());
    query.addBindValue(data.nibpModuleStatus());
    query.addBindValue(data.nibpPulseRate());
    query.addBindValue(data.rr());
    query.addBindValue(data.rrSource());
    query.addBindValue(data.pr());
    query.addBindValue(data.prSource());
    query.addBindValue(data.ibp1Sys());
    query.addBindValue(data.ibp1Dia());
    query.addBindValue(data.ibp1Mean());
    query.addBindValue(data.ibp1Label());
    query.addBindValue(data.ibp1Ppv());
    query.addBindValue(data.t1());
    query.addBindValue(data.t2());
    query.addBindValue(data.etCo2());
    query.addBindValue(data.fiCo2());

    if (!query.exec()) {
        qWarning() << "TT Trend insert failed:" << query.lastError().text();
        return false;
    }
    return true;
}
bool DB::insertTrendEventSignalData(const RepTrendEventSignal &data, const QString &timestamp)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (!db.isValid() || !db.isOpen()) {
        qWarning() << "[DB] Cannot get write connection for event";
        return false;
    }

    QString sql = DatabaseManager::instance().getPreparedStatement("trendeventsignal");
    QSqlQuery query(db);
    query.prepare(sql);

    query.addBindValue(timestamp);
    query.addBindValue(m_currentPatientId);
    query.addBindValue(data.alarmMsg());
    query.addBindValue(data.mainSignal());
    query.addBindValue(serializeEcgData(data.ecgData()));
    query.addBindValue(serializeUint8Vector(data.signalData()));
    query.addBindValue(serializeRespData(data.respData()));
    query.addBindValue(serializeGasData(data.gasData()));
    query.addBindValue(serializeIbpData(data.ibpData()));

    if (!query.exec()) {
        qWarning() << "TrendEventSignal insert failed:" << query.lastError().text();
        return false;
    }

    qDebug() << "TrendEventSignal data saved successfully for patient:" << m_currentPatientId;
    return true;
}
bool DB::insertDisclosureData(const RepDisclosure &data, const QString &timestamp)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (!db.isValid() || !db.isOpen()) {
        qWarning() << "[DB] Cannot get write connection for disclosure";
        return false;
    }

    QString sql = DatabaseManager::instance().getPreparedStatement("disclosure");
    QSqlQuery query(db);
    query.prepare(sql);

    query.addBindValue(timestamp);
    query.addBindValue(m_currentPatientId);
    query.addBindValue(serializeEcgData(data.ecgData()));
    query.addBindValue(serializeUint8Vector(data.spo2Data()));
    query.addBindValue(serializeRespData(data.respData()));
    query.addBindValue(serializeIbpData(data.ibpData()));
    query.addBindValue(serializeGasData(data.gasData()));

    if (!query.exec()) {
        qWarning() << "Disclosure insert failed:" << query.lastError().text();
        return false;
    }

    // qDebug() << "Disclosure data saved successfully for patient:" << m_currentPatientId;
    return true;
}
void DB::initializeFromRep()
{
    deploySqlFile();

    QFile f(":/rep/ipcGlobal.rep");
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open resource:" << f.fileName();
        return;
    }
    QTextStream in(&f);
    QString content = in.readAll();
    f.close();

    QHash<QString, QString> typeMap = {
        { "qint64",  "BIGINT"  },
        { "qint8",   "TINYINT" },
        { "int",     "INT" },
        { "quint8",  "TINYINT UNSIGNED" },
        { "quint16", "SMALLINT UNSIGNED" },
        { "quint32", "INT UNSIGNED" },
        { "float",   "FLOAT"    },
        { "double",  "DOUBLE"  },
        { "QString", "VARCHAR(255)"    },
        { "bool",    "TINYINT(1)" },
        { "QDateTime", "DATETIME" },
        { "QVector", "LONGBLOB" },
        { "QMap",    "LONGTEXT" },
        { "QList",   "LONGTEXT" }
    };

    // Add devicesetting table manually
    QMap<QString, QString> deviceSettingFields = {
        {"demo", "TINYINT(1)"},
        {"deviceVolume", "INT"},
        {"beatVolume", "INT"},
        {"beatVolumeState", "INT"},
        {"alarmVolume", "INT"},
        {"alarmAudio", "INT"},
        {"alarmMode", "INT"},
        {"acknowledge", "TINYINT(1)"},
        {"infoAlarm", "LONGTEXT"},
        {"infoAnalogBoards", "LONGTEXT"},
        {"infoNetwork", "LONGTEXT"},
        {"infoDB", "LONGTEXT"},
        {"infoSignalProc", "LONGTEXT"},
        {"infoUI", "LONGTEXT"},
        {"info", "LONGTEXT"}
    };

    QRegularExpression podRe(
                R"((?://[^\n]*\n\s*)*POD\s+(\w+)\s*\(\s*([\s\S]*?)\)\s*;)",
                QRegularExpression::DotMatchesEverythingOption
                );
    auto it = podRe.globalMatch(content);

    QVector<QPair<QString, QMap<QString, QString>>> tablesData;
    QVector<QPair<QString, QMap<QString, QString>>> foreignKeysData;

    // Add devicesetting first
    tablesData.append(qMakePair(QString("devicesetting"), deviceSettingFields));
    foreignKeysData.append(qMakePair(QString("devicesetting"), QMap<QString, QString>()));

    while (it.hasNext()) {
        auto match = it.next();
        QString fullBlock = match.captured(0);
        QString podName = match.captured(1);
        QString fieldsText = match.captured(2);

        if (fullBlock.contains("@nosql")) {
            qDebug() << "Skipping" << podName << "due to @nosql";
            continue;
        }

        QString tableName = podName;
        if (tableName.startsWith("Rep"))
            tableName = tableName.mid(3);
        tableName = tableName.toLower();

        QStringList rawFields;
        {
            QString buf;
            int depth = 0;
            for (QChar c : fieldsText) {
                if (c == '<')      depth++;
                else if (c == '>') depth--;
                if (c == ',' && depth == 0) {
                    rawFields.append(buf.trimmed());
                    buf.clear();
                } else buf.append(c);
            }
            if (!buf.trimmed().isEmpty())
                rawFields.append(buf.trimmed());
        }

        QMap<QString, QString> fields;
        QMap<QString, QString> fkMap;

        for (const QString &raw : rawFields) {
            int idx = raw.lastIndexOf(' ');
            if (idx < 0) continue;
            QString qtType = raw.left(idx).trimmed();
            QString name = raw.mid(idx + 1).trimmed();

            if (name.endsWith(",")) {
                name = name.left(name.length() - 1);
            }

            if (name == "typeRequest") {
                continue;
            }

            QString sqlType;
            if (qtType.contains("QVector")) {
                sqlType = "LONGBLOB";
            } else if (qtType.contains("QMap") || qtType.contains("QList")) {
                sqlType = "LONGTEXT";
            } else {
                sqlType = typeMap.value(qtType, "TEXT");
            }

            fields.insert(name, sqlType);

            QRegularExpression fkRe(QStringLiteral(R"(@fk:%1->(\w+)\.(\w+))").arg(name));
            auto fit = fkRe.globalMatch(fullBlock);
            while (fit.hasNext()) {
                auto fm = fit.next();
                QString refTable = fm.captured(1).toLower();
                if (refTable.startsWith("rep"))
                    refTable = refTable.mid(3);
                refTable = refTable.toLower();
                fkMap.insert(name, refTable);
            }

            if (name.endsWith("Id") && !fkMap.contains(name)) {
                QString refT = name.left(name.length() - 2).toLower();
                if (refT == "p") refT = "patientsetting";
                fkMap.insert(name, refT);
            }
        }

        if (fields.isEmpty()) {
            qDebug() << "Skipping table" << tableName << "(no data fields)";
            continue;
        }

        tablesData.append(qMakePair(tableName, fields));
        foreignKeysData.append(qMakePair(tableName, fkMap));
    }

    // Create tables
    for (const auto &tableInfo : tablesData) {
        createTableWithoutFK(tableInfo.first, tableInfo.second);
    }

    // Add Foreign Keys
    for (int i = 0; i < tablesData.size(); i++) {
        const QString &tableName = tablesData[i].first;
        const QMap<QString, QString> &fkMap = foreignKeysData[i].second;
        addForeignKeys(tableName, fkMap);
    }

   // createCleanupEvent();
    QProcess::execute(
        "bash",
        {
            "-c",
            "mysql --no-defaults -u root med_device < /home/Monitor/sql/delete_old_data.sql"
        });
}

void DB::createTableWithoutFK(const QString &tableName, const QMap<QString, QString> &fields)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();

    QSqlQuery q(db);

    if (!db.tables().contains(tableName)) {
        QStringList sql;
        sql << QString("CREATE TABLE `%1` (").arg(tableName);
        sql << "    `id` BIGINT NOT NULL AUTO_INCREMENT PRIMARY KEY,";
        sql << "    `timestamp` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,";

        bool needsPatientId = (tableName != "devicesetting" && tableName != "patientsetting");
        if (needsPatientId && !fields.contains("pId")) {
            sql << "    `pId` BIGINT NOT NULL DEFAULT 0,";
        }

        for (auto it2 = fields.constBegin(); it2 != fields.constEnd(); ++it2) {
            if (it2.key().toLower() == "timestamp" || it2.key().toLower() == "id") {
                continue;
            }

            QString fieldType = it2.value();
            if (fieldType == "JSON") {
                fieldType = "LONGTEXT";
            }

            QString nullability = "NULL DEFAULT NULL";
            if (it2.key() == "pId") {
                nullability = "NOT NULL DEFAULT 0";
            } else if (fieldType.contains("TINYINT(1)")) {
                nullability = "NOT NULL DEFAULT 0";
            } else if (fieldType.contains("INT") && !fieldType.contains("UNSIGNED")) {
                nullability = "NULL DEFAULT NULL";
            } else if (it2.key() == "status") { // برای فیلد status
                nullability = "NOT NULL DEFAULT 1";
            }

            sql << QString("    `%1` %2 %3,").arg(it2.key(), fieldType, nullability);
        }

        QString lastLine = sql.last();
        if (lastLine.endsWith(",")) {
            sql[sql.size()-1] = lastLine.left(lastLine.length()-1);
        }

        sql << QString(") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci");
        sql << QString("  ROW_FORMAT=DYNAMIC");//COMPRESSED-> crash mysql :: remove patient
        //  sql << QString("  KEY_BLOCK_SIZE=8;");

        QString createTableSql = sql.join("\n");
        if (!q.exec(createTableSql)) {
            qWarning() << "CREATE" << tableName << "failed:" << q.lastError().text();
        } else {
            qDebug() << "Created table" << tableName;
            createCompositeIndexes(tableName, fields);
        }
    } else {
        updateExistingTableWithoutFK(tableName, fields);
        createCompositeIndexes(tableName, fields);
    }
}

void DB::updateExistingTableWithoutFK(const QString &tableName, const QMap<QString, QString> &fields)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();

    QSqlQuery q(db);

    QSet<QString> existing;
    if (q.exec(QString("DESCRIBE `%1`").arg(tableName))) {
        while (q.next()) {
            existing.insert(q.value(0).toString());
        }
    }

    if (!existing.contains("timestamp")) {
        QString alterTs = QString(
                    "ALTER TABLE `%1` ADD COLUMN `timestamp` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP"
                    ).arg(tableName);

        if (!q.exec(alterTs)) {
            qWarning() << "ALTER ADD timestamp failed:" << q.lastError().text();
        } else {
            qDebug() << "Added timestamp column to" << tableName;
        }
    }

    // اضافه کردن pId برای جداولی که نیاز دارند ولی ندارند
    bool needsPatientId = (tableName != "devicesetting" && tableName != "patientsetting");
    if (needsPatientId && !existing.contains("pId")) {
        QString alterPId = QString(
                    "ALTER TABLE `%1` ADD COLUMN `pId` BIGINT NOT NULL DEFAULT 0"
                    ).arg(tableName);

        if (!q.exec(alterPId)) {
            qWarning() << "ALTER ADD pId failed:" << q.lastError().text();
        } else {
            qDebug() << "Added pId column to" << tableName;
        }
    }

    // حذف ستون typeRequest اگر وجود دارد (از قبل موجود بوده)
    if (existing.contains("typeRequest")) {
        QString dropTypeRequest = QString(
                    "ALTER TABLE `%1` DROP COLUMN `typeRequest`"
                    ).arg(tableName);

        if (!q.exec(dropTypeRequest)) {
            qWarning() << "ALTER DROP typeRequest failed:" << q.lastError().text();
        } else {
            qDebug() << "Removed typeRequest column from" << tableName;
        }
    }

    for (auto it2 = fields.constBegin(); it2 != fields.constEnd(); ++it2) {
        const QString &col = it2.key();
        if (col.toLower() != "timestamp" && !existing.contains(col)) {
            QString fieldType = it2.value();
            if (fieldType == "JSON") {
                fieldType = "LONGTEXT";
            }

            QString nullability = "NULL DEFAULT NULL";
            if (fieldType.contains("TINYINT(1)")) {
                nullability = "NOT NULL DEFAULT 0";
            }

            QString alter = QString("ALTER TABLE `%1` ADD COLUMN `%2` %3 %4")
                    .arg(tableName, col, fieldType, nullability);

            if (!q.exec(alter)) {
                qWarning() << "ALTER ADD" << col << "failed:" << q.lastError().text();
            } else {
                qDebug() << "Added column" << col << "to" << tableName;
            }
        }
    }
}

bool DB::createCleanupEvent()
{
    QFile file("/home/Monitor/sql/delete_old_data.sql");

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            qWarning() << "Cannot open SQL file";
            return false;
        }

        QString sql = QTextStream(&file).readAll();

        QSqlDatabase db = DatabaseManager::instance().getWriteConnection();

        QSqlQuery q(db);

        if (!q.exec("SET GLOBAL event_scheduler = ON"))
        {
            qWarning() << q.lastError().text();
        }

        if (!q.exec(sql))
        {
            qWarning() << "Event creation failed:"
                       << q.lastError().text();

            return false;
        }

        qDebug() << "Cleanup event created";
        return true;
}

void DB::addForeignKeys(const QString &tableName, const QMap<QString, QString> &fkMap)
{
    if (fkMap.isEmpty()) return;

    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    QSqlQuery q(db);

    for (auto it = fkMap.constBegin(); it != fkMap.constEnd(); ++it) {
        const QString &col = it.key();
        const QString &refTable = it.value();

        if (!db.tables().contains(refTable)) {
            qDebug() << "Referenced table" << refTable << "does not exist, skipping FK for" << tableName << "." << col;
            continue;
        }

        QString checkSql = QString(
                    "SELECT COUNT(*) FROM information_schema.KEY_COLUMN_USAGE "
                    "WHERE TABLE_SCHEMA='%1' AND TABLE_NAME='%2' "
                    "AND COLUMN_NAME='%3' AND REFERENCED_TABLE_NAME='%4'"
                    ).arg(db.databaseName(), tableName, col, refTable);

        QSqlQuery checkQ(db);
        if (checkQ.exec(checkSql) && checkQ.next() && checkQ.value(0).toInt() > 0) {
            continue; // FK already exists
        }

        // اضافه کردن ایندکس به ستون FK در صورت نیاز
        QString indexSql = QString("ALTER TABLE `%1` ADD INDEX (`%2`)").arg(tableName, col);
        q.exec(indexSql); // اگر ایندکس وجود داشته باشه، نادیده می‌گیره

        QString alterFk = QString(
                    "ALTER TABLE `%1` "
                    "ADD FOREIGN KEY(`%2`) "
                    "REFERENCES `%3`(`id`) "
                    "ON DELETE CASCADE ON UPDATE CASCADE"
                    ).arg(tableName, col, refTable);

        if (!q.exec(alterFk)) {
            qDebug() << "ALTER ADD FK failed for" << tableName << "." << col << "->" << refTable << ":" << q.lastError().text();
        } else {
            qDebug() << "Added FK on" << tableName << ":" << col << "->" << refTable;
        }
    }
}

void DB::createCompositeIndexes(const QString &tableName, const QMap<QString, QString> &fields)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();

    QSqlQuery q(db);

    // بررسی اینکه آیا جدول حاوی pId است یا نه
    bool hasPatientId = fields.contains("pId") || tableName != "devicesetting";

    if (hasPatientId) {
        // ایندکس مرکب اصلی: pId + timestamp
        QString compositeIndex1 = QString(
                    "CREATE INDEX IF NOT EXISTS `idx_%1_pid_timestamp` ON `%1` (`pId`, `timestamp`)"
                    ).arg(tableName);

        if (!q.exec(compositeIndex1)) {
            qDebug() << "Composite index (pId, timestamp) creation failed for" << tableName
                     << ":" << q.lastError().text();
        } else {
            qDebug() << "Created composite index (pId, timestamp) for" << tableName;
        }

        // ایندکس مرکب ثانویه: timestamp + pId
        QString compositeIndex2 = QString(
                    "CREATE INDEX IF NOT EXISTS `idx_%1_timestamp_pid` ON `%1` (`timestamp`, `pId`)"
                    ).arg(tableName);

        if (!q.exec(compositeIndex2)) {
            qDebug() << "Composite index (timestamp, pId) creation failed for" << tableName
                     << ":" << q.lastError().text();
        } else {
            qDebug() << "Created composite index (timestamp, pId) for" << tableName;
        }
    } else {
        // برای جداولی مثل devicesetting که pId ندارند، فقط timestamp
        QString timestampIndex = QString(
                    "CREATE INDEX IF NOT EXISTS `idx_%1_timestamp` ON `%1` (`timestamp`)"
                    ).arg(tableName);

        if (!q.exec(timestampIndex)) {
            qDebug() << "Timestamp index creation failed for" << tableName
                     << ":" << q.lastError().text();
        } else {
            qDebug() << "Created timestamp index for" << tableName;
        }
    }

    // ایندکس اضافی برای فیلدهای مهم دیگر
    QStringList importantFields = {"status"};
    for (const QString &field : importantFields) {
        if (fields.contains(field)) {
            QString fieldIndex = QString(
                        "CREATE INDEX IF NOT EXISTS `idx_%1_%2` ON `%1` (`%2`)"
                        ).arg(tableName, field);

            if (!q.exec(fieldIndex)) {
                qDebug() << "Field index creation failed for" << tableName << "." << field
                         << ":" << q.lastError().text();
            }
        }
    }
}

void DB::createDatabase(const QString &host, const QString &user,
                        const QString &pass, const QString &dbName)
{
    {
        // استفاده از scope محدود برای مدیریت بهتر connection
        QSqlDatabase sysDb = QSqlDatabase::addDatabase("QMYSQL", "sys_temp");
        sysDb.setHostName(host);
        sysDb.setUserName(user);
        sysDb.setPassword(pass);

        if (!sysDb.open()) {
            qCritical() << "Cannot connect to server:" << sysDb.lastError().text();
            QSqlDatabase::removeDatabase("sys_temp");
            return;
        }

        QSqlQuery q(sysDb);
        QString createDb = QString(
                    "CREATE DATABASE IF NOT EXISTS `%1` "
                    "CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci"
                    ).arg(dbName);

        if (!q.exec(createDb)) {
            qCritical() << "CREATE DATABASE failed:" << q.lastError().text();
        } else {
            qDebug() << "Database" << dbName << "created successfully.";
        }

        sysDb.close();
    }
    // حالا connection را پاک می‌کنیم
    QSqlDatabase::removeDatabase("sys_temp");

    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    // تلاش مجدد برای اتصال به database اصلی
    if (!db.open()) {
        qCritical() << "Re-connect failed:" << db.lastError().text();
    } else {
        qDebug() << "Successfully connected to database" << dbName;
    }
}

void DB::optimizeDatabaseSettings()
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();

    QSqlQuery q(db);

    // بهینه‌سازی‌های عملکرد MySQL برای MariaDB/MySQL
    QStringList sessionOptimizations = {
        "SET SESSION autocommit = 1",
        "SET SESSION query_cache_type = ON",
        "SET SESSION sql_mode = 'NO_AUTO_VALUE_ON_ZERO'",
        "SET SESSION bulk_insert_buffer_size = 67108864",    // 64MB
        "SET SESSION max_heap_table_size = 134217728",       // 128MB
        "SET SESSION tmp_table_size = 134217728",            // 128MB
        "SET SESSION sort_buffer_size = 1048576",     // 1MB
        "SET SESSION read_buffer_size = 524288",      // 512KB
        "SET SESSION join_buffer_size = 524288"       // 512KB
    };

    for (const QString &sql : sessionOptimizations) {
        if (!q.exec(sql)) {
            qDebug() << "Session optimization skipped:" << sql << "-" << q.lastError().text();
        }
    }

    // تنظیمات GLOBAL (نیاز به دسترسی SUPER دارد - اختیاری)
    QStringList globalOptimizations = {
        "SET GLOBAL innodb_flush_log_at_trx_commit = 2",
        "SET GLOBAL sync_binlog = 0",
        "SET GLOBAL innodb_buffer_pool_size = 512M",
        "SET GLOBAL max_connections = 10",
        "SET GLOBAL table_open_cache = 100",
    };

    for (const QString &sql : globalOptimizations) {
        if (!q.exec(sql)) {
            qDebug() << "Global optimization skipped (requires SUPER privilege):" << sql;
        }
    }
}

void DB::updateCurrentPatientId()
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    QSqlQuery query(db);

    // فقط بیمار *فعال* (نه ترخیص‌شده، نه soft-delete شده) بیمار جاری محسوب می‌شود -
    // قبلا این کوئری صرفا آخرین id را برمی‌گرداند حتی اگر آن بیمار قبلا ترخیص شده باشد.
    bool found = query.exec(
                "SELECT * FROM `patientsetting` "
                "WHERE timeDischarge IS NULL AND isDelete IS NULL "
                "ORDER BY id DESC LIMIT 1"
                )
            && query.next();

    if (!found) {
        if (query.lastError().isValid()) {
            qWarning() << "Failed to restore current patient:" << query.lastError().text();
        } else {
            qDebug() << "No active patient found on startup";
        }
        QMutexLocker locker(&m_patientIdMutex);
        m_currentPatientId = -1;
        return;
    }

    qint64 restoredId = query.value("id").toLongLong();
    {
        QMutexLocker locker(&m_patientIdMutex);
        m_currentPatientId = restoredId;
    }
    qDebug() << "Current patient ID restored after startup:" << restoredId;

    // بیمار بازیابی‌شده را به Ui (از طریق CU) هم اطلاع بده تا صفحه‌ی Patient
    // مستقل از QSettings محلی، با منبع اصلی (دیتابیس) هم‌گام بماند.
    RepPatientSetting restored;
    restored.setId(restoredId);
    restored.setTimestamp(query.value("timestamp").toDateTime().toMSecsSinceEpoch());
    restored.setBedNo(query.value("bedNo").toInt());
    restored.setRoomNo(query.value("roomNo").toInt());
    restored.setPatientNo(query.value("patientNo").toString());
    restored.setGender(query.value("gender").toInt());
    restored.setCategory(query.value("category").toInt());
    restored.setDOB(query.value("dOB").toString());
    restored.setFirstName(query.value("firstName").toString());
    restored.setLastName(query.value("lastName").toString());
    restored.setHeight(query.value("height").toFloat());
    restored.setWeight(query.value("weight").toFloat());
    restored.setStatus(PATIENT_STATTUS_UPDATE);
    restored.setBloodType(query.value("bloodType").toInt());
    restored.setTimeDischarge(query.value("timeDischarge").toDateTime());

    emit sendOutPatientSetting(restored);
}

void DB::startAutoSave()
{
    if (!m_autoSaveTimer->isActive()) {
        m_autoSaveTimer->start();
        qDebug() << "Auto-save started with interval:" << m_autoSaveTimer->interval() << "ms";
    }
}

void DB::stopAutoSave()
{
    if (m_autoSaveTimer->isActive()) {
        m_autoSaveTimer->stop();
        qDebug() << "Auto-save stopped";
    }
}

void DB::setAutoSaveInterval(int milliseconds)
{
    m_autoSaveTimer->setInterval(milliseconds);
    qDebug() << "Auto-save interval set to:" << milliseconds << "ms";
}

void DB::clearTTrendData()
{
    // Clear all TTrend data after insert
    _TTrend = RepTTrend(); // Reset to default values
    // qDebug() << "TTrend data cleared";
}
void DB::clearDisclosureData()
{
    _Disclosure = RepDisclosure(); // Reset to default values

    // پاک کردن buffer ها
    QMutexLocker locker(&_disclosureBufferMutex);
    for (int i = 0; i < _disclosureEcgBuffer.size(); i++) {
        _disclosureEcgBuffer[i].clear();
    }
    _disclosureSpo2Buffer.clear();
    _disclosureRespBuffer.clear();
    _disclosureIbpBuffer.clear();
    _disclosureGasBuffer.clear();
}
void DB::updateTTrendFromData()
{
    // This method can be used to aggregate TTrend data from multiple sources
    // Currently handled in individual get methods
}

void DB::saveAllDataToDatabase()
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();

    if (!db.isOpen()) {
        qWarning() << "Database is not open!";
        return;
    }

    // بررسی وجود بیمار فعال
    {
        QMutexLocker patientLocker(&m_patientIdMutex);
        if (m_currentPatientId <= 0) {
            // هیچ بیمار فعالی نداریم، داده‌ها را ذخیره نمی‌کنیم
            qDebug() << "No active patient - skipping data save";
            return;
        }
    }

    QMutexLocker locker(m_batchMutex);
    QString currentTimestamp = getPreciseTimestamp();


    bool hasUpdatedData = _patientSettingUpdated ||_ttrendUpdated;

    if (!hasUpdatedData) {
        return;
    }

    // شروع تراکنش برای بهتر شدن عملکرد
    db.transaction();

    try {
        // ذخیره داده‌ها فقط اگر بیمار فعال داریم
        if (_patientSettingUpdated) {
            insertPatientSettingData(_PatientSetting, currentTimestamp);
            _patientSettingUpdated = false;
        }
        if (_ttrendUpdated) {
            insertTTrendData(_TTrend, currentTimestamp);
            _ttrendUpdated = false;
            clearTTrendData(); // Clear TTrend data after insert
        }

        db.commit();
        //  qDebug() << "Batch saved successfully at" << currentTimestamp;

    } catch (...) {
        db.rollback();
        qWarning() << "Transaction failed, rolled back";
    }
}
void DB::checkAndSaveDisclosure()
{
    QMutexLocker bufferLocker(&_disclosureBufferMutex);

    // بررسی آیا هر کدام از بافرها به threshold رسیده‌اند
    bool shouldSave = false;
    int maxLeadSize = 0;

    // پیدا کردن بیشترین اندازه lead در ECG
    for (const auto& lead : _disclosureEcgBuffer) {
        if (lead.size() > maxLeadSize) {
            maxLeadSize = lead.size();
        }
    }

    // بررسی آستانه‌ها
    if (maxLeadSize >= DISCLOSURE_ECG_THRESHOLD
            && _disclosureRespBuffer.size() >= DISCLOSURE_RESP_THRESHOLD
            && _disclosureIbpBuffer.size() >= DISCLOSURE_IBP_THRESHOLD) {
        shouldSave = true;
        //  qDebug() << "[Disclosure] ECG buffer reached threshold:" << maxLeadSize;
    }



    if (!shouldSave) {
        return; // هنوز به threshold نرسیده‌ایم
    }

    // آماده‌سازی داده‌ها برای ذخیره
    _Disclosure.setEcgData(_disclosureEcgBuffer);
    _Disclosure.setSpo2Data(_disclosureSpo2Buffer);
    _Disclosure.setRespData(_disclosureRespBuffer);
    _Disclosure.setIbpData(_disclosureIbpBuffer);
    _Disclosure.setGasData(_disclosureGasBuffer);

    bufferLocker.unlock(); // آزاد کردن mutex قبل از ذخیره در دیتابیس

    // ذخیره در دیتابیس
    QString currentTimestamp = getPreciseTimestamp();

    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (db.isOpen() && m_currentPatientId > 0) {
        db.transaction();
        try {
            if (insertDisclosureData(_Disclosure, currentTimestamp)) {
                //                qDebug() << "[Disclosure] Data saved successfully - ECG samples:" << maxLeadSize
                //                         << "SpO2:" << _disclosureSpo2Buffer.size()
                //                         << "Resp:" << _disclosureRespBuffer.size()
                //                         << "IBP:" << _disclosureIbpBuffer.size()
                //                         << "Gas:" << _disclosureGasBuffer.size();
            }
            db.commit();
        } catch (...) {
            db.rollback();
            qWarning() << "[Disclosure] Transaction failed";
        }
    }

    // پاک کردن بافرها پس از ذخیره
    clearDisclosureData();
}

// Helper functions for data serialization
QByteArray DB::serializeRespData(const QVector<RESP_DATA_TYPE> &data)
{
    QByteArray result;
    QDataStream stream(&result, QIODevice::WriteOnly);
    stream << data;
    return qCompress(result);
}

QByteArray DB::serializeEcgData(const QVector<QVector<ECG_DATA_TYPE>> &data)
{
    QByteArray result;
    QDataStream stream(&result, QIODevice::WriteOnly);
    stream << data;

    QByteArray compressed = qCompress(result);


    return compressed;
}

QByteArray DB::serializeUint8Vector(const QVector<quint8> &data)
{
    QByteArray result;
    QDataStream stream(&result, QIODevice::WriteOnly);
    stream << data;
    return qCompress(result);
}

QByteArray DB::serializeGasData(const QVector<Gas_DATA_TYPE> &data)
{
    QByteArray result;
    QDataStream stream(&result, QIODevice::WriteOnly);
    stream << data;
    return qCompress(result);
}
QByteArray DB::serializeIbpData(const QVector<quint8> &data)
{
    QByteArray result;
    QDataStream stream(&result, QIODevice::WriteOnly);
    stream << data;
    return qCompress(result);
}
QString DB::serializeIntBoolMap(const QMap<int, bool> &data)
{
    QJsonObject obj;
    for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        obj[QString::number(it.key())] = it.value();
    }
    return QJsonDocument(obj).toJson(QJsonDocument::Compact);
}

QString DB::serializeIntIntMap(const QMap<int, int> &data)
{
    QJsonObject obj;
    for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        obj[QString::number(it.key())] = it.value();
    }
    return QJsonDocument(obj).toJson(QJsonDocument::Compact);
}

QString DB::serializeIntFloatMap(const QMap<int, float> &data)
{
    QJsonObject obj;
    for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        obj[QString::number(it.key())] = static_cast<double>(it.value());
    }
    return QJsonDocument(obj).toJson(QJsonDocument::Compact);
}

QString DB::serializeIntVectorData(const QVector<QVector<int>> &data)
{
    QJsonArray mainArray;
    for (const auto &vec : data) {
        QJsonArray subArray;
        for (int val : vec) {
            subArray.append(val);
        }
        mainArray.append(subArray);
    }
    return QJsonDocument(mainArray).toJson(QJsonDocument::Compact);
}

QString DB::serializeStringStringMap(const QMap<QString, QString> &data)
{
    QJsonObject obj;
    for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        obj[it.key()] = it.value();
    }
    return QJsonDocument(obj).toJson(QJsonDocument::Compact);
}

QString DB::serializeAlarmBoxItems(const QList<QMap<int, QVariant>> &data)
{
    QJsonArray mainArray;
    for (const auto &map : data) {
        QJsonObject obj;
        for (auto it = map.constBegin(); it != map.constEnd(); ++it) {
            obj[QString::number(it.key())] = QJsonValue::fromVariant(it.value());
        }
        mainArray.append(obj);
    }
    return QJsonDocument(mainArray).toJson(QJsonDocument::Compact);
}

void DB::flushPendingBatches()
{
    QMutexLocker locker(m_batchMutex);
    // اجرای آخرین batch های pending
    saveAllDataToDatabase();
}

bool DB::deploySqlFile()
{
    const QString dstDir = "/home/Monitor/sql";
    const QString dstFile = dstDir + "/delete_old_data.sql";

    QDir().mkpath(dstDir);

    QFile::remove(dstFile);

    if (!QFile::copy(":/sql/delete_old_data.sql", dstFile))
    {
        //  emit logMessage("Cannot deploy delete_old_data.sql");
        return false;
    }

    // emit logMessage("delete_old_data.sql deployed");
    return true;
}


void DB::getNibpResultData(RepNibpResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    // _NibpResult = value;
    //_nibpUpdated = true;

    _TTrend.setNibpSys (value.sys ());
    _TTrend.setNibpDia (value.dia ());
    _TTrend.setNibpMean (value.map ());
    _TTrend.setNibpTime (value.timestamp ());
    _TTrend.setNibpMsgError (value.msgError ());
    _TTrend.setNibpModuleStatus (value.moduleStatus ());
    _TTrend.setNibpPulseRate (value.pulseRate ());
    _ttrendUpdated = true;

}

void DB::getRespResultData(RepRespResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);

    // Store in buffer for events
    respBuffer.enqueue(value.respData());

    // Update Disclosure data
    {
        QMutexLocker bufferLocker(&_disclosureBufferMutex);
        _disclosureRespBuffer.append(value.respData());
    }
    checkAndSaveDisclosure();
}

void DB::getRespParamResultData(RepRespParamResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);

    // Update TTrend
    _TTrend.setRr(value.respRate());
    _ttrendUpdated = true;
}

void DB::getTempResultData(RepTempResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    // _TempResult = value;
    // _tempUpdated = true;

    _TTrend.setT1 (value.t1 ());
    _TTrend.setT2 (value.t2 ());
    _ttrendUpdated = true;

}

void DB::getEcgRawChosenData(RepEcgRawChosen value)
{
    if (m_standby) return;   // nothing is stored in standby
    // TimeBuffer is internally thread-safe; keep the last RAW_ALARM_BEFORE_SEC seconds
    ecgRawBuffer.enqueue(value.ecgRawSignal());
}

void DB::getEcgResultData(RepEcgResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    // Store in buffer for events
    ecgBuffer.enqueue((value.ecgSignal()));

    // Disclosure buffer
    {
        QMutexLocker bufferLocker(&_disclosureBufferMutex);

        if (_disclosureEcgBuffer.isEmpty()) {
            int leadCount = value.ecgSignal().size();
            _disclosureEcgBuffer.resize(leadCount);

        }


        const auto& ecgSignal = value.ecgSignal();
        for (int lead = 0; lead < ecgSignal.size(); lead++) {
            _disclosureEcgBuffer[lead].append(ecgSignal[lead]);
        }


    }

    checkAndSaveDisclosure();
}

void DB::getEcgParamResultData(RepEcgParamResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    // _EcgParamResult = value;
    // _ecgParamUpdated = true;

    _TTrend.setHr (value.heartRate ());
    _ttrendUpdated = true;
}

void DB::getSpO2ResultData(RepSpO2Result value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    // Store in buffer for events
    spo2Buffer.enqueue(value.signalData());

    // Disclosure buffer
    {
        QMutexLocker bufferLocker(&_disclosureBufferMutex);
        _disclosureSpo2Buffer.append(value.signalData());
    }

    checkAndSaveDisclosure();
}

void DB::getSpO2ParamResultData(RepSpO2ParamResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    // _SpO2ParamResult = value;
    // _spo2ParamUpdated = true;

    _TTrend.setSpo2 (value.spo2 ());
    _TTrend.setPr (value.pr ());
    _ttrendUpdated = true;
}

void DB::getIbp1ResultData(RepIbpSignalResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);


    // Store in buffer for events
    ibp1Buffer.enqueue(value.ibpData());

    // Disclosure buffer
    {
        QMutexLocker bufferLocker(&_disclosureBufferMutex);
        _disclosureIbpBuffer.append(value.ibpData());
    }
    checkAndSaveDisclosure();
}

void DB::getIbp1ParamResultData(RepIbpParamResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);

    // Update TTrend
    _TTrend.setIbp1Sys(value.sys());
    _TTrend.setIbp1Dia(value.dia());
    _TTrend.setIbp1Mean(value.mean());
    _TTrend.setIbp1Ppv(value.ppv());
    _ttrendUpdated = true;
}

void DB::getAlarmResultData(RepAlarmResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    //  _AlarmResult = value;
    // _alarmUpdated = true;
    const QList<QMap<int, QVariant>> alarms = value.activeAlarm();
    for (const QMap<int, QVariant> &alarm : alarms)
    {
        if (alarm.value(EnumALARM::ALARM_PARAM_ISNEW) == true)
        {
            //isAlarmTriggered = true;
            onAlarmTriggered(alarm.value (EnumALARM::ALARM_PARAM_CONDITION_INDEX).toInt(), alarm.value (EnumALARM::ALARM_PARAM_TEXT).toString ());
            // raw ECG snapshot only for ECG-category alarms (ECG / ARR / ST), same classification as Review events
            const int condition = alarm.value (EnumALARM::ALARM_PARAM_CONDITION_INDEX).toInt();
            if (findMainSignal(condition) == EnumDB::EVENT_SIGNAL_CATEGORY_ECG)
                onRawAlarmTriggered(condition);

            //break;
        }
    }


}

void DB::getDeviceSettingData(RepDeviceSetting value)
{
    QMutexLocker locker(m_batchMutex);
    // _DeviceSetting = value;
    // _deviceSettingUpdated = true;

    if (m_standby != value.standby()) {
        m_standby = value.standby();
        qDebug() << (m_standby ? "Standby - stopping data collection" : "Resume monitor - data collection restarted");
    }
}

void DB::getPatientSettingData(RepPatientSetting value)
{
    qDebug()<<"id : "<<value.id ();
    qDebug()<<"timestamp : "<<value.timestamp();
    qDebug()<<"bedNo : "<<value.bedNo ();
    qDebug()<<"roomNo : "<<value.roomNo ();
    qDebug()<<"patientNo : "<<value.patientNo ();
    qDebug()<<"gender : "<<value.gender ();
    qDebug()<<"category : "<<value.category ();
    qDebug()<<"dOB : "<<value.dOB ();
    qDebug()<<"firstName : "<<value.firstName ();
    qDebug()<<"lastName : "<<value.lastName ();
    qDebug()<<"height : "<<value.height ();
    qDebug()<<"weight : "<<value.weight ();
    qDebug()<<"status : "<<value.status ();
    qDebug()<<"bloodType : "<<value.bloodType ();
    qDebug()<<"timeDischarge : "<<value.timeDischarge ();

    QMutexLocker locker(m_batchMutex);

    switch (value.status()) {
    case PATIENT_STATTUS_NO_ACTION:
        // به‌روزرسانی pId گلوبال
    {
        QMutexLocker locker(&m_patientIdMutex);
        m_currentPatientId = value.id();
        qDebug() << "Patient setting updated. Current patient ID:" << m_currentPatientId;

    }
        break;
    case PATIENT_STATTUS_NEW:
        qDebug() << "New patient registered";
        //_PatientSetting = value;
        //_patientSettingUpdated = true;

        insertPatientSettingData(value, QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
        break;

    case PATIENT_STATTUS_UPDATE:
        qDebug() << "Updating existing patient data";
        updateExistingPatientData(value);
        break;

    case PATIENT_STATTUS_DISCHARG:
        qDebug() << "Patient discharged - stopping data collection";
        dischargePatient(value);
        break;

    default:
        qWarning() << "Unknown patient status:" << value.status();
        break;
    }
}

void DB::getGasResultData(RepGasResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    _GasResult = value;

    // Store in buffer for events
    gasBuffer.enqueue(value.Data());

    // Disclosure buffer
    {
        QMutexLocker bufferLocker(&_disclosureBufferMutex);
        _disclosureGasBuffer.append(value.Data());
    }

    checkAndSaveDisclosure();
}

void DB::getGasParamResultData(RepGasParamResult value)
{
    if (m_standby) return;   // nothing is stored in standby
    QMutexLocker locker(m_batchMutex);
    _GasParamResult = value;

    _TTrend.setFiCo2 (value.inspvals_co2 ());
    _TTrend.setEtCo2 (value.expvals_co2 ());
    _ttrendUpdated = true;
}

// Patient Management Methods
void DB::updateExistingPatientData(const RepPatientSetting &value)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (!db.isOpen()) {
        qWarning() << "Database is not open for patient update!";
        return;
    }

    qint64 targetPatientId = value.id() > 0 ? value.id() : m_currentPatientId;



    // بررسی وجود بیمار در دیتابیس
    QSqlQuery checkQuery(db);
    checkQuery.prepare("SELECT COUNT(*) FROM `patientsetting` WHERE id = ?");
    checkQuery.addBindValue(targetPatientId);

    if (!checkQuery.exec() || !checkQuery.next() || checkQuery.value(0).toInt() == 0) {
        qWarning() << "Patient with ID" << targetPatientId << "does not exist. Creating new patient.";
        QString currentTimestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        insertPatientSettingData(value, currentTimestamp);
        return;
    }

    // به‌روزرسانی اطلاعات بیمار
    QSqlQuery updateQuery(db);
    QString updateSql =
            "UPDATE `patientsetting` SET "
            "bedNo = ?, roomNo = ?, patientNo = ?, gender = ?, category = ?, "
            "dOB = ?, firstName = ?, lastName = ?, height = ?, weight = ?, "
            "bloodType = ?, timeDischarge = ?, timestamp = CURRENT_TIMESTAMP "
            "WHERE id = ?";

    updateQuery.prepare(updateSql);
    updateQuery.addBindValue(value.bedNo());
    updateQuery.addBindValue(value.roomNo());
    updateQuery.addBindValue(value.patientNo());
    updateQuery.addBindValue(value.gender());
    updateQuery.addBindValue(value.category());
    updateQuery.addBindValue(value.dOB());
    updateQuery.addBindValue(value.firstName());
    updateQuery.addBindValue(value.lastName());
    updateQuery.addBindValue(value.height());
    updateQuery.addBindValue(value.weight());
    updateQuery.addBindValue(value.bloodType());
    // Changed: Use QDateTime directly and convert to string
    updateQuery.addBindValue(value.timeDischarge().toString("yyyy-MM-dd hh:mm:ss"));
    updateQuery.addBindValue(targetPatientId);

    if (updateQuery.exec()) {
        qDebug() << "Patient data updated successfully for ID:" << targetPatientId;

        // به‌روزرسانی pId گلوبال اگر لازم باشد
        {
            QMutexLocker locker(&m_patientIdMutex);
            if (value.id() > 0) {
                m_currentPatientId = value.id();
            }
        }

        // به‌روزرسانی داده‌های محلی
        _PatientSetting = value;
        _patientSettingUpdated = true;
    } else {
        qWarning() << "Failed to update patient data:" << updateQuery.lastError().text();
    }
}

void DB::dischargePatient(const RepPatientSetting &value)
{
    // ذخیره ID فعلی قبل از تغییر آن
    qint64 currentPatientIdToDischarge;
    {
        QMutexLocker patientLocker(&m_patientIdMutex);
        currentPatientIdToDischarge = m_currentPatientId;
        qDebug() << "Discharging patient ID:" << currentPatientIdToDischarge;
    }

    // ذخیره داده‌های باقیمانده disclosure قبل از discharge
    {
        QMutexLocker bufferLocker(&_disclosureBufferMutex);
        if (!_disclosureEcgBuffer.isEmpty() || !_disclosureSpo2Buffer.isEmpty() ||
                !_disclosureRespBuffer.isEmpty() || !_disclosureIbpBuffer.isEmpty() ||
                !_disclosureGasBuffer.isEmpty()) {

            qDebug() << "[Discharge] Saving remaining disclosure data";

            _Disclosure.setEcgData(_disclosureEcgBuffer);
            _Disclosure.setSpo2Data(_disclosureSpo2Buffer);
            _Disclosure.setRespData(_disclosureRespBuffer);
            _Disclosure.setIbpData(_disclosureIbpBuffer);
            _Disclosure.setGasData(_disclosureGasBuffer);

            QString currentTimestamp = getPreciseTimestamp();
            insertDisclosureData(_Disclosure, currentTimestamp);
        }
    }


    // ایجاد کپی از value با زمان discharge فعلی
    RepPatientSetting updatedValue = value;
    QDateTime currentTime = QDateTime::currentDateTime();

    // به‌روزرسانی وضعیت بیمار در دیتابیس با استفاده از ID ذخیره شده
    updatePatientDischargeStatus(updatedValue, PATIENT_STATTUS_DISCHARG, currentPatientIdToDischarge, currentTime);

    // حالا currentPatientId را به -1 تنظیم کنید
    {
        QMutexLocker patientLocker(&m_patientIdMutex);
        m_currentPatientId = -1; // هیچ بیمار فعالی نداریم
    }

    // پاک کردن داده‌های موقت
    clearTemporaryData();

    qDebug() << "Patient discharged at:" << currentTime.toString("yyyy-MM-dd hh:mm:ss");
    qDebug() << "Data collection stopped until new patient is registered.";
}
void DB::updatePatientDischargeStatus(const RepPatientSetting &value, int dischargeStatus, qint64 patientIdToUse, const QDateTime &dischargeTime)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (!db.isOpen()) {
        qWarning() << "Database is not open for discharge update!";
        return;
    }

    // تعیین ID بیمار برای به‌روزرسانی
    qint64 targetPatientId = patientIdToUse;

    // اگر patientIdToUse مشخص نشده، سعی کن از value.id() استفاده کنی
    if (targetPatientId <= 0) {
        targetPatientId = value.id();
    }

    // اگر هنوز ID معتبر نداریم، سعی کن از patientNo پیدا کنی
    if (targetPatientId <= 0) {
        targetPatientId = getPatientIdFromValue(value);
    }

    if (targetPatientId <= 0) {
        qWarning() << "Cannot determine patient ID for discharge update";
        return;
    }

    // اگر زمان discharge مشخص نشده، از زمان فعلی استفاده کن
    QDateTime finalDischargeTime = dischargeTime.isValid() ? dischargeTime : QDateTime::currentDateTime();

    qDebug() << "Updating discharge status for patient ID:" << targetPatientId;
    qDebug() << "Discharge time:" << finalDischargeTime.toString("yyyy-MM-dd hh:mm:ss");

    QSqlQuery updateQuery(db);
    QString updateSql =
            "UPDATE `patientsetting` SET "
            "bedNo = ?, roomNo = ?, patientNo = ?, gender = ?, category = ?, "
            "dOB = ?, firstName = ?, lastName = ?, height = ?, weight = ?, "
            "bloodType = ?, status = ?, timeDischarge = ?, timestamp = CURRENT_TIMESTAMP "
            "WHERE id = ?";

    updateQuery.prepare(updateSql);
    updateQuery.addBindValue(value.bedNo());
    updateQuery.addBindValue(value.roomNo());
    updateQuery.addBindValue(value.patientNo());
    updateQuery.addBindValue(value.gender());
    updateQuery.addBindValue(value.category());
    updateQuery.addBindValue(value.dOB());
    updateQuery.addBindValue(value.firstName());
    updateQuery.addBindValue(value.lastName());
    updateQuery.addBindValue(value.height());
    updateQuery.addBindValue(value.weight());
    updateQuery.addBindValue(value.bloodType());
    updateQuery.addBindValue(dischargeStatus);
    // Changed: Use QDateTime directly and convert to string
    updateQuery.addBindValue(finalDischargeTime.toString("yyyy-MM-dd hh:mm:ss"));
    updateQuery.addBindValue(targetPatientId);

    if (updateQuery.exec()) {
        int rowsAffected = updateQuery.numRowsAffected();
        if (rowsAffected > 0) {
            qDebug() << "Patient discharge status updated successfully - ID:" << targetPatientId
                     << "status:" << dischargeStatus << "rows affected:" << rowsAffected;
            qDebug() << "Discharge timestamp updated to:" << finalDischargeTime.toString("yyyy-MM-dd hh:mm:ss");

            RepPatientSetting updatedData = value;
            updatedData.setId(m_currentPatientId);
            updatedData.setTimeDischarge (finalDischargeTime);
            emit sendOutPatientSetting(updatedData);

        } else {
            qWarning() << "No rows were affected in discharge update for patient ID:" << targetPatientId;
        }
    } else {
        qWarning() << "Failed to update patient discharge:" << updateQuery.lastError().text();
        qDebug() << "SQL was:" << updateQuery.lastQuery();
    }
}

qint64 DB::getPatientIdFromValue(const RepPatientSetting &value)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();

    // اگر value حاوی ID باشد، از آن استفاده کن
    if (value.id() > 0) {
        return value.id();
    }

    // در غیر این صورت، سعی کن از patientNo پیدا کنی
    if (!value.patientNo().isEmpty()) {
        QSqlQuery findQuery(db);
        findQuery.prepare("SELECT id FROM `patientsetting` WHERE patientNo = ? ORDER BY timestamp DESC LIMIT 1");
        findQuery.addBindValue(value.patientNo());

        if (findQuery.exec() && findQuery.next()) {
            return findQuery.value(0).toLongLong();
        }
    }

    // اگر patientNo هم خالی بود، آخرین بیمار را پیدا کن
    QSqlQuery lastQuery(db);
    if (lastQuery.exec("SELECT id FROM `patientsetting` ORDER BY timestamp DESC LIMIT 1")) {
        if (lastQuery.next()) {
            qDebug() << "Using last patient ID as fallback";
            return lastQuery.value(0).toLongLong();
        }
    }

    qWarning() << "Could not determine patient ID from value";
    return -1; // پیدا نشد
}
void DB::clearTemporaryData()
{
    // پاک کردن همه داده‌های موقت که منتظر ذخیره هستند
    _patientSettingUpdated = false;
    _ttrendUpdated = false;

    qDebug() << "Temporary data cleared";
}

QString DB::alarmConditionName(int condition)
{
    // the name exactly as written in enum EnumALARM::ALARM_CONDITIONS
    const QMetaEnum me = QMetaEnum::fromType<EnumALARM::ALARM_CONDITIONS>();
    const char *key = me.valueToKey(condition);
    return key ? QString::fromLatin1(key) : QStringLiteral("UNKNOWN_%1").arg(condition);
}

void DB::onRawAlarmTriggered(int almCdtn)
{
    qint64 patientId;
    {
        QMutexLocker locker(&m_patientIdMutex);
        patientId = m_currentPatientId;
    }
    if (patientId <= 0)
        return;     // no active patient: nothing is stored (same rule as ttrend)

    auto alarm = std::make_shared<PendingRawAlarm>();
    alarm->condition   = almCdtn;
    alarm->alarmName   = alarmConditionName(almCdtn);
    alarm->patientId   = patientId;
    alarm->triggerTime = QDateTime::currentMSecsSinceEpoch();
    alarm->before      = ecgRawBuffer.snapshot();   // up to RAW_ALARM_BEFORE_SEC seconds before the alarm

    QTimer::singleShot(RAW_ALARM_AFTER_MS, this, [this, alarm]()
    {
        finalizeRawAlarm(alarm);
    });
}

void DB::finalizeRawAlarm(std::shared_ptr<PendingRawAlarm> alarm)
{
    // the buffer holds the last RAW_ALARM_BEFORE_SEC seconds, so now it covers the post-alarm part too;
    // combineSnapshots() drops the overlap with 'before'
    const auto after = ecgRawBuffer.snapshot();
    const auto full  = combineSnapshots(alarm->before, after);

    QVector<ECG_RAWDATA_TYPE> samples;
    {
        int total = 0;
        for (const auto &pkt : full)
            total += pkt.data.size();
        samples.reserve(total);
        for (const auto &pkt : full)
            samples += pkt.data;
    }

    if (samples.isEmpty()) {
        qWarning() << "[ALARM][RAW] No raw ECG data available for alarm" << alarm->alarmName << "- row skipped";
        return;
    }

    const QString timestamp = QDateTime::fromMSecsSinceEpoch(alarm->triggerTime)
            .toString("yyyy-MM-dd hh:mm:ss");

    if (insertAlarmRawEcgData(alarm->patientId, timestamp, alarm->alarmName, samples))
        qDebug() << "[ALARM][RAW] Raw ECG saved:" << alarm->alarmName << timestamp << samples.size() << "samples";
}

bool DB::insertAlarmRawEcgData(qint64 patientId, const QString &timestamp, const QString &alarmName,
                               const QVector<ECG_RAWDATA_TYPE> &rawData)
{
    QSqlDatabase db = DatabaseManager::instance().getWriteConnection();
    if (!db.isValid() || !db.isOpen()) {
        qWarning() << "[DB] Cannot get write connection for alarm raw ECG";
        return false;
    }

    QByteArray serialized;
    {
        QDataStream stream(&serialized, QIODevice::WriteOnly);
        stream << rawData;
    }

    QSqlQuery query(db);
    query.prepare(DatabaseManager::instance().getPreparedStatement("alarmrawecg"));
    query.addBindValue(timestamp);
    query.addBindValue(patientId);
    query.addBindValue(alarmName);
    query.addBindValue(qCompress(serialized));

    if (!query.exec()) {
        qWarning() << "AlarmRawEcg insert failed:" << query.lastError().text();
        return false;
    }
    return true;
}

void DB::onAlarmTriggered(int almCdtn, QString almMsg)
{
    qint64 triggerTime = QDateTime::currentMSecsSinceEpoch();
    qint64 endTime = triggerTime + 16000;

    auto event = std::make_shared<PendingEvent>();
    event->triggerTime = triggerTime;
    event->endTime = endTime;

    event->trigCondition = almCdtn;
    event->trigMessage   = almMsg;

    event->ecgBefore  = ecgBuffer.snapshot();
    event->respBefore = respBuffer.snapshot();
    event->gasBefore  = gasBuffer.snapshot();
    event->spo2Before = spo2Buffer.snapshot();
    event->ibp1Before = ibp1Buffer.snapshot();

    {
        QMutexLocker locker(&m_pendingMutex);
        m_pendingEvents.append(event);
    }

    //    qDebug() << QString ("[ALARM] Trigger detected with condition: %1. Captured 16s before data.").arg(event->trigCondition);

    QTimer::singleShot(16000, this, [this, event]()
    {
        finalizeTriggeredEvent(event);
    });
}

void DB::finalizeTriggeredEvent(std::shared_ptr<PendingEvent> event)
{

    event->ecgAfter  = ecgBuffer.snapshot();
    event->respAfter = respBuffer.snapshot();
    event->gasAfter  = gasBuffer.snapshot();
    event->spo2After = spo2Buffer.snapshot();
    event->ibp1After = ibp1Buffer.snapshot();




    // preparing data for DB
    auto ecgFull  = combineSnapshots(event->ecgBefore,  event->ecgAfter);
    auto spo2Full = combineSnapshots(event->spo2Before, event->spo2After);
    auto respFull = combineSnapshots(event->respBefore, event->respAfter);
    auto gasFull  = combineSnapshots(event->gasBefore, event->gasAfter);
    auto ibp1Full = combineSnapshots(event->ibp1Before, event->ibp1After);


    //saveEventRespToFile(event);
    //saveEventEcgToFile(event);


    // تبدیل TimePacket ها به vector های ساده برای ذخیره
    QVector<QVector<ECG_DATA_TYPE>> ecgDataOnly;
    QVector<SPO2_DATA_TYPE> spo2DataOnly;
    QVector<RESP_DATA_TYPE> respDataOnly;
    QVector<Gas_DATA_TYPE> gasDataOnly;
    QVector<quint8> ibpDataOnly;


    if (!ecgFull.isEmpty()) {
        const int channels = ecgFull.first().data.size();
        ecgDataOnly.resize(channels);

        for (const auto &packet : ecgFull) {
            for (int ch = 0; ch < channels; ++ch) {
                ecgDataOnly[ch].append(packet.data[ch]);
            }
        }
    }

    // استخراج داده از SpO2 packets
    for (const auto &packet : spo2Full) {
        spo2DataOnly.append(packet.data);
    }

    // استخراج داده از Resp packets
    for (const auto &packet : respFull) {
        respDataOnly.append(packet.data);
    }

    // استخراج داده از Gas packets
    for (const auto &packet : gasFull) {
        gasDataOnly.append(packet.data);
    }

    // استخراج داده از IBP packets
    for (const auto &packet : ibp1Full) {
        ibpDataOnly.append(packet.data);
    }

    // ایجاد RepTrendEventSignal object
    RepTrendEventSignal eventData;
    eventData.setPId(m_currentPatientId);
    eventData.setTimestamp(event->triggerTime);
    eventData.setEcgData(ecgDataOnly);
    eventData.setSignalData(spo2DataOnly);
    eventData.setRespData(respDataOnly);
    eventData.setGasData(gasDataOnly);
    eventData.setIbpData(ibpDataOnly);
    eventData.setMainSignal (findMainSignal(event->trigCondition));
    eventData.setAlarmMsg (event->trigMessage);

    // ذخیره در دیتابیس
    QString timestampStr = QDateTime::fromMSecsSinceEpoch(event->triggerTime)
            .toString("yyyy-MM-dd hh:mm:ss");

    if (insertTrendEventSignalData(eventData, timestampStr)) {
        qDebug() << QString("[ALARM] Event data saved to database. Condition: %1, Duration: 32s")
                    .arg(event->trigCondition);

        qDebug() << "i: "<<eventData.ecgData ().size () << "j:"<<eventData.ecgData ().at (0).size ();
    } else {
        qWarning() << "[ALARM] Failed to save event data to database";
    }


    {
        QMutexLocker locker(&m_pendingMutex);
        m_pendingEvents.removeOne(event);
    }
}

void DB::saveEventRespToFile(const std::shared_ptr<PendingEvent>& event)
{
    // notice the name...
    QString dirPath = QDir::homePath() + "/alarm_events";
    QDir().mkpath(dirPath);

    QString filename = QString("%1/event_%2_spo2.txt")
            .arg(dirPath)
            .arg(event->triggerTime);

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "[ALARM] Cannot open file for writing:" << filename;
        return;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");

    // 🟩 بخش هدر
    out << "==============================\n";
    out << "[spo2 EVENT]\n";
    out << "Trigger condition: " << event->trigCondition << "\n";
    out << "Trigger time (ms): " << event->triggerTime << "\n";
    out << "End time (ms): " << event->endTime << "\n";
    out << "==============================\n\n";

    // 🟩 داده‌ها (هر عدد در یک خط)
    auto spo2full = combineSnapshots(event->spo2Before, event->spo2After);

    for (const auto &packet : spo2full)
    {
        const auto &data = packet.data; // QVector<RESP_DATA_TYPE>
        for (int i = 0; i < data.size(); ++i)
        {
            out << /*packet.timestamp << " " <<*/ data[i] << "\n";
        }
    }

    file.close();
    qDebug() << "[ALARM] spo2 data (TXT) saved to" << filename;
}

int DB::findMainSignal(int alarmCondition)
{
    if (
            (alarmCondition >= EnumALARM::ECG_PHYS_ASYSTOLE      && alarmCondition <= EnumALARM::ECG_ECG_END) ||
            (alarmCondition >= EnumALARM::ARR_PHYS_ASYSTOLE      && alarmCondition <= EnumALARM::ARR_END)     ||
            (alarmCondition >= EnumALARM::ST_PHYS_I_HIGH      && alarmCondition <= EnumALARM::ST_END)
            )
    {qDebug () << "event category: ecg";   return EnumDB::EVENT_SIGNAL_CATEGORY_ECG;  }
    if (alarmCondition >= EnumALARM::RESP_PHYS_RATE_HIGH    && alarmCondition <= EnumALARM::RESP_END)       {qDebug () << "event category: resp" ; return EnumDB::EVENT_SIGNAL_CATEGORY_RESP; }
    if (alarmCondition >= EnumALARM::MASIMO_PHYS_ASYSTOLE   && alarmCondition <= EnumALARM:: MASIMO_END)    {qDebug () << "event category: spo2" ; return EnumDB::EVENT_SIGNAL_CATEGORY_SPO2; }
    if (alarmCondition >= EnumALARM::GAS_PHYS_AWRR_HIGH     && alarmCondition <= EnumALARM::GAS_END)        {qDebug () << "event category: gas";   return EnumDB::EVENT_SIGNAL_CATEGORY_GAS;  }
    if (alarmCondition >= EnumALARM::IBP1_PHYS_SYS_HIGH  && alarmCondition <= EnumALARM::IBP1_END)       {qDebug () << "event category: ibp1" ; return EnumDB::EVENT_SIGNAL_CATEGORY_IBP1; }
    return -1;
}

void DB::saveEventEcgToFile(const std::shared_ptr<PendingEvent>& event)
{
    QString dirPath = QDir::homePath() + "/alarm_events";
    QDir().mkpath(dirPath);

    QString filename = QString("%1/event_%2_ecgII.txt")
            .arg(dirPath)
            .arg(event->triggerTime);

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "[ALARM][ECG] Cannot open file for writing:" << filename;
        return;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");

    // هدر
    out << "==============================\n";
    out << "[ECG EVENT - II]\n";
    out << "Trigger condition: " << event->trigCondition << "\n";
    out << "Trigger time (ms): " << event->triggerTime << "\n";
    out << "End time (ms): " << event->endTime << "\n";
    out << "==============================\n\n";

    // ترکیب داده‌ها (قبل + بعد)
    auto ecgFull = combineSnapshots(event->ecgBefore, event->ecgAfter);

    // ذخیره فقط کانال 1
    const int channel = 1; // ECG_LEAD_II

    for (const auto &packet : ecgFull)
    {
        const auto &samples = packet.data; // QVector<QVector<int>>


        for (int i = 0; i < samples.size(); ++i)
        {
            if (i == channel) // NOTE: doesn't work. change it to column-major
            {
                const auto& EcgChannel = samples[i];
                for (const auto& sigData : EcgChannel)
                {
                    out << sigData << "\n";
                }
            }
        }
    }

    file.close();
    qDebug() << "[ALARM] ECG II data saved to" << filename;
}

void DB::dumpEcgInputToFile()
{
    auto snap = ecgBuffer.snapshot();  // vector<TimePacket<T>>

    QString dirPath = QDir::homePath() + "/debug_ecg";
    QDir().mkpath(dirPath);

    QString filename = dirPath + "/ecg_dump_DB_new_" +
            QString::number(QDateTime::currentMSecsSinceEpoch()) + ".txt";

    QFile f(filename);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "cannot write ecg dump file";
        return;
    }

    QTextStream out(&f);

    out << "=== ECG RAW DUMP (quint8) ===\n";
    out << "Total packets: " << snap.size() << "\n";
    out << "Format: Only channel #1 of each sample\n\n\n\n\n";

    // 2. استخراج و نوشتن داده‌ها
    for (const auto& packet : snap)
    {
        const auto& samples = packet.data;   // QVector<QVector<quint8>>

        for (int i = 0; i < samples.size(); ++i) // NOTE: doesn't work. change it to column-major
        {
            if (i == 1) // ECG_LEAD_II
            {
                const auto& EcgChannel = samples[i];
                for (const auto& sigData : EcgChannel)
                {
                    out << sigData << "\n";
                }
            }
        }
    }

    f.close();
    qDebug() << "[DEBUG] ECG dump saved to " << filename;
}

QVector<QVector<ECG_DATA_TYPE>> DB::toChannelMajor(const QVector<QVector<ECG_DATA_TYPE>>& in)
{
    if (in.isEmpty())
        return {};

    const int sampleCount  = in.size();
    const int channelCount = in[0].size();

    QVector<QVector<ECG_DATA_TYPE>> out(channelCount);
    for (int ch = 0; ch < channelCount; ++ch)
        out[ch].reserve(sampleCount);

    for (int s = 0; s < sampleCount; ++s)
        for (int ch = 0; ch < channelCount; ++ch)
            out[ch].append(in[s][ch]);

    return out;
}
