#ifndef DISCLOSUREREADER_H
#define DISCLOSUREREADER_H

#include <QObject>
#include <QDateTime>
#include <QVariantList>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

#include "rep_ipcGlobal_merged.h"
#include "enumeration/edb.h"

using namespace EnumDB;

class DisclosureReader : public QObject
{
    Q_OBJECT

public:
    explicit DisclosureReader(QObject *parent = nullptr);
    ~DisclosureReader();

    // ECG Lead indices (0-11 for 12-lead ECG)
    enum EcgLead {
        LEAD_I = 0,
        LEAD_II = 1,
        LEAD_III = 2,
        LEAD_aVR = 3,
        LEAD_aVL = 4,
        LEAD_aVF = 5,
        LEAD_V1 = 6,
        LEAD_V2 = 7,
        LEAD_V3 = 8,
        LEAD_V4 = 9,
        LEAD_V5 = 10,
        LEAD_V6 = 11
    };

    // Window size constants (configurable)
    static constexpr int MINUTES_PER_WINDOW = 15; // تعداد دقایق در هر پنجره
    static constexpr int BUFFER_BEFORE = 5;       // دقایق قبل از currentTime
    static constexpr int BUFFER_AFTER = 10;       // دقایق بعد از currentTime
    static constexpr int SECONDS_PER_RECORD = 60;  // هر رکورد 1 ثانیه است
    static constexpr int RECORDS_PER_MINUTE = 60; // 60 رکورد = 1 دقیقه

signals:
    void errorOccurred(const QString &error);
    void sendOutDBComData(RepDBCom value);
    void disclosureDataReady(const QVariantList &data);

public slots:
    void getDbComData(RepDBCom value);
    void getPatientSettingData(RepPatientSetting value);

private:
    void saveSignalToFile (QVector<quint8> input, QString type);

    qint64 m_currentPatientId = -1;
    int m_selectedEcgLead = LEAD_II; // Default lead

    QDateTime m_patientFirstDataTime;
    QDateTime m_patientLastDataTime;

    // Core fetch functions
    QList<RepDisclosure> fetchDisclosureWindow(const QDateTime &centerTime,
                                        qint64 patientId,
                                        int minutesBefore = BUFFER_BEFORE,
                                        int minutesAfter = BUFFER_AFTER);

    QList<RepDisclosure> fetchDisclosureData(const QDateTime &startTime,
                                      const QDateTime &endTime,
                                      qint64 patientId);



    // Conversion functions
    QVariantList convertToQmlFormat(const QSqlQuery &query);

    // Signal-specific extraction (برای آینده که سیگنال‌های دیگر را اضافه کنید)
    QVariantMap extractSignalData(const QSqlQuery &query,
                                   const QStringList &signalTypes);

    // Deserialization functions
    QVector<qint8> deserializeEcgData(const QByteArray &compressed, int leadIndex = 1); // Default: Lead II (index 1)
    QVector<QVector<qint8>> deserializeAllEcgLeads(const QByteArray &compressed);
    QVector<quint8> deserializeSpo2Data(const QByteArray &compressed);
    QVector<qint16> deserializeRespData(const QByteArray &compressed);
    QVector<quint8> deserializeIbpData(const QByteArray &compressed);
    QVector<qint16> deserializeGasData(const QByteArray &compressed);



    static RepDisclosure createFromQuery(const QSqlQuery &query, QObject *parent);

    // Add these static methods
    static QVector<QVector<quint8>> deserializeDataStatic(const QByteArray &compressedData);

     QVariantList aggregateSecondsToMinutes(const QVariantList &rawRecords,
                                            int secondsPerGroup = 30);

     void updatePatientTimeBounds();


};


template <typename T>
QVector<T> downsamplePick(const QVector<T>& arr, int factor)
{
    // just pick
//    if (factor <= 1 || arr.isEmpty())
//        return arr;

//    QVector<T> out;
//    out.reserve(arr.size() / factor);

//    for (int i = 0; i < arr.size(); i += factor)
//        out.append(arr[i]);

//    return out;



    // min, max
//    if (factor <= 1 || arr.isEmpty())
//            return arr;

//        QVector<T> out;
//        out.reserve((arr.size() / factor) * 2);

//        for (int i = 0; i < arr.size(); i += factor)
//        {
//            int end = std::min(i + factor, arr.size());

//            auto minIt = std::min_element(arr.begin() + i, arr.begin() + end);
//            auto maxIt = std::max_element(arr.begin() + i, arr.begin() + end);

//            out.append(minIt);
//            out.append(maxIt);
//        }

//        return out;



    // min-max
    QVector<T> out;
    if (factor <= 0 || arr.isEmpty())
        return out;

    int total = arr.size();
    out.reserve((total / factor) * 2);

    for (int j = 0; j < total; j += factor)
    {
        int end = std::min(j + factor, total);
        //method1: slope steps

        //           T minVal = std::numeric_limits<T>::max();
        //           T maxVal = std::numeric_limits<T>::lowest();

        //           int posSlope = 0;
        //           int negSlope = 0;

        //           for (int i = j; i < end; i++)
        //           {
        //               if (arr[i] > maxVal)
        //               {
        //                   maxVal = arr[i];
        //                   posSlope++;
        //               }
        //               if (arr[i] < minVal)
        //               {
        //                   minVal = arr[i];
        //                   negSlope++;
        //               }
        //           }

        //           if (posSlope >= negSlope)
        //           {
        //               out.append(minVal);
        //               out.append(maxVal);
        //           }
        //           else
        //           {
        //               out.append(maxVal);
        //               out.append(minVal);
        //           }



        //method2: index preservation
        int minIdx = j;
        int maxIdx = j;
        T minVal = std::numeric_limits<T>::max();
        T maxVal = std::numeric_limits<T>::lowest();

        for (int i = j; i < end; ++i) {
            if (arr[i] > maxVal) { maxVal = arr[i]; maxIdx = i; }
            if (arr[i] < minVal) { minVal = arr[i]; minIdx = i; }
        }

        if (minIdx <= maxIdx) {
            out.append(minVal);
            out.append(maxVal);
        } else {
            out.append(maxVal);
            out.append(minVal);
        }
    }

    return out;
}

#endif // DISCLOSUREREADER_H
