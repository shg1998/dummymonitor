#include "disclosurereader.h"
#include "databasemanager.h"

DisclosureReader::DisclosureReader(QObject *parent)
    : QObject(parent)
{
    qDebug() << "[DisclosureReader] Initialized";
}

DisclosureReader::~DisclosureReader()
{
    qDebug() << "[DisclosureReader] Destroyed";
}

QList<RepDisclosure> DisclosureReader::fetchDisclosureWindow(const QDateTime &centerTime,
                                                             qint64 patientId,
                                                             int minutesBefore,
                                                             int minutesAfter)
{
    QDateTime startTime = centerTime.addSecs(-minutesBefore * 60);
    QDateTime endTime = centerTime.addSecs(minutesAfter * 60);

    qDebug() << "[DisclosureReader] Fetching window: center=" << centerTime
             << "start=" << startTime << "end=" << endTime;

    return fetchDisclosureData(startTime, endTime, patientId);
}

QList<RepDisclosure> DisclosureReader::fetchDisclosureData(const QDateTime &startTime,
                                                           const QDateTime &endTime,
                                                           qint64 patientId)
{
    QList<RepDisclosure> result;
    QSqlDatabase db = DatabaseManager::instance().getReadConnection();

    if (!db.isOpen()) {
        emit errorOccurred("Database is not open");
        qWarning() << "[DisclosureReader] Database is not open";
        return result;
    }

    QSqlQuery query(db);

    QString sql = "SELECT id, timestamp, ecgData "
                  "FROM `disclosure` "
                  "WHERE pId = :patientId AND timestamp BETWEEN :startTime AND :endTime "
                  "ORDER BY timestamp ASC";

    query.prepare(sql);
    query.bindValue(":patientId", patientId);
    query.bindValue(":startTime", startTime.toString("yyyy-MM-dd hh:mm:ss"));
    query.bindValue(":endTime", endTime.toString("yyyy-MM-dd hh:mm:ss"));

    if (!query.exec()) {
        QString error = query.lastError().text();
        emit errorOccurred(error);
        qWarning() << "[DisclosureReader] Query failed:" << error;
        return result;
    }

    // result = convertToQmlFormat(query);
    while (query.next()) {
        RepDisclosure signal = createFromQuery(query, parent());
        result.append(signal);
    }

    qDebug() << "[DisclosureReader] Fetched" << result.size() << "records (1-second each) for patient"
             << patientId << "between" << startTime << "and" << endTime;

    // Aggregate 60 records (60 seconds) into 1-minute records
    // result = aggregateRecordsToMinutes(result);

    qDebug() << "[DisclosureReader] After aggregation:" << result.size() << "minute records";

    return result;
}

RepDisclosure DisclosureReader::createFromQuery(const QSqlQuery &query, QObject *parent)
{
    Q_UNUSED(parent);
    RepDisclosure signal;

    // Set basic fields
    signal.setTimestamp(query.value("timestamp").toDateTime().toMSecsSinceEpoch());
    signal.setPId(query.value("pId").toLongLong());



    // Deserialize and set data fields
    QByteArray ecgData = query.value("ecgData").toByteArray();
    if (!ecgData.isEmpty()) {
        signal.setEcgData(deserializeDataStatic(ecgData));
    }

    QByteArray gasData = query.value("gasData").toByteArray();
    if (!gasData.isEmpty()) {
        // signal.setGasData(deserializeSingleDataStatic(gasData));
    }

    QByteArray ibpData = query.value("ibpData").toByteArray();
    if (!ibpData.isEmpty()) {
        // signal.setIbpData(deserializeSingleDataStatic(ibpData));
    }

    QByteArray respData = query.value("respData").toByteArray();
    if (!respData.isEmpty()) {
        //  signal.setRespData(deserializeSingleDataStatic(respData));
    }

    QByteArray signalData = query.value("signalData").toByteArray();
    if (!signalData.isEmpty()) {
        // signal.setSignalData(deserializeSingleDataStatic(signalData));
    }

    return signal;
}
// Static deserialization helper method
QVector<QVector<quint8>> DisclosureReader::deserializeDataStatic(const QByteArray &compressedData)
{
    QVector<QVector<quint8>> result;

    if (compressedData.isEmpty()) {
        return result;
    }

    // Uncompress the data
    QByteArray uncompressedData = qUncompress(compressedData);

    if (uncompressedData.isEmpty()) {
        qWarning() << "Failed to uncompress data";
        return result;
    }

    // Deserialize
    QDataStream stream(uncompressedData);
    stream >> result;

    return result;
}

