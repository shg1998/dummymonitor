#ifndef DEMOLOADER_H
#define DEMOLOADER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include "rep_ipcGlobal_merged.h"


// ===================== Deserialization operators (global) =====================

inline QTextStream &operator>>(QTextStream &in, RepEcgFlag &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() >= 18) {
        flag.setTimestamp(parts[0].toLongLong());
        flag.setWireType(static_cast<quint8>(parts[1].toInt()));
        flag.setGain(parts[2].toInt());
        flag.setCheck_RF(parts[3].toInt());
        flag.setCheck_LL(parts[4].toInt());
        flag.setCheck_RA(parts[5].toInt());
        flag.setCheck_LA(parts[6].toInt());
        flag.setCheck_C1(parts[7].toInt());
        flag.setCheck_C2(parts[8].toInt());
        flag.setCheck_C3(parts[9].toInt());
        flag.setCheck_C4(parts[10].toInt());
        flag.setCheck_C5(parts[11].toInt());
        flag.setCheck_C6(parts[12].toInt());
        flag.setCheck_LEADS(parts[13].toInt());
        flag.setBeat(parts[14].toInt());
        flag.setAsystole(parts[15].toInt());
        flag.setSignalWeak(parts[16].toInt());
        flag.setNoCable(parts[17].toInt());
    }
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepRespParamResult &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() >= 4) {
        flag.setPId(parts[0].toInt());
        flag.setTimestamp(parts[1].toLongLong());
        flag.setRespRate(parts[2].toInt());
        flag.setApnea(parts[3].toInt());
    }
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepRespFlag &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() >= 3) {
        flag.setTimestamp(parts[0].toLongLong());
        flag.setBeat(parts[1].toInt());
        flag.setCheckLead(parts[2].toInt());
    }
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepRainbow &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() >= 27) {
        flag.setPId(parts[0].toInt());
        flag.setTimestamp(parts[1].toLongLong());

        QVector<quint8> sig;
        QStringList sigParts = parts[2].split('-');
        for (const QString &s : sigParts)
            sig.append(static_cast<quint8>(s.toInt()));
        flag.setSignalData(sig);

        flag.setSpo2(parts[3].toUShort());
        flag.setPr(parts[4].toUShort());
        flag.setPi(parts[5].toUShort());
        flag.setExceptions1(parts[6].toUShort());
        flag.setSensorType(static_cast<quint16>(parts[7].toInt()));
        flag.setWaveformMode(parts[8].toUShort());
        flag.setExceptions2(parts[9].toUShort());
        flag.setProductID(parts[10].toUShort());
        flag.setDspFirmware(parts[11].toUShort());
        flag.setMcuFirmware(parts[12].toUShort());
        flag.setHwRevision(parts[13].toUShort());
        flag.setSensorFailure(static_cast<quint16>(parts[14].toInt()));
        flag.setBoardMode(parts[15].toUShort());
        flag.setWaveform01(parts[16].toUShort());
        flag.setWaveform23(parts[17].toUShort());
        flag.setWaveform45(parts[18].toUShort());
        flag.setAveragingTime(static_cast<quint16>(parts[19].toInt()));
        flag.setAlgorithmMode(parts[20].toUShort());
        flag.setPvi(parts[21].toUShort());
        flag.setAlarmSpo2(parts[22].toUShort());
        flag.setExceptions3_1(parts[23].toUShort());
        flag.setExceptions3_2(parts[24].toUShort());
        flag.setHostConfigurableFeatures(parts[25].toUShort());
        flag.setDiagnosticFailureCode(parts[26].toUShort());
        flag.setBoardFailureCode(parts[27].toUShort());
    }
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepSpO2Result &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() >= 3) {
        flag.setPId(parts[0].toLongLong());
        flag.setTimestamp(parts[1].toLongLong());

        QVector<quint8> sig;
        const QStringList sigParts = parts[2].split('-');
        for (const QString &s : sigParts)
            sig.append(static_cast<quint8>(s.toInt()));
        flag.setSignalData(sig);
    }
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepNibpResult &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() >= 11) {
        flag.setPId(parts[0].toInt());
        flag.setTimestamp(parts[1].toLongLong());
        flag.setModuleStatus(parts[2].toInt());
        flag.setMsgError(parts[3].toInt());
        flag.setSys(parts[4].toInt());
        flag.setDia(parts[5].toInt());
        flag.setMap(parts[6].toInt());
        flag.setPulseRate(parts[7].toInt());
        flag.setPatientMode(parts[8].toInt());
        flag.setInitialPressure(parts[9].toInt());
        flag.setNextTime(QDateTime::fromString(parts[10]));
    }
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepNibpSetting &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() >= 16) {
        flag.setTimestamp(parts[0].toLongLong());
        flag.setIsModuleActive(parts[1].toInt());
        flag.setUnit(parts[2].toInt());
        flag.setInterval(parts[3].toInt());
        flag.setIntervalAutoTime(parts[4].toInt());
        flag.setInitialPressure(parts[5].toInt());
        flag.setDisplayFormat(parts[6].toInt());
        flag.setStartMode(parts[7].toInt());
        flag.setState(parts[8].toInt());
        flag.setVenipuncture(parts[9].toInt());
        flag.setDisplayPR(parts[10].toInt());
        flag.setEndTone(parts[11].toInt());
        flag.setShowPr(parts[12].toInt());
        flag.setFlothingWindow(parts[13].toInt());
        flag.setShowHistory(parts[14].toInt());
        flag.setColor(parts[15]);
    }
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepEcgRaw &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() < 65) return in;
    flag.setTimestamp(parts[0].toLongLong());
    QVector<QVector<ECG_RAWDATA_TYPE>> channels(8);
    int idx = 1;
    for (int ch = 0; ch < 8; ++ch) {
        QVector<ECG_RAWDATA_TYPE> chData;
        for (int s = 0; s < 8; ++s) {
            chData.append(parts[idx++].toUShort());
        }
        channels[ch] = chData;
    }
    flag.setEcgRawSignal(channels);
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepEcgRawChosen &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() < 9) return in;
    flag.setTimestamp(parts[0].toLongLong());
    QVector<ECG_RAWDATA_TYPE> data;
    for (int i = 1; i <= 8; ++i)
        data.append(parts[i].toUShort());
    flag.setEcgRawSignal(data);
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepEcgResult &flag) {

    QString line = in.readLine();
        if (line.isEmpty()) return in;

        QStringList parts = line.split(',');
        if (parts.size() != 100) {
            qDebug() << "packet error, token count:" << parts.size();
            in.setStatus(QTextStream::ReadCorruptData);
            return in;
        }

        qDebug() << "packet intact";

        flag.setPId(parts[0].toInt());
        flag.setTimestamp(parts[1].toLongLong());
        flag.setGain(parts[2].toInt());

        QVector<QVector<ECG_DATA_TYPE>> ecgSignals(12);
        int idx = 3;
        for (int lead = 0; lead < 12; ++lead) {
            QVector<ECG_DATA_TYPE> leadData;
            for (int s = 0; s < 8; ++s) {
                leadData.append(static_cast<ECG_DATA_TYPE>(parts[idx++].toInt()));
            }
            ecgSignals[lead] = leadData;
        }
        flag.setEcgSignal(ecgSignals);
        flag.setHeartRateDemo(parts[99].toInt());
        return in;

}

