#ifndef TRENDEVENTSIGNAL_H
#define TRENDEVENTSIGNAL_H
#include <QObject>
#include <QDateTime>
#include <QByteArray>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QList>

#include "rep_ipcGlobal_merged.h"
#include "downsample.h"
#include "enumeration/edb.h"

using namespace EnumDB;

class TrendEventSignal: public QObject
{
    Q_OBJECT
public:
    explicit TrendEventSignal(QObject *parent = nullptr);
    ~TrendEventSignal();

    // Getters
//    QDateTime getTimestamp() const { return m_timestamp; }
//    QByteArray getEcgData() const { return m_ecgData; }
//    QByteArray getGasData() const { return m_gasData; }
//    QByteArray getIbpData() const { return m_ibpData; }
//    QByteArray getRespData() const { return m_respData; }
//    QByteArray getSignalData() const { return m_signalData; }

    // Setters
//    void setId(qint64 id) { m_id = id; }
//    void setTimestamp(const QDateTime &timestamp) { m_timestamp = timestamp; }
//    void setEcgData(const QByteArray &data) { m_ecgData = data; }
//    void setGasData(const QByteArray &data) { m_gasData = data; }
//    void setIbpData(const QByteArray &data) { m_ibpData = data; }
//    void setPId(qint64 pId) { m_pId = pId; }
//    void setRespData(const QByteArray &data) { m_respData = data; }
//    void setSignalData(const QByteArray &data) { m_signalData = data; }

    // Database operations
    static QList<RepTrendEventSignal> fetchByPId(qint64 pId, QObject *parent = nullptr);
    static QList<RepTrendEventSignal> fetchByPIdAndDateRange(qint64 pId,
                                                             const QDateTime &startDate,
                                                             const QDateTime &endDate,
                                                             QObject *parent = nullptr);
    bool save();
    bool deleteRecord();

    // Deserialization methods
    QVector<QVector<quint8>> deserializeEcgData() const;
    QVector<quint8> deserializeGasData() const;
    QVector<quint8> deserializeIbpData() const;
    QVector<quint8> deserializeRespData() const;
    QVector<quint8> deserializeSignalData() const;

public slots:
    void getDbComData(RepDBCom value);
    void getPatientSettingData(RepPatientSetting value);


signals:
    void sendOutDBComData(RepDBCom data);
    void dataFetched();
    void errorOccurred(const QString &error);

private:
  //  QSqlDatabase m_database;

    qint64 m_currentPatientId;
    QDateTime m_timestamp;
    QByteArray m_ecgData;
    QByteArray m_gasData;
    QByteArray m_ibpData;
    QByteArray m_respData;
    QByteArray m_signalData;

    static RepTrendEventSignal createFromQuery(const QSqlQuery &query, QObject *parent);
    QVector<QVector<quint8>> deserializeData(const QByteArray &compressedData) const;
    QVector<quint8> deserializeSingleData(const QByteArray &compressedData) const;

    // Add these static methods
    static QVector<QVector<quint8>> deserializeDataStatic(const QByteArray &compressedData);
    static QVector<quint8> deserializeSingleDataStatic(const QByteArray &compressedData);


    void analyzeEcgStructure(const RepTrendEventSignal &item);
    void saveSignalToFile (QVector<quint8> input, QString type);
    static QVector<QVector<ECG_DATA_TYPE>> transpose(const QVector<QVector<ECG_DATA_TYPE>>& in);
    void saveChannelToTxt(const QVector<ECG_DATA_TYPE> &signal, const QString &fName);
    void saveVariantChannelToTxt(const QVariantList &signal, const QString &fName);



};


template<typename T>
QVector<T> downsampleRespGas(const QVector<T>& in, int window)
{
//    qDebug() << "input RESP len: " << in.size ();
    QVector<T> out;
    if (in.isEmpty() || window <= 0)
            return out;
    out.reserve(in.size() / window);
    for (int i = 0; i < in.size(); i += window) {
        int idx = qMin(i + window/2, in.size() - 1);
        out.append(in[idx]);
    }
//    qDebug() << "output RESP len: " << out.size ();

    return out;
}