QVariantList DisclosureReader::aggregateSecondsToMinutes(const QVariantList &rawRecords,
                                                         int secondsPerGroup)
{
    if (rawRecords.isEmpty()) {
            qDebug() << "[DisclosureReader] No records to aggregate";
            return QVariantList();
        }

        qDebug() << "[DisclosureReader] Aggregating with" << secondsPerGroup << "seconds per group";

        QVariantList aggregatedRecords;
        QMap<qint64, QList<QVariantMap>> groupedByTimeWindow;

        // گروه‌بندی رکوردها بر اساس تعداد ثانیه مشخص شده
        for (const QVariant &record : rawRecords) {
            QVariantMap recordMap = record.toMap();
            QDateTime timestamp = recordMap["timestamp"].toDateTime();

            // ✅ محاسبه زمان شروع گروه (round down به نزدیک‌ترین مضرب secondsPerGroup)
            qint64 totalSeconds = timestamp.toSecsSinceEpoch();
            qint64 groupStartSeconds = (totalSeconds / secondsPerGroup) * secondsPerGroup;

            QDateTime groupTimestamp = QDateTime::fromSecsSinceEpoch(groupStartSeconds);
            qint64 groupKey = groupTimestamp.toMSecsSinceEpoch();

            groupedByTimeWindow[groupKey].append(recordMap);
        }

        qDebug() << "[DisclosureReader] Grouped into" << groupedByTimeWindow.size() << "groups";

        // ترکیب رکوردهای هر گروه
        for (auto it = groupedByTimeWindow.begin(); it != groupedByTimeWindow.end(); ++it) {
            QDateTime groupTimestamp = QDateTime::fromMSecsSinceEpoch(it.key());
            QList<QVariantMap> recordsInGroup = it.value();

            // مرتب‌سازی بر اساس timestamp
            std::sort(recordsInGroup.begin(), recordsInGroup.end(),
                     [](const QVariantMap &a, const QVariantMap &b) {
                return a["timestamp"].toDateTime() < b["timestamp"].toDateTime();
            });

            QVariantMap aggregatedRecord;
            aggregatedRecord["timestamp"] = groupTimestamp;

            // ✅ ترکیب ECG samples
            QVariantList combinedEcgSamples;
            int totalSamples = 0;

            for (const QVariantMap &recordMap : recordsInGroup) {
                QVariantList ecgSamples = recordMap["ecgSamples"].toList();

                for (const QVariant &sample : ecgSamples) {
                    combinedEcgSamples.append(sample);
                    totalSamples++;
                }
            }

            aggregatedRecord["ecgSamples"] = combinedEcgSamples;
            aggregatedRecord["recordCount"] = recordsInGroup.size();
            aggregatedRecord["sampleCount"] = totalSamples;

            // ⚠️ هشدار اگر گروه ناقص باشد
            if (recordsInGroup.size() < secondsPerGroup) {
                qWarning() << "[DisclosureReader] Incomplete group at" << groupTimestamp
                           << "- expected:" << secondsPerGroup
                           << "- got:" << recordsInGroup.size() << "seconds,"
                           << totalSamples << "samples";
            }

            aggregatedRecords.append(aggregatedRecord);
        }

        // مرتب‌سازی نهایی
        std::sort(aggregatedRecords.begin(), aggregatedRecords.end(),
                 [](const QVariant &a, const QVariant &b) {
            return a.toMap()["timestamp"].toDateTime() < b.toMap()["timestamp"].toDateTime();
        });

        qDebug() << "[DisclosureReader] Final result:" << aggregatedRecords.size()
                 << "aggregated records (" << secondsPerGroup << "s each)";

        // Debug: نمایش اطلاعات اولین گروه
        if (!aggregatedRecords.isEmpty()) {
            QVariantMap firstGroup = aggregatedRecords.first().toMap();
            qDebug() << "[DisclosureReader] First group:";
            qDebug() << "  Timestamp:" << firstGroup["timestamp"].toDateTime();
            qDebug() << "  Seconds:" << firstGroup["recordCount"].toInt();
            qDebug() << "  Total samples:" << firstGroup["sampleCount"].toInt();

            QVariantList samples = firstGroup["ecgSamples"].toList();
            if (samples.size() >= 5) {
                qDebug() << "  First 5 samples:"
                         << samples[0].toInt()
                         << samples[1].toInt()
                         << samples[2].toInt()
                         << samples[3].toInt()
                         << samples[4].toInt();
            }
        }

        return aggregatedRecords;
}