inline QTextStream &operator>>(QTextStream &in, RepRespResult &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() < 10) return in;
    flag.setPId(parts[0].toInt());
    flag.setTimestamp(parts[1].toLongLong());
    QVector<RESP_DATA_TYPE> data;
    for (int i = 2; i < 10; ++i)
        data.append(static_cast<RESP_DATA_TYPE>(parts[i].toInt()));
    flag.setRespData(data);
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepIbp &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() < 10) return in;
    flag.setPId(parts[0].toInt());
    flag.setTimestamp(parts[1].toLongLong());
    QVector<IBP_DATA_TYPE> data;
    for (int i = 2; i < 10; ++i)
        data.append(parts[i].toUShort());
    flag.setIbpData(data);
    return in;
}

inline QTextStream &operator>>(QTextStream &in, RepTempResult &flag) {
    QString line = in.readLine();
    if (line.isEmpty()) return in;
    QStringList parts = line.split(',');
    if (parts.size() < 5) {
        in.setStatus(QTextStream::ReadCorruptData);
        return in;
    }
    flag.setPId(parts[0].toInt());
    flag.setTimestamp(parts[1].toLongLong());
    flag.setT2(parts[2].toFloat());
    flag.setT1(parts[3].toFloat());
    flag.setTd(parts[4].toFloat());

    return in;
}

inline void repairEcgResultFile(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QStringList lines;
    QTextStream in(&file);
    while (!in.atEnd()) {
        lines.append(in.readLine());
    }
    file.close();

    QStringList fixedLines;
    QString pending140;
    for (const QString &line : lines) {
        QStringList parts = line.split(',');
        if (parts.size() == 100) {
            fixedLines.append(line);
        } else if (parts.size() == 140) {
            pending140 = line;
        } else if (parts.size() == 60 && !pending140.isEmpty()) {
            QString combined = pending140 + "," + line;
            QStringList allParts = combined.split(',');
            QStringList first = allParts.mid(0, 100);
            QStringList second = allParts.mid(100, 100);
            fixedLines.append(first.join(','));
            fixedLines.append(second.join(','));
            pending140.clear();
        } else {
            qWarning() << "Skipping line with token count:" << parts.size();
        }
    }

    QFile outFile(filePath);
    if (outFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QTextStream out(&outFile);
        for (const QString &l : fixedLines) {
            out << l << "\n";
        }
        outFile.close();
        qDebug() << "File repaired:" << filePath << "now has" << fixedLines.size() << "lines";
    }
}

// ===================== DemoLoader =====================
class demoLoader : public QObject
{
    Q_OBJECT
public:
    explicit demoLoader(QObject *parent = nullptr) : QObject(parent) {}

    template<typename T>
    static QVector<T> loadRepFromFile(const QString &filePath) {
        QVector<T> buffer;
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Cannot open file:" << filePath;
            return buffer;
        }
        QTextStream stream(&file);
        while (!stream.atEnd()) {
            T obj;
            stream >> obj;
            if (stream.status() == QTextStream::Ok)
                buffer.append(obj);
            else
                stream.resetStatus();
        }
        file.close();
        qDebug() << "Loaded" << buffer.size() << "records from" << filePath;
        return buffer;
    }


};

#endif // DEMOLOADER_H