template <typename T>
QVector<T> downsampleSpo2Ibp(const QVector<T>& arr, int blockSize)
{
    QVector<T> result;
    if (arr.isEmpty() || blockSize <= 0)
        return result;

    int n = arr.size();
    result.reserve((n / blockSize) * 2);

    for (int start = 0; start < n; start += blockSize) {
        int end = qMin(start + blockSize, n);

        int positiveSlope = 0;
        int negativeSlope = 0;

        T minVal = std::numeric_limits<T>::max();
        T maxVal = std::numeric_limits<T>::lowest();

        for (int i = start; i < end; i++) {
            const T& v = arr[i];

            if (v >= maxVal) {
                maxVal = v;
                positiveSlope++;
            }

            if (v <= minVal) {
                minVal = v;
                negativeSlope++;
            }
        }

        if (positiveSlope > negativeSlope) {
            result.append(minVal);
            result.append(maxVal);
        } else {
            result.append(maxVal);
            result.append(minVal);
        }
    }

    return result;
}


template<typename T>
QVector<QVector<T>> downsampleECG_pick2(const QVector<QVector<T>>& input, int factor)
{
    if (input.isEmpty() || factor <= 1)
        return input;


    qDebug()
        << "DOWNSAMPLE: "
        << " outer:" << input.size()
        << " inner:" << (input.isEmpty() ? 0 : input[0].size());






//        column-based
//    const int frames = input.size();
//    const int channels = input[0].size();
//    QVector<QVector<T>> out;
//    out.reserve((frames / factor) * 2 + 2);

//    for (int i = 0; i < frames; i += factor)
//    {
//        int mid = qMin(i + factor / 3, frames - 1);
//        int end = qMin(i + 2 * factor / 3, frames - 1);

//        out.append(input[mid]);
//        out.append(input[end]);
//    }



//    row-based
    if (input.isEmpty() || factor <= 1)
        return input;

    const int channels = input.size();
    const int samples  = input[0].size();
//    qDebug () << "ECG channels: " << channels << "sig len: " << samples;
    QVector<QVector<T>> out(channels);

    for (int ch = 0; ch < channels; ++ch)
    {
        const auto& in = input[ch];
        auto& o = out[ch];

        o.reserve((samples / factor) * 2 + 2);

        for (int i = 0; i + factor <= samples; i += factor)
        {
            int p1 = i + factor / 3;
            int p2 = i + (2 * factor) / 3;

            o.append(in[p1]);
            o.append(in[p2]);
        }
    }

    return out;
}


template<typename T>
QVector<QVector<T>> middleSliceECG(const QVector<QVector<T>>& input, double fraction)
{
    if (input.isEmpty()) return input;
    if (fraction <= 0.0) return QVector<QVector<T>>();
    if (fraction >= 1.0) return input;


    qDebug()
        << "SLICE: "
        << " outer:" << input.size()
        << " inner:" << (input.isEmpty() ? 0 : input[0].size());


//        column-based
//    const int frames = input.size();
//    int window = static_cast<int>(std::round(frames * fraction));
//    window = std::max(1, window);

//    if (window >= frames) return input;

//    int start = (frames - window) / 2; // وسط پنجره
//    QVector<QVector<T>> out;
//    out.reserve(window);

//    for (int i = 0; i < window; ++i) {
//        out.append(input[start + i]);
//    }


//        row-based
    const int channels = input.size();
    const int samples  = input[0].size();

    int window = static_cast<int>(std::round(samples * fraction));
    window = std::max(1, window);

    QVector<QVector<T>> out;
    out.reserve(channels);

    for (int ch = 0; ch < channels; ++ch)
    {
        const auto& in = input[ch];

        int start = (samples - window) / 2;

        QVector<T> sliced;
        sliced.reserve(window);

        for (int i = 0; i < window; ++i)
            sliced.append(in[start + i]);

        out.append(std::move(sliced));
    }


    return out;
}


template<typename T>
QVector<T> middleSlice1D(const QVector<T>& input, double fraction)
{
    if (input.isEmpty()) return input;
    if (fraction <= 0.0) return QVector<T>();
    if (fraction >= 1.0) return input;

    const int frames = input.size();
    int window = static_cast<int>(std::round(frames * fraction));
    window = std::max(1, window);
    if (window >= frames) return input;

    int start = (frames - window) / 2;

    QVector<T> out;
    out.reserve(window);

    for (int i = 0; i < window; ++i) {
        out.append(input[start + i]);
    }

    return out;
}

#endif // TRENDEVENTSIGNAL_H
