#include "trendeventsignal.h"
#include "databasemanager.h"

TrendEventSignal::TrendEventSignal(QObject *parent)
    : QObject(parent),
      m_currentPatientId(-1)
{
    //    m_database = DatabaseManager::instance().getReadConnection();

    //    if (!m_database.isValid() || !m_database.isOpen()) {
    //        qWarning() << "Database connection not available in GraphicalTrends";
    //        return;
    //    }


}

TrendEventSignal::~TrendEventSignal()
{

}

QList<RepTrendEventSignal> TrendEventSignal::fetchByPId(qint64 pId, QObject *parent)
{
    QList<RepTrendEventSignal> results;

    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    if (!database.isValid() || !database.isOpen()) {
        qWarning() << "Database connection not available in fetchByPId";
        return results;
    }

    QSqlQuery query(database);
    query.prepare("SELECT * FROM med_device.trendeventsignal WHERE pId = :pId ORDER BY timestamp DESC");
    query.bindValue(":pId", pId);

    if (!query.exec()) {
        qWarning() << "Error fetching TrendEventSignal by pId:" << query.lastError().text();
        return results;
    }

    while (query.next()) {
        RepTrendEventSignal signal = createFromQuery(query, parent);
        results.append(signal);
    }

    return results;
}

QList<RepTrendEventSignal> TrendEventSignal::fetchByPIdAndDateRange(qint64 pId,
                                                                    const QDateTime &startDate,
                                                                    const QDateTime &endDate,
                                                                    QObject *parent)
{
    QList<RepTrendEventSignal> results;

    QSqlDatabase database = DatabaseManager::instance().getReadConnection();
    if (!database.isValid() || !database.isOpen()) {
        qWarning() << "Database connection not available in fetchByPIdAndDateRange";
        return results;
    }

    QSqlQuery query(database);
    query.prepare("SELECT id, timestamp, ecgData, gasData, ibpData, pId, respData, signalData "
                  "FROM trendeventsignal "
                  "WHERE pId = :pId AND timestamp BETWEEN :startDate AND :endDate "
                  "ORDER BY timestamp DESC");
    query.bindValue(":pId", pId);
    query.bindValue(":startDate", startDate);
    query.bindValue(":endDate", endDate);

    if (!query.exec()) {
        qWarning() << "Error fetching TrendEventSignal by pId and date range:" << query.lastError().text();
        return results;
    }

    while (query.next()) {
        RepTrendEventSignal signal = createFromQuery(query, parent);
        results.append(signal);
    }

    return results;
}

RepTrendEventSignal TrendEventSignal::createFromQuery(const QSqlQuery &query, QObject *parent)
{
    Q_UNUSED(parent);
    RepTrendEventSignal signal;

    // Set basic fields
    signal.setTimestamp(query.value("timestamp").toDateTime().toMSecsSinceEpoch());
    signal.setPId(query.value("pId").toLongLong());
    signal.setAlarmMsg(query.value("alarmMsg").toString());
    signal.setMainSignal(query.value("mainSignal").toInt ());



    // Deserialize and set data fields
    QByteArray ecgData = query.value("ecgData").toByteArray();
    if (!ecgData.isEmpty()) {
        signal.setEcgData(deserializeDataStatic(ecgData));
    }

    QByteArray gasData = query.value("gasData").toByteArray();
    if (!gasData.isEmpty()) {
        signal.setGasData(deserializeSingleDataStatic(gasData));
    }

    QByteArray ibpData = query.value("ibpData").toByteArray();
    if (!ibpData.isEmpty()) {
        signal.setIbpData(deserializeSingleDataStatic(ibpData));
    }

    QByteArray respData = query.value("respData").toByteArray();
    if (!respData.isEmpty()) {
        signal.setRespData(deserializeSingleDataStatic(respData));
    }

    QByteArray signalData = query.value("signalData").toByteArray();
    if (!signalData.isEmpty()) {
        signal.setSignalData(deserializeSingleDataStatic(signalData));
    }

    return signal;
}

// Deserialization helper method
QVector<QVector<quint8>> TrendEventSignal::deserializeData(const QByteArray &compressedData) const
{
    return deserializeDataStatic(compressedData);
}