void DisclosureReader::updatePatientTimeBounds()
{
    if (m_currentPatientId < 0) return;
    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    QSqlQuery query(database);
    QString sql = "SELECT MIN(timestamp), MAX(timestamp) FROM med_device.disclosure WHERE pId = ?";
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
void DisclosureReader::getDbComData(RepDBCom value)
{
    if (m_currentPatientId < 0) {
        qDebug() << "[DisclosureReader] No active patient";
        return;
    }

    if (value.target() == EnumDB::DBCOMTARGET_Disclosure_OPEN) {
        QDateTime currentTime = value.currentTime();

        m_selectedEcgLead = value.selectedEcgLead();

        if (!currentTime.isValid()) {
            currentTime = QDateTime::currentDateTime();
            qWarning() << "[DisclosureReader] Invalid currentTime, using system time";
        }

        qDebug() << "[DisclosureReader] Request for currentTime:" << currentTime;

        updatePatientTimeBounds();

        QList<RepDisclosure> windowData = fetchDisclosureWindow(
                    currentTime,
                    m_currentPatientId,
                    BUFFER_BEFORE,
                    BUFFER_AFTER
                    );

        QVariantList variantList;
        //int cntr = 0;
        int factor = 16;
        for (const auto &item : windowData)
        {


            QVariantMap eventMap;

            eventMap["timestamp"]  = item.timestamp ();
            eventMap["ecgSamples"]  = QVariantList();

            auto convert1D = [](const auto &vec)->QVariantList {
                QVariantList out;
                for (const auto &val : vec) out << QVariant::fromValue(val);
                return out;
            };

            auto ecgCh = item.ecgData().at(1);
//            saveSignalToFile(ecgCh, QString ("raw%1_factor%2").arg (cntr+200).arg (factor));
            auto ds = downsamplePick(ecgCh, factor);
//            saveSignalToFile(ds, QString ("downsampled%1_factor%2").arg (cntr+200).arg (factor)); cntr++;

            eventMap["ecgSamples"] = convert1D(ds);



            variantList.append(eventMap);

        }





        RepDBCom sendToUi;
        sendToUi.setTarget(EnumDB::DBCOMTARGET_Disclosure_NOACTION);
        sendToUi.setTimestamp(QDateTime::currentMSecsSinceEpoch());
        sendToUi.setCurrentTime(currentTime);
        sendToUi.setStartPacket(currentTime.addSecs(-BUFFER_BEFORE * 60));
        sendToUi.setEndPacket(currentTime.addSecs(BUFFER_AFTER * 60));
        sendToUi.setModel(variantList);
        sendToUi.setStartTimeLine(m_patientFirstDataTime);
        sendToUi.setEndTimeLine(m_patientLastDataTime);



        emit sendOutDBComData(sendToUi);
    }
}

void DisclosureReader::getPatientSettingData(RepPatientSetting value)
{
    qint64 newPatientId = value.id();
    if (m_currentPatientId != newPatientId) {
        m_currentPatientId = newPatientId;
        qDebug() << "[DisclosureReader] Patient changed to ID:" << m_currentPatientId;
    }
}

QVariantList DisclosureReader::convertToQmlFormat(const QSqlQuery &query)
{
    QVariantList result;
    QSqlQuery mutableQuery = query;

    // int recordIndex = 0;
    while (mutableQuery.next()) {
        QVariantMap record;

        QDateTime timestamp = mutableQuery.value("timestamp").toDateTime();
        record["timestamp"] = timestamp;
        record["id"] = mutableQuery.value("id").toLongLong();

        QByteArray ecgCompressed = mutableQuery.value("ecgData").toByteArray();
        qDebug()<<"ecgCompressed: "<<ecgCompressed.length ();
        if (!ecgCompressed.isEmpty()) {
            QVector<qint8> ecgData = deserializeEcgData(ecgCompressed, m_selectedEcgLead);
            qDebug()<<"ecgData: "<<ecgData.length ();
            QVariantList ecgList;
            ecgList.reserve(ecgData.size());
            for (qint8 value : ecgData) {
                ecgList.append(value);
            }
            record["ecgSamples"] = ecgList;
            record["ecgLeadIndex"] = m_selectedEcgLead;


        } else {
            record["ecgSamples"] = QVariantList();
        }

        result.append(record);
    }

    qDebug() << "[DisclosureReader] Total records converted:" << result.size();

    return result;
}


// Deserialize functions
QVector<qint8> DisclosureReader::deserializeEcgData(const QByteArray &compressed, int leadIndex)
{
    if (compressed.isEmpty()) {
        qWarning() << "[DisclosureReader] Empty compressed data!";
        return QVector<qint8>();
    }

    QByteArray decompressed = qUncompress(compressed);
    if (decompressed.isEmpty()) {
        qWarning() << "[DisclosureReader] Failed to decompress ECG data";
        return QVector<qint8>();
    }

    QDataStream stream(decompressed);
    QVector<QVector<qint8>> fullData;
    qDebug() << "Raw decompressed hex: " << decompressed.toHex();
    stream >> fullData;

    // ✅ Debug اضافه کنید
    qDebug() << "=== ECG Deserialize Debug ===";
    qDebug() << "Compressed size:" << compressed.size();
    qDebug() << "Decompressed size:" << decompressed.size();
    qDebug() << "Total leads:" << fullData.size();

    for (int i = 0; i < fullData.size(); i++) {
        qDebug() << "Lead" << i << "has" << fullData[i].size() << "samples";
        if (!fullData[i].isEmpty()) {
            qDebug() << "First 5 samples:"
                     << fullData[i].value(0)
                     << fullData[i].value(1)
                     << fullData[i].value(2);
        }
    }

    if (leadIndex < 0 || leadIndex >= fullData.size()) {
        qWarning() << "Invalid lead index:" << leadIndex
                   << "Available leads:" << fullData.size();
        return fullData.isEmpty() ? QVector<qint8>() : fullData.first();
    }

    return fullData[leadIndex];
}

QVector<QVector<qint8>> DisclosureReader::deserializeAllEcgLeads(const QByteArray &compressed)
{
    if (compressed.isEmpty()) {
        return QVector<QVector<qint8>>();
    }

    QByteArray decompressed = qUncompress(compressed);
    if (decompressed.isEmpty()) {
        qWarning() << "[DisclosureReader] Failed to decompress ECG data";
        return QVector<QVector<qint8>>();
    }

    QDataStream stream(decompressed);
    QVector<QVector<qint8>> fullData;
    stream >> fullData;

    qDebug() << "[DisclosureReader] Deserialized" << fullData.size() << "ECG leads";

    return fullData;
}

QVector<quint8> DisclosureReader::deserializeSpo2Data(const QByteArray &compressed)
{
    if (compressed.isEmpty()) {
        return QVector<quint8>();
    }

    QByteArray decompressed = qUncompress(compressed);
    if (decompressed.isEmpty()) {
        qWarning() << "[DisclosureReader] Failed to decompress SpO2 data";
        return QVector<quint8>();
    }

    QDataStream stream(decompressed);
    QVector<quint8> data;
    stream >> data;

    return data;
}

QVector<qint16> DisclosureReader::deserializeRespData(const QByteArray &compressed)
{
    if (compressed.isEmpty()) {
        return QVector<qint16>();
    }

    QByteArray decompressed = qUncompress(compressed);
    if (decompressed.isEmpty()) {
        qWarning() << "[DisclosureReader] Failed to decompress Resp data";
        return QVector<qint16>();
    }

    QDataStream stream(decompressed);
    QVector<qint16> data;
    stream >> data;

    return data;
}

QVector<quint8> DisclosureReader::deserializeIbpData(const QByteArray &compressed)
{
    if (compressed.isEmpty()) {
        return QVector<quint8>();
    }

    QByteArray decompressed = qUncompress(compressed);
    if (decompressed.isEmpty()) {
        qWarning() << "[DisclosureReader] Failed to decompress IBP data";
        return QVector<quint8>();
    }

    QDataStream stream(decompressed);
    QVector<quint8> data;
    stream >> data;

    return data;
}

QVector<qint16> DisclosureReader::deserializeGasData(const QByteArray &compressed)
{
    if (compressed.isEmpty()) {
        return QVector<qint16>();
    }

    QByteArray decompressed = qUncompress(compressed);
    if (decompressed.isEmpty()) {
        qWarning() << "[DisclosureReader] Failed to decompress Gas data";
        return QVector<qint16>();
    }

    QDataStream stream(decompressed);
    QVector<qint16> data;
    stream >> data;

    return data;
}

void DisclosureReader::saveSignalToFile(QVector<quint8> input, QString type)
{
    QString dirPath = QDir::homePath() + "/ECG_signal";
    QDir().mkpath(dirPath);

    QString filename = QString("%1/" + type + "_ECG.txt")
            .arg(dirPath);

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "[downsample] Cannot open file for writing:" << filename;
        return;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");


    for (const auto &data : input)
    {

            out << data << "\n";

    }

    file.close();
    qDebug() << "[downsample] ecg "<< type << "data (TXT) saved to" << filename;
}