// Static deserialization helper method
QVector<QVector<quint8>> TrendEventSignal::deserializeDataStatic(const QByteArray &compressedData)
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

// Helper method for single vector deserialization
QVector<quint8> TrendEventSignal::deserializeSingleData(const QByteArray &compressedData) const
{
    return deserializeSingleDataStatic(compressedData);
}

// Static helper method for single vector deserialization
QVector<quint8> TrendEventSignal::deserializeSingleDataStatic(const QByteArray &compressedData)
{
    QVector<quint8> result;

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

QVector<QVector<quint8>> TrendEventSignal::deserializeEcgData() const
{
    return deserializeData(m_ecgData);
}

QVector<quint8> TrendEventSignal::deserializeGasData() const
{
    return deserializeSingleData(m_gasData);
}

QVector<quint8> TrendEventSignal::deserializeIbpData() const
{
    return deserializeSingleData(m_ibpData);
}

QVector<quint8> TrendEventSignal::deserializeRespData() const
{
    return deserializeSingleData(m_respData);
}

QVector<quint8> TrendEventSignal::deserializeSignalData() const
{
    return deserializeSingleData(m_signalData);
}

void TrendEventSignal::getDbComData(RepDBCom value)
{
    if (m_currentPatientId < 0) {
        qDebug() << "No active patient";
        return;
    }

    if(value.target() == DBCOMTARGET_TrendEventSignal_OPEN){
        RepDBCom sendToUi;
        sendToUi.setTarget(DBCOMTARGET_TrendEventSignal_NOACTION);

        QList<RepTrendEventSignal> list = fetchByPId(m_currentPatientId);


        QVariantList variantList;
        for (const auto &item : list)
        {

            QVariantMap eventMap;


            // fixed fields
            eventMap["pId"]         = item.pId();
            eventMap["timestamp"]   = item.timestamp();
            eventMap["alarmMsg"]    = item.alarmMsg();
            eventMap["mainSignal"]  = item.mainSignal();

            // sig fields
            eventMap["ecgData"]     = QVariantList();
            eventMap["signalData"]  = QVariantList();
            eventMap["respData"]    = QVariantList();
            eventMap["gasData"]     = QVariantList();
            eventMap["ibpData"]     = QVariantList();






            auto convert1D = [](const auto &vec)->QVariantList {
                QVariantList out;
                for (const auto &val : vec) out << QVariant::fromValue(val);
                return out;
            };

            //analyzeEcgStructure(item);

            switch (item.mainSignal()) {
            case EVENT_SIGNAL_CATEGORY_ECG: {
                auto middle = middleSlice1D(item.ecgData().at(1), 0.60); // TODO: get selected LEAD
                auto ds = downsampleSpo2Ibp(middle, 5);
                eventMap["ecgData"] = convert1D(ds);
                break;
            }

            case EVENT_SIGNAL_CATEGORY_SPO2: {
                auto middle = middleSlice1D(item.signalData(), 0.60); // BUG the code works properly. check if it has padding when plotting.
                auto ds = downsampleSpo2Ibp(middle, 5);
                eventMap["signalData"] = convert1D(ds);
                break;
            }

            case EVENT_SIGNAL_CATEGORY_RESP: {
                auto middle = middleSlice1D(item.respData(), 0.60);
                auto ds = downsampleRespGas(middle, 15);
                eventMap["respData"] = convert1D(ds);

                break;
            }

            case EVENT_SIGNAL_CATEGORY_IBP1: {
                auto middle = middleSlice1D(item.ibpData(), 0.60);
                auto ds = downsampleSpo2Ibp(middle, 10);
                eventMap["ibpData"] = convert1D(ds);

                break;
            }

            case EVENT_SIGNAL_CATEGORY_GAS: {
                auto middle = middleSlice1D(item.gasData(), 0.60);
                auto ds = downsampleRespGas(middle, 4);
                eventMap["gasData"] = convert1D(ds);

                break;
            }

            default:
                qDebug() << "Unknown mainSignal:" << item.mainSignal();
                break;
            }

            variantList.append(eventMap);
        }

        sendToUi.setTrendEventSignal(variantList);

        emit sendOutDBComData(sendToUi);
    }
}

void TrendEventSignal::getPatientSettingData(RepPatientSetting value)
{
    qint64 newPatientId = value.id();
    if (m_currentPatientId != newPatientId) {
        m_currentPatientId = newPatientId;
    }

}

void TrendEventSignal::analyzeEcgStructure(const RepTrendEventSignal &item)
{
    const auto &ecg = item.ecgData();

    qDebug() << "========================================";
    qDebug() << "Analyzing ECG structure...";
    qDebug() << "Outer size (ecg.size()) =" << ecg.size();

    if (ecg.isEmpty()) {
        qDebug() << "ECG is EMPTY!";
        return;
    }

    // چاپ سایز هر وکتور داخلی
    for (int i = 0; i < ecg.size(); ++i) {
        qDebug() << "Inner[" << i << "] size =" << ecg[i].size();
    }

    qDebug() << "----------------------------------------";

    // احتمال 1: کانال‌ها بیرونی باشند
    bool outerLooksLikeChannels = true;
    {
        int firstSize = ecg[0].size();
        for (int i = 1; i < ecg.size(); ++i) {
            if (ecg[i].size() != firstSize &&
                qAbs((int)ecg[i].size() - (int)firstSize) > 3) // تفاوت خیلی زیاد => احتمالاً کانال نیست
            {
                outerLooksLikeChannels = false;
                break;
            }
        }
    }

    // احتمال 2: کانال‌ها داخلی باشند
    bool innerLooksLikeChannels = false;
    {
        if (ecg[0].size() > 0) {
            // بررسی اینکه آیا inner elements خودشان کانال هستند؟
            // یعنی آیا تعداد inner‌ها = تعداد نمونه‌های هر کانال
            // و outer = تعداد نمونه‌های زمانی
            // این ساختار نادر است ولی ممکن
            int possibleChannels = ecg[0].size();
            int possibleSamples = ecg.size();

            if (possibleChannels < 32 && possibleChannels > 1)
                innerLooksLikeChannels = true;
        }
    }

    // نتیجه‌گیری
    if (outerLooksLikeChannels && !innerLooksLikeChannels)
        qDebug() << "Conclusion: OUTER VECTOR = CHANNELS   (ecg[channel][sample])";
    else if (!outerLooksLikeChannels && innerLooksLikeChannels)
        qDebug() << "Conclusion: INNER VECTOR = CHANNELS   (ecg[sample][channel])";
    else
        qDebug() << "Conclusion: Structure ambiguous. Need sample values to be sure.";

    qDebug() << "========================================";
}


void TrendEventSignal::saveSignalToFile(QVector<quint8> input, QString type)
{
    QString dirPath = QDir::homePath() + "/ECG_signal";
    QDir().mkpath(dirPath);

    QString filename = QString("%1/" + type + "_ECG.txt")
            .arg(dirPath);

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file for writing:" << filename;
        return;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");


    for (const auto &data : input)
    {

            out << data << "\n";

    }

    file.close();
    qDebug() << "ecg "<< type << "data (TXT) saved to" << filename;
}


QVector<QVector<ECG_DATA_TYPE>> TrendEventSignal::transpose(const QVector<QVector<ECG_DATA_TYPE>>& in)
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

void TrendEventSignal::saveChannelToTxt(const QVector<ECG_DATA_TYPE> &signal, const QString &fName)
{
    QString dirPath = QDir::homePath() + "/ECG_signal";
    QDir().mkpath(dirPath);

    QString filename = QString("%1/" + fName)
            .arg(dirPath);
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file:" << filename;
        return;
    }

    QTextStream out(&file);
    for (auto v : signal) {
        out << v << "\n";
    }

    file.close();
    qDebug () << "raw saved";
}

void TrendEventSignal::saveVariantChannelToTxt(const QVariantList &signal,
                             const QString &fName)
{
    QString dirPath = QDir::homePath() + "/ECG_signal";
    QDir().mkpath(dirPath);

    QString filename = QString("%1/" + fName)
            .arg(dirPath);
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file:" << filename;
        return;
    }

    QTextStream out(&file);
    for (const auto &v : signal) {
        out << v.toDouble() << "\n";
    }

    file.close();
    qDebug () << "variant saved";

}
