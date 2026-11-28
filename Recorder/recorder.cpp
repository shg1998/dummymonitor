#include "recorder.h"
#include "RD_MSG.h"
#include "downsample.h"
#include "qtconcurrentrun.h"

// ══════════════════════════════════════════════════════════
//  Constructor / Destructor
// ══════════════════════════════════════════════════════════

Recorder::Recorder(Ecg *ecg, Temp *temp, Nibp *nibp, Ibp *ibp, Spo2 *spO2, Resp *resp,Gas *gas, QObject *parent)
    : QObject(parent)
    , _ecg(ecg), _temp(temp), _nibp(nibp), _ibp(ibp), _spo2(spO2), _resp(resp), _gas(gas)
    , first(true), con(0), size(0), _isRecording(false), _recDelaySec(0)
{
    // --- timers ---
    connect(&_delay,              &QTimer::timeout, this, &Recorder::delay_timeout);
    connect(&_delay_readmsg,      &QTimer::timeout, this, &Recorder::delay_readmsg_timeout);
    connect(&Timer_Data_Log_real, &QTimer::timeout, this, &Recorder::Timer_Data_Log_real_timeout);
    connect(&_periodicTimer, &QTimer::timeout, this, &Recorder::onPeriodicTimeout);
    _periodicTimer.setSingleShot(true);

    _delay.setInterval(1000);
    Timer_Data_Log_real.setInterval(60);

    // --- port ---
    initPort();

}

void Recorder::onNewRespWave(QVector<RESP_DATA_TYPE> data)
{
    _lastRespWave = data;
    _respBuffer.append(data);
    if (_respBuffer.size() > MAX_BUF_RESP) {
        _respBuffer.remove(0, _respBuffer.size() - MAX_BUF_RESP);
    }
}


void Recorder::onNewSpO2Wave(QVector<ECG_DATA_TYPE> data)
{
    _lastSpO2Wave = data;
    _spo2Buffer.append(data);
    if (_spo2Buffer.size() > MAX_BUF_SPO2) {
        _spo2Buffer.remove(0, _spo2Buffer.size() - MAX_BUF_SPO2);
    }
}

void Recorder::onNewGasWave(QVector<Gas_DATA_TYPE> data)
{
    for (int i = 0; i < data.size(); ++i) {
        data[i] = static_cast<Gas_DATA_TYPE>(data[i] + 100);
    }
    _lastGasWave = data;
}


void Recorder::startRecordingWithSettings(const RepRecorderSetting &settings)
{
    QDateTime nowUtc = QDateTime::currentDateTimeUtc();
    QDateTime nowLocal = nowUtc.toLocalTime();

    _header.date = nowLocal.toString("yyyy-MM-dd");
    _header.time = nowLocal.toString("hh:mm:ss");

    int tolorence = 0;
    switch(settings.recSweep ()){
    case EnumREC::REC_SWEEP_6:
    case EnumREC::REC_SWEEP_12_5:
        tolorence = 0;
        break;
    case EnumREC::REC_SWEEP_25:
        tolorence = 620;
        break;
    }

    switch (settings.recTime()) {
    case EnumREC::REC_TIME_10s:       _totalSamplesToRecord = 10 * SAMPLE_RATE + tolorence; break;
    case EnumREC::REC_TIME_20s:       _totalSamplesToRecord = 20 * SAMPLE_RATE + tolorence; break;
    case EnumREC::REC_TIME_30s:       _totalSamplesToRecord = 30 * SAMPLE_RATE + tolorence; break;
    case EnumREC::REC_TIME_Continuous:
    default:                          _totalSamplesToRecord = 0;
    }

    startRecorderTest();

    _isRecording = true;
    if (settings.periodicInterval() != EnumREC::REC_PERIODIC_INTERVAL_Off) {
        scheduleNextPeriodic();
    }

    if (_recDelaySec > 0) {
        int needed = _recDelaySec * SAMPLE_RATE + tolorence;

        // دریافت تاریخچه ECG (۱۲ لید)
        QVector<QVector<ECG_DATA_TYPE>> hist = _ecg->getRecentHistory(needed);
        if (hist.size() < 12) return; // check after :))))

        auto fillFromBuffer = [&](QVector<ECG_DATA_TYPE> &buffer, int targetLen, double ratio = 0.25) {
            // محاسبه تعداد مورد نیاز بر اساس نسبت فرکانس (تقریبی)
            // اگر ECG 400Hz و SpO2 100Hz باشد، نسبت 0.25 است
            int itemsNeeded = qMax(1, qRound(targetLen * ratio));

            QVector<ECG_DATA_TYPE> rawData;
            if (buffer.size() >= itemsNeeded) {
                rawData = buffer.mid(0, itemsNeeded);
                buffer.remove(0, itemsNeeded); // مصرف کردن دیتا از بافر
            } else if (!buffer.isEmpty()) {
                rawData = buffer;
                buffer.clear();
            } else {
                rawData.fill(0, itemsNeeded); // اگر دیتا نبود صفر
            }

            // حالا این دیتای خام را به طول ECG رسمپل کن تا در ماتریس جا شود
            return resampleWave(rawData, targetLen);
        };


        // دریافت تاریخچه IBP و بازنمونه‌برداری به طول needed
        QVector<ECG_DATA_TYPE> ibp1Hist = _ibp->getRecentHistoryIBP1(needed / 2);
        QVector<ECG_DATA_TYPE> ibp2Hist = _ibp->getRecentHistoryIBP2(needed / 2);
        QVector<ECG_DATA_TYPE> ibp1Resampled = fillFromBuffer(ibp1Hist, needed, 0.5);
        QVector<ECG_DATA_TYPE> ibp2Resampled = fillFromBuffer(ibp2Hist, needed, 0.5);

        QVector<ECG_DATA_TYPE> spo2Hist = _spo2->getRecentHistorySpO2(needed / 4);
        QVector<ECG_DATA_TYPE> spo2Resampled = fillFromBuffer(spo2Hist, needed, 0.25);

        QVector<ECG_DATA_TYPE> respHist = _resp->getRecentHistoryResp(needed / 4);
        QVector<ECG_DATA_TYPE> respResampled = fillFromBuffer(respHist, needed, 0.25);

        QVector<Gas_DATA_TYPE> gasHist = _gas->getRecentHistoryGas (needed);
        QVector<Gas_DATA_TYPE> GasResampled = fillFromBuffer(gasHist, needed, 1);

        // ساخت آرایهٔ ۱۴ لید برای encodeWaveChunk
        QVector<QVector<ECG_DATA_TYPE>> fullHist(17);
        for (int i = 0; i < 12; ++i) fullHist[i] = hist[i];
        fullHist[12] = ibp1Resampled;
        fullHist[13] = ibp2Resampled;
        fullHist[14] = spo2Resampled;
        fullHist[15] = respResampled;
        fullHist[16] = GasResampled;

        int idx1 = _leadIndexForWaveform(settings.waveform1());
        int idx2 = _leadIndexForWaveform(settings.waveform2());
        int idx3 = _leadIndexForWaveform(settings.waveform3());

        int processed = 0;
        QByteArray cmds = encodeWaveChunk(fullHist, idx1, idx2, idx3, processed);
        _waveQueue.append(cmds);
        _samplesRecordedSoFar = processed;
    }

}

void Recorder::executeCommand(const QString &command)
{
    QtConcurrent::run([=]() {
        QProcess process;
        process.start("/bin/bash", QStringList() << "-c" << command);
        process.waitForFinished(5000);
    });
}

void Recorder::scheduleNextPeriodic()
{
    int intervalMs = 0;
    switch (_settings.periodicInterval()) {
    case EnumREC::REC_PERIODIC_INTERVAL_15m: intervalMs = 15 * 60 * 1000; break;
    case EnumREC::REC_PERIODIC_INTERVAL_30m: intervalMs = 1 * 60 * 1000; break;
    case EnumREC::REC_PERIODIC_INTERVAL_1h:  intervalMs = 60 * 60 * 1000; break;
    case EnumREC::REC_PERIODIC_INTERVAL_2h:  intervalMs = 2 * 60 * 60 * 1000; break;
    case EnumREC::REC_PERIODIC_INTERVAL_4h:  intervalMs = 4 * 60 * 60 * 1000; break;
    case EnumREC::REC_PERIODIC_INTERVAL_8h:  intervalMs = 8 * 60 * 60 * 1000; break;
    case EnumREC::REC_PERIODIC_INTERVAL_12h: intervalMs = 12 * 60 * 60 * 1000; break;
    case EnumREC::REC_PERIODIC_INTERVAL_24h: intervalMs = 24 * 60 * 60 * 1000; break;
    default: return; // Off
    }
    _periodicTimer.start(intervalMs);
}

void Recorder::onPeriodicTimeout()
{
    if (_standby) {
        scheduleNextPeriodic();     // skip this period
        return;
    }

    if (_isRecording) {
        stopRecorder(false);
    }

    // ارسال تنظیمات به QML تا فرآیند استارت ضبط به‌صورت یکتا از UI/IPC انجام شود
    RepRecorderSetting s = _settings;
    s.setStart(true);
    emit sendRecorderSetting(s);
}

void Recorder::onNewIBP1Wave(QVector<ECG_DATA_TYPE> data) {
    _lastIBP1Wave = data;   // آخرین قطعه را ذخیره کن
    _ibp1Buffer.append(data);
    if (_ibp1Buffer.size() > MAX_BUF_IBP) {
        _ibp1Buffer.remove(0, _ibp1Buffer.size() - MAX_BUF_IBP);
    }
}

void Recorder::onNewIBP2Wave(QVector<ECG_DATA_TYPE> data) {
    _lastIBP2Wave = data;
    _ibp2Buffer.append(data);
    if (_ibp2Buffer.size() > MAX_BUF_IBP) {
        _ibp2Buffer.remove(0, _ibp2Buffer.size() - MAX_BUF_IBP);
    }
}

void Recorder::onNewECG(RepEcgResult v)
{
    _lastEcg = v.ecgSignal();
    _gain = v.gain();

    if (!_isRecording) return;

    QVector<QVector<ECG_DATA_TYPE>> ecgSignal = v.ecgSignal();
    if (ecgSignal.isEmpty() || ecgSignal[0].isEmpty()) return;

    int ecgChunkLen = ecgSignal[0].size();

    // ساخت آرایه 16 کاناله
    QVector<QVector<ECG_DATA_TYPE>> fullSignal(17);

    // 1. کپی مستقیم 12 لید ECG (بدون تغییر)
    for (int i = 0; i < 12; ++i) {
        if (i < ecgSignal.size()) fullSignal[i] = ecgSignal[i];
        else fullSignal[i].fill(0, ecgChunkLen);
    }

    // 2. استخراج هوشمند برای سایر سیگنال‌ها
    auto fillFromBuffer = [&](QVector<ECG_DATA_TYPE> &buffer, int targetLen, double ratio = 0.25) {
        // محاسبه تعداد مورد نیاز بر اساس نسبت فرکانس (تقریبی)
        // اگر ECG 400Hz و SpO2 100Hz باشد، نسبت 0.25 است
        int itemsNeeded = qMax(1, qRound(targetLen * ratio));

        QVector<ECG_DATA_TYPE> rawData;
        if (buffer.size() >= itemsNeeded) {
            rawData = buffer.mid(0, itemsNeeded);
            buffer.remove(0, itemsNeeded); // مصرف کردن دیتا از بافر
        } else if (!buffer.isEmpty()) {
            rawData = buffer;
            buffer.clear();
        } else {
            rawData.fill(0, itemsNeeded); // اگر دیتا نبود صفر
        }

        // حالا این دیتای خام را به طول ECG رسمپل کن تا در ماتریس جا شود
        return resampleWave(rawData, targetLen);
    };

    fullSignal[12] = fillFromBuffer(_ibp1Buffer, ecgChunkLen , 0.5); // 200 sample / s
    fullSignal[13] = fillFromBuffer(_ibp2Buffer, ecgChunkLen, 0.5); // 200 sample / s
    fullSignal[14] = fillFromBuffer(_spo2Buffer, ecgChunkLen); // 100 sample / s
    fullSignal[15] = fillFromBuffer(_respBuffer, ecgChunkLen); // 100 sample / s
    fullSignal[16] = _lastGasWave;

    int idx1 = _leadIndexForWaveform(_settings.waveform1());
    int idx2 = _leadIndexForWaveform(_settings.waveform2());
    int idx3 = _leadIndexForWaveform(_settings.waveform3());

    int processed = 0;
    QByteArray cmds = encodeWaveChunk(fullSignal, idx1, idx2, idx3, processed);
    _waveQueue.append(cmds);

    if (_totalSamplesToRecord > 0) {
        _samplesRecordedSoFar += processed;
        if (_samplesRecordedSoFar >= _totalSamplesToRecord) {
            stopRecorder(false);
        }
    }
}

QByteArray Recorder::mV_print() const
{
    int amplitude = 65;
    switch(_gain) {
    case EnumECG::ECG_GAIN_0_25: amplitude = 15; break;
    case EnumECG::ECG_GAIN_0_5:  amplitude = 30; break;
    case EnumECG::ECG_GAIN_1:    amplitude = 60; break;
    case EnumECG::ECG_GAIN_2:    amplitude = 120; break;
    case EnumECG::ECG_GAIN_AUTO:
    case EnumECG::ECG_GAIN_4:    amplitude = 240; break;
    default:                     amplitude = 240; break;
    }

    // محدود کردن amplitude طبق offset/scaling تریس 0 (waveform 1)
    const int offset0  = _traceOffset[0];   // e.g. 80
    const double scale0 = _traceScaling[0]; // e.g. 0.79
    const int maxSample = qMin(16383, qRound(383.0 * scale0 - offset0));
    const int clampedAmplitude = qBound(0, amplitude, maxSample);

    QByteArray pulse;

    auto makeSample = [](quint16 v1, quint16 v2, quint16 v3) -> QByteArray {
        QByteArray cmd;
        cmd.append(char(0x1D));  // header
        cmd.append(char(0x06));  // 3 channels of 16-bit data
        cmd.append(char((v1 >> 8) & 0xFF));
        cmd.append(char(v1 & 0xFF));
        cmd.append(char((v2 >> 8) & 0xFF));
        cmd.append(char(v2 & 0xFF));
        cmd.append(char((v3 >> 8) & 0xFF));
        cmd.append(char(v3 & 0xFF));
        return cmd;
    };

    // کانال‌های ۲ و ۳ با بیت blank (0x4000) خاموش می‌شوند
    const quint16 blankedZero = 0x4000;

    for (int i = 0; i < 40; ++i)
        pulse.append(makeSample(0, blankedZero, blankedZero));

    for (int i = 0; i < 100; ++i)
        pulse.append(makeSample(clampedAmplitude, blankedZero, blankedZero));

    for (int i = 0; i < 40; ++i)
        pulse.append(makeSample(0, blankedZero, blankedZero));

    return pulse;
}


QByteArray Recorder::encodeWaveChunk(const QVector<QVector<ECG_DATA_TYPE>> &signal,
                                     int idx1, int idx2, int idx3,
                                     int &samplesProcessed)
{
    QByteArray out;
    if (signal.isEmpty() || signal[0].isEmpty()) {
        samplesProcessed = 0;
        return out;
    }

    int total = signal[0].size();
    samplesProcessed = 0;

    // دستیابی به لیدها (در صورت عدم وجود، بردار صفر)
    auto getLead = [&](int idx) -> const QVector<ECG_DATA_TYPE>& {
        static const QVector<ECG_DATA_TYPE> zeroLead(total, 0);
        if (idx >= 0 && idx < signal.size())
            return signal[idx];
        return zeroLead;
    };

    const QVector<ECG_DATA_TYPE> &lead1 = getLead(idx1);
    const QVector<ECG_DATA_TYPE> &lead2 = getLead(idx2);
    const QVector<ECG_DATA_TYPE> &lead3 = getLead(idx3);

    //   if (idx2 == 14) { // یعنی waveform2 == SpO2
    //       for (int i = 0; i < lead2.size(); ++i)
    //           _spo2LogStream << lead2[i] << "\n";
    //       _spo2LogStream.flush();
    //   }

    // مقادیر offset و scaling سه تریس به ترتیب waveform
    // ترتیب: waveform1 = trace 0, waveform2 = trace 1, waveform3 = trace 2
    const int offsets[3]  = { _traceOffset[0], _traceOffset[1], _traceOffset[2] };
    const double scalings[3] = { _traceScaling[0], _traceScaling[1], _traceScaling[2] };

    // تابع کلمپ ایمن برای یک نمونه با توجه به محدودهٔ عمودی ۰ تا ۳۸۳ پیکسل
    auto safeClip = [&](int sampleValue, int traceIndex) -> quint16 {
        const double scaling = scalings[traceIndex];
        const int offset = offsets[traceIndex];

        // محدودهٔ مجاز پیکسلی: 0 <= (sample + offset)/scaling <= 383
        // بنابراین حداقل مقدار نمونه (با در نظر گرفتن اینکه نمونه نباید منفی شود):
        const int minAllowed = qMax(0, -offset);
        // حداکثر مقدار نمونه:
        const int maxAllowed = qMin(static_cast<int>(16383),
                                    qRound(383.0 * scaling - offset));
        int clamped = qBound(minAllowed, sampleValue, maxAllowed);
        return static_cast<quint16>(clamped & 0x3FFF); // ماسک ۱۴ بیت
    };

    bool w1_on = (_settings.waveform1() != EnumREC::REC_WAVEFORM_OFF);
    bool w2_on = (_settings.waveform2() != EnumREC::REC_WAVEFORM_OFF);

    bool w3_on = (_settings.waveform3() != EnumREC::REC_WAVEFORM_OFF);

    const quint16 blankTrace = 0x4000;

    for (int i = 0; i < total; i += _downSampleNumber) {
        int end = qMin(i + _downSampleNumber, total);
        QVector<ECG_DATA_TYPE> c1 = lead1.mid(i, end - i);
        QVector<ECG_DATA_TYPE> c2 = lead2.mid(i, end - i);
        QVector<ECG_DATA_TYPE> c3 = lead3.mid(i, end - i);

        auto [min1, max1] = findBest(c1, c1.size());
        auto [min2, max2] = findBest(c2, c2.size());
        auto [min3, max3] = findBest(c3, c3.size());

        samplesProcessed += (end - i);

        // اگر کانال روشن بود دیتا کلمپ می‌شود، در غیر اینصورت خاموش می‌شود (0x4000)
        quint16 r1m = w1_on ? safeClip(min1, 0) : blankTrace;
        quint16 r1M = w1_on ? safeClip(max1, 0) : blankTrace;

        quint16 r2m = w2_on ? safeClip(min2, 1) : blankTrace;
        quint16 r2M = w2_on ? safeClip(max2, 1) : blankTrace;

        quint16 r3m = w3_on ? safeClip(min3, 2) : blankTrace;
        quint16 r3M = w3_on ? safeClip(max3, 2) : blankTrace;

        //       if (w2_on) {
        //           _spo2LogStream << r2m << "\n" << r2M << "\n";
        //       }

        // بستهٔ min
        out.append(static_cast<char>(0x1D));
        out.append(static_cast<char>(0x06));
        out.append(static_cast<char>((r1m >> 8) & 0xFF));
        out.append(static_cast<char>(r1m & 0xFF));
        out.append(static_cast<char>((r2m >> 8) & 0xFF));
        out.append(static_cast<char>(r2m & 0xFF));
        out.append(static_cast<char>((r3m >> 8) & 0xFF));
        out.append(static_cast<char>(r3m & 0xFF));

        // بستهٔ max
        out.append(static_cast<char>(0x1D));
        out.append(static_cast<char>(0x06));
        out.append(static_cast<char>((r1M >> 8) & 0xFF));
        out.append(static_cast<char>(r1M & 0xFF));
        out.append(static_cast<char>((r2M >> 8) & 0xFF));
        out.append(static_cast<char>(r2M & 0xFF));
        out.append(static_cast<char>((r3M >> 8) & 0xFF));
        out.append(static_cast<char>(r3M & 0xFF));
    }
    return out;
}


Recorder::~Recorder()
{
    _PortRecorder.close();
}

// ══════════════════════════════════════════════════════════
//  Public slot  —   نقطه ورود داده از بیرون
// ══════════════════════════════════════════════════════════
void Recorder::getDeviceSetting(RepDeviceSetting value)
{
    if (_standby == value.standby())
        return;
    _standby = value.standby();

    // standby: stop current recording (UI is informed), periodic recordings are skipped until resume
    if (_standby && _isRecording)
        stopRecorder(true);
}

void Recorder::getPatientSetting(RepPatientSetting value)
{
    _header.patient_id = value.patientNo();
    _header.gender = patientGenderTypeToString(value.gender ());
    _header.blood_type = QString::number(value.bloodType());
    _header.name = value.firstName() + " "+  value.lastName();
    _header.height = QString::number(value.height()) + " Cm";
    _header.weight = QString::number(value.weight()) + " Kg";
    _header.dOB = "01/01/2009";
    _header.bed_number = QString::number(value.bedNo() + 1);
}

void Recorder::getRecorderSetting(RepRecorderSetting value)
{
    _settings = value;

    _header.date = value.date();
    _header.time = value.time();
    _header.speed =  ecgSweepTypeToString(value.recSweep()) + " mm/s";

    // تأخیر
    switch (value.recDelay()) {
    case EnumREC::REC_DELAY_5s:  _recDelaySec = 5;  break;
    case EnumREC::REC_DELAY_10s: _recDelaySec = 10; break;
    case EnumREC::REC_DELAY_15s: _recDelaySec = 15; break;
    default:                    _recDelaySec = 0;  break;
    }

    // downsample and print empty header
    switch (value.recSweep()) {
    case 0: _downSampleNumber = 8; break;
    case 1: _downSampleNumber = 4;  break;
    case 2: _downSampleNumber = 2;  break;
    default: _downSampleNumber = 2;  break;
    }

    _header.trace1 =  generateWaveFormName(recWaveformTypeToString(value.waveform1()));
    _header.trace2 =  generateWaveFormName(recWaveformTypeToString(value.waveform2()));
    _header.trace3 =  generateWaveFormName(recWaveformTypeToString(value.waveform3()));
    _header.rec_time = recTimeTypeToString(value.recTime ());
    if (value.periodicInterval() == EnumREC::REC_PERIODIC_INTERVAL_Off) {
        _header.rec_type = "Manual Record";
    } else {
        _header.rec_type = "Periodic Record(" + recPeriodicIntervalToString(value.periodicInterval ()) + ")";
    }

    if (value.start() && !_standby)
        startRecordingWithSettings(value);
    else
        stopRecorder(true);
}


void Recorder::getNIBPListSetting(RepNIBPListSetting value)
{
    qDebug() << "Received to recorder :))))";

    if(_last_DbCom.model ().length () > 0)
        printNibpTablePage(_last_DbCom.model ());
}


void Recorder::getNIBPList(RepDBCom value)
{
    // اگر در حال ضبط سیگنال زنده است، اجازه تداخل نمی‌دهیم
    if (_isRecording) {
        qWarning() << "Recorder is busy recording waveforms!";
        return;
    }

    if (!_portAvailable) {
        qWarning() << "Recorder port not available!";
        return;
    }

    _last_DbCom = value;

//    qDebug() << "===== NIBP List: Checking all properties =====";
//       QVariantList records = value.model();

//       for (int i = 0; i < records.size(); ++i) {
//           QVariantMap row = records[i].toMap();
//           qDebug() << "Record" << i + 1 << "has the following keys:";

//           // روش ۱: فقط نام کلیدها را چاپ کن
////           qDebug() << "Keys:" << row.keys();

//           // روش ۲: هر کلید و مقدار آن را تک‌به‌تک چاپ کن (مفیدتر)
//           for (auto it = row.begin(); it != row.end(); ++it) {
//               qDebug() << "  " << it.key() << "=" << it.value();
//           }

//           // روش ۳ (اختیاری): کل نقشه را به صورت JSON ببین
//           // qDebug() << QJsonDocument::fromVariant(row).toJson(QJsonDocument::Compact);
//       }


}

QByteArray Recorder::buildNibpInfo() const
{
    QDateTime nowUtc = QDateTime::currentDateTimeUtc();
    QDateTime nowLocal = nowUtc.toLocalTime();

    QString date = nowLocal.toString("yyyy-MM-dd");
    QString time = nowLocal.toString("hh:mm:ss");
    QString info[11];
    info[10] = "NIBP List Record";
    info[9] = "Recording Time: " + date + " " + time ;
    info[8]  = "Bed Number:" + _header.bed_number;
    info[7]  = "Patient ID:" + _header.patient_id;
    info[6]  = "Name: "      + _header.name;
    info[5]  = "GENDER: "    + _header.gender;
    info[4]  = "WEIGHT: "    + _header.weight;
    info[3]  = "HEIGHT:"     + _header.height;
    info[2]  = "";
    info[1]  = "";
    info[0]  = "";

    int maxLen = 0;
    for (int i = 0; i < 11; ++i) {
        if (info[i].length() > maxLen)
            maxLen = info[i].length();
    }

    QString tem1;
    for (int x = 0; x < maxLen + 5; ++x) {
        for (int i = 0; i < 11; ++i) {
            if (x < info[i].size() && info[i][x] != QChar())
                tem1.append(info[i][x]);
            else
                tem1.append(QChar(0x20));
        }
    }

    tem1.append(QChar(0x03)); // ETX
    return tem1.toLatin1();
}


void Recorder::printNibpTablePage(const QVariantList &records)
{
    data_rec.clear();
    _waveQueue.clear();
    con = 0;
    size = 0;
    first = true;

#if defined(Q_PROCESSOR_ARM)
    QProcess::execute("/bin/sh -c \"raspi-gpio set 10 op\"");
    QProcess::execute("/bin/sh -c \"raspi-gpio set 10 dl\"");
    QProcess::execute("/bin/sh -c \"raspi-gpio set 10 dh\"");
#endif

    QString tem;

    // ۱. پاکسازی صفحه و تنظیمات اولیه پرینتر
    tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectCharacter("0"));
    tem.append(RD_VoltageWarningThreshold("10.5"));
    tem.append(RD_VoltageErrorThreshold("10"));
    tem.append(RD_ClearPage());
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));

    // ۲. هدر اختصاصی Tabular Trends (بدون Speed و Waveforms)
    data_rec.append(buildNibpInfo());

    // ۳. اضافه کردن جداول ۱۰ سطری با خط‌چین عمودی بین آن‌ها
    data_rec.append(buildNibpTable(records));

    // ۴. شروع ارسال تدریجی از طریق تایمر
    size = data_rec.size();
    Timer_Data_Log_real.start();
}

QByteArray Recorder::buildNibpTable(const QVariantList &records) const
{
    QByteArray result;
    int totalRecords = qMin(records.size(), 20);
    if (totalRecords == 0) return result;

    const int ROWS_PER_TABLE = 10;
    int tableCount = (totalRecords + ROWS_PER_TABLE - 1) / ROWS_PER_TABLE;

    // لامبدا برای فرمت‌دهی ایمن مقادیر متنی و عددی
    auto fmtVariant = [](const QVariant &v) -> QString {
        if (!v.isValid() || v.isNull()) return "--";
        QString str = v.toString().trimmed();
        return str.isEmpty() ? "--" : str;
    };

    for (int t = 0; t < tableCount; ++t) {
        QString lines[11];

        // ── سطر ۱۰ (سرستون‌ها) - دقیقا هم‌شکل با تب NIBP List در مانیتور: تاریخ/ساعت/فشار/PR ──
        lines[10] = QString(" %1   %2     %3         %4 ")
                        .arg("DATE", -10)
                        .arg("TIME", -8)
                        .arg("SYS/DIA (MAP) mmHg", -20)
                        .arg("PR bpm", -8);

        int startIdx = t * ROWS_PER_TABLE;
        int endIdx = qMin(startIdx + ROWS_PER_TABLE, totalRecords);

        // ── سطرهای ۹ تا ۰ (۱۰ سطر داده برای هر جدول) ──
        for (int r = 0; r < ROWS_PER_TABLE; ++r) {
            int recordIdx = startIdx + r;
            int lineIdx = 9 - r; // چیدمان از بالا به پایین در عرض هد پرینتر

            if (recordIdx < endIdx) {
                QVariantMap row = records[recordIdx].toMap();

                // ۱. زمان واقعی قرائت NIBP - همون nibpTime که در تب NIBP List مانیتور استفاده می‌شه
                // (نه timestamp ردیف ttrend که فقط زمان ذخیره‌ی دوره‌ای batch است)
                QDateTime dt = QDateTime::fromMSecsSinceEpoch(row.value("nibpTime").toLongLong());

                QString dateStr = dt.isValid() ? dt.toString("yyyy-MM-dd") : "----/--/--";
                QString timeStr = dt.isValid() ? dt.toString("hh:mm:ss")   : "--:--:--";

                // ۲. فشار (sys/dia(map)) و PR - عینا همون مقادیری که در تب NIBP List نمایش داده می‌شن
                // (شامل متن خطا مثل LOOSE_CUFF/USER_STOP وقتی قرائت ناموفق بوده)
                QString nibpStr = fmtVariant(row.value("nibp"));
                QString prStr   = fmtVariant(row.value("pr"));

                // ۳. چیدمان سطرهای داده
                lines[lineIdx] = QString(" %1   %2    %3      %4 ")
                                     .arg(dateStr, -10)
                                     .arg(timeStr, -8)
                                     .arg(nibpStr, -20)
                                     .arg(prStr, -8);
            } else {
                lines[lineIdx] = ""; // سطرهای خالی بدون دیتا
            }
        }

        // محاسبه بیشترین طول کاراکتر برای ترانهاد ماتریسی
        int maxLen = 0;
        for (int i = 0; i < 11; ++i) {
            if (lines[i].length() > maxLen)
                maxLen = lines[i].length();
        }

        QString temTable;

        // درج کاراکترهای ترانهاد ماتریسی جدول
        for (int x = 0; x < maxLen; ++x) {
            for (int i = 0; i < 11; ++i) {
                if (x < lines[i].size() && lines[i][x] != QChar())
                    temTable.append(lines[i][x]);
                else
                    temTable.append(QChar(0x20));
            }
        }

        // ── ایجاد خط‌چین عمودی سراسری بین دو جدول ──
        if (t < tableCount - 1) {
            // فاصله خالی قبل از خط‌چین
            for (int s = 0; s < 6; ++s) {
                for (int i = 0; i < 11; ++i) temTable.append(QChar(0x20));
            }
            // ستون خط‌چین عمودی سراسری (روی کل ۱۱ خط موازی هد)
            for (int i = 0; i < 11; ++i) {
                temTable.append(QChar('|'));
            }
            // فاصله خالی بعد از خط‌چین
            for (int s = 0; s < 6; ++s) {
                for (int i = 0; i < 11; ++i) temTable.append(QChar(0x20));
            }
        } else {
            // حاشیه انتهای پرینت
            for (int s = 0; s < 6; ++s) {
                for (int i = 0; i < 11; ++i) temTable.append(QChar(0x20));
            }
        }

        temTable.append(QChar(0x03)); // ETX
        result.append(temTable.toLatin1());
    }

    return result;
}
// ══════════════════════════════════════════════════════════
//  Port init
// ══════════════════════════════════════════════════════════

void Recorder::initPort()
{
    _PortRecorder.setBaudRate(QSerialPort::Baud115200);
    _PortRecorder.setDataBits(QSerialPort::Data8);
    _PortRecorder.setParity(QSerialPort::NoParity);
    _PortRecorder.setStopBits(QSerialPort::OneStop);
    _PortRecorder.setFlowControl(QSerialPort::HardwareControl);

#if defined(Q_PROCESSOR_ARM)
    _PortRecorder.setPortName("/dev/ttyUSB0");
#else
    _PortRecorder.setPortName("ttyRecorder");
#endif

    if (_PortRecorder.open(QIODevice::ReadWrite))
    {
        qDebug() << "RECport open";
        _portAvailable = true;
    }

    else
    {
        qDebug() << "RECport not open";
        _portAvailable = false;
    }

    connect(&_PortRecorder, &QSerialPort::readyRead,
            this, &Recorder::ReadyReadStatus);
}

// ══════════════════════════════════════════════════════════
//  Recording flow
// ══════════════════════════════════════════════════════════

void Recorder::stopRecorder(bool manual)
{
    _isRecording = false;
    _totalSamplesToRecord = 0;
    _stopIsManual = manual;
    if(manual == true){
        sendRecorderStatus();
    }

    if (_settings.periodicInterval() == EnumREC::REC_PERIODIC_INTERVAL_Off) {
        _periodicTimer.stop();
    }

}

void Recorder::sendRecorderStatus(){
    RepRecorderSetting _recSetting = _settings;
    _recSetting.setTimestamp (std::chrono::duration_cast<std::chrono::seconds>(
                                  std::chrono::system_clock::now().time_since_epoch()
                                  ).count());
    _recSetting.setStart (false);
    emit sendRecorderSetting(_recSetting);
}

void Recorder::printEmptyPage()
{
    // ESC @   = initialize/reset
    // LF LF LF = feed
    QByteArray cmd;
    cmd.append(char(0x1B));
    cmd.append(char(0x40));
    cmd.append(char(0x0A));
    cmd.append(char(0x0A));
    cmd.append(char(0x0A));

    for (int i = 0; i < 3; ++i) {
        _PortRecorder.write(cmd);
    }
    _PortRecorder.flush();   // مهم: تلاش می‌کند سریع‌تر به درایور تحویل دهد
}



void Recorder::startRecorderTest()
{
    if (!_portAvailable) {
        qWarning() << "Recorder port not available, cannot start recording.";
        return;
    }

    data_rec.clear();
    _waveQueue.clear();
    _spo2Buffer.clear();
    _respBuffer.clear();
    _ibp1Buffer.clear();
    _ibp2Buffer.clear();
    con = 0;
    size = 0;
    first = true;
    _samplesRecordedSoFar = 0;

#if defined(Q_PROCESSOR_ARM)
    QProcess::execute("/bin/sh -c \"raspi-gpio set 10 op\"");
    QProcess::execute("/bin/sh -c \"raspi-gpio set 10 dl\"");
    QProcess::execute("/bin/sh -c \"raspi-gpio set 10 dh\"");
#endif

    printHeader();
    //    _delay.start();
    Timer_Data_Log_real.start ();
}

void Recorder::printHeader()
{
    QString tem;
    data_rec.clear();

    // --- ۱. محاسبه افست‌ها ---
    bool w1_on = (_settings.waveform1() != EnumREC::REC_WAVEFORM_OFF);
    bool w2_on = (_settings.waveform2() != EnumREC::REC_WAVEFORM_OFF);
    bool w3_on = (_settings.waveform3() != EnumREC::REC_WAVEFORM_OFF);

    int activeCount = (w1_on ? 1 : 0) + (w2_on ? 1 : 0) + (w3_on ? 1 : 0);

    QVector<int> activeOffsets;
    if (activeCount == 3) {
        activeOffsets = {80, 10, -60};
    } else if (activeCount == 2) {
        activeOffsets = {50, -32};
    } else {
        activeOffsets = {20};
    }

    int offsetIndex = 0;
    _traceOffset[0]  = w1_on ? activeOffsets[offsetIndex++] : 80;
    _traceOffset[1]  = w2_on ? activeOffsets[offsetIndex++] : 10;
    _traceOffset[2]  = w3_on ? activeOffsets[offsetIndex++] : -60;

    _traceScaling[0] = 0.75;
    _traceScaling[1] = 0.75;
    _traceScaling[2] = 0.75;

    // --- ۲. ابتدا پاکسازی صفحه و تنظیمات اولیه پرینتر فرستاده شود ---
    tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectCharacter("0"));
    tem.append(RD_VoltageWarningThreshold("10.5"));
    tem.append(RD_VoltageErrorThreshold("10"));
    tem.append(RD_ClearPage()); // 👈 پاکسازی حتماً در شروع کار قرار گیرد!

    data_rec.append(QByteArray::fromHex(tem.toLatin1()));

    // --- ۳. حالا متن هدر بیمار اضافه شود ---
    data_rec.append(buildInfo());

    // --- ۴. پیکربندی گرید و کانال‌ها ---
    tem.clear();
    tem.append(RD_Grid("28","0","320","40","40","4","4","1","3"));
    tem.append(RD_TimeUnits_TimeAxisScale_SampleThrouput(SECONDS,"25.0","800"));

    tem.append(RD_SetTrace("0", true, QString::number(_traceOffset[0]), STANDARD, QString::number(_traceScaling[0]), "400"));
    tem.append(RD_SetTrace("1", true, QString::number(_traceOffset[1]), STANDARD, QString::number(_traceScaling[1]), "400"));
    tem.append(RD_SetTrace("2", true, QString::number(_traceOffset[2]), STANDARD, QString::number(_traceScaling[2]), "400"));

    tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_CursorPosition("0","200"));
    tem.append(RD_SelectDefineTextElement("3","4"," 1mV"));
    tem.append(RD_StartRecording(REPORT));
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));

    prepareAnnot();

    data_rec.append(mV_print());

    _waveQueue.clear();
    size += data_rec.size();
}

int Recorder::_leadIndexForWaveform(int waveformEnum) const
{
    // ECG leads (0..11)
    if (waveformEnum >= EnumREC::REC_WAVEFORM_ECGI &&
            waveformEnum <= EnumREC::REC_WAVEFORM_ECGV6)
        return waveformEnum;

    // IBP1 -> 12, IBP2 -> 13
    if (waveformEnum == EnumREC::REC_WAVEFORM_IBP1) return 12;
    if (waveformEnum == EnumREC::REC_WAVEFORM_IBP2) return 13;

    // SpO2 -> 14
    if (waveformEnum == EnumREC::REC_WAVEFORM_SpO2) return 14;
    if (waveformEnum == EnumREC::REC_WAVEFORM_RESP) return 15;
    if (waveformEnum == EnumREC::REC_WAVEFORM_GAS) return 16;

    return -1;
}


QVector<ECG_DATA_TYPE> Recorder::resampleWave(const QVector<ECG_DATA_TYPE> &src,
                                              int targetLength) const
{
    QVector<ECG_DATA_TYPE> out(targetLength, 0);
    if (src.isEmpty()) return out;

    double ratio = double(src.size()) / targetLength;
    for (int i = 0; i < targetLength; ++i) {
        int idx = qMin(int(i * ratio), src.size() - 1);
        out[i] = src[idx];
    }
    return out;
}


void Recorder::prepareAnnot()
{
    QString tem;
    tem.append(RD_FontOrientation(HORIZONTAL));

    int hr   = _ecg->lastEcgParamResult().heartRate();
    int pvcs = _ecg->lastEcgParamResult().arrPerMinValue()[EnumECG::ECG_ARR_PER_MIN_VALUE_PVC];
    float st = _ecg->lastEcgParamResult().stValue()[EnumECG::ECG_LEAD_I];

    float t1 = _temp->lastTempParamResult().t1();
    float t2 = _temp->lastTempParamResult().t2();
    float dt = _temp->lastTempParamResult().td();

    int nibpSys = _nibp->lastNibpParamResult().sys();
    int nibpDia = _nibp->lastNibpParamResult().dia();
    int nibpMap = _nibp->lastNibpParamResult().map();

    int ibp1Sys = _ibp->lastIBP1ParamResult().sys();
    int ibp1Dia = _ibp->lastIBP2ParamResult().dia();
    int ibp1Map = _ibp->lastIBP1ParamResult().mean();

    int ibp2Sys = _ibp->lastIBP2ParamResult().sys();
    int ibp2Dia = _ibp->lastIBP2ParamResult().dia();
    int ibp2Map = _ibp->lastIBP2ParamResult().mean();

    int spo2 = _spo2->lastSpO2ParamResult().spo2();
    int pr   = _spo2->lastSpO2ParamResult().pr();

    int awrr = _gas->lastGasParamResult().respiratoryrate();
    float etco2 = _gas->lastGasParamResult().expvals_co2();
    float fico2 = _gas->lastGasParamResult().inspvals_co2();

    // ── helper: invalid int values → "--" ──────────────────────────────────
    auto fmtInt = [](int v) -> QString {
        return (v == 9999 || v == 9998) ? "--" : QString::number(v);
    };

    QString nibpStr = QString("%1/%2(%3)")
            .arg(fmtInt(nibpSys))
            .arg(fmtInt(nibpDia))
            .arg(fmtInt(nibpMap));

    QString ibp1Str = QString("%1/%2(%3)")
            .arg(fmtInt(ibp1Sys))
            .arg(fmtInt(ibp1Dia))
            .arg(fmtInt(ibp1Map));

    QString ibp2Str = QString("%1/%2(%3)")
            .arg(fmtInt(ibp2Sys))
            .arg(fmtInt(ibp2Dia))
            .arg(fmtInt(ibp2Map));

    auto fmtFloat = [](float v, int precision = 1) -> QString {
        if (v == 255.0f || v == 9999.0f || v == 9998.0f) {
            return "--";
        }
        return QString::number(v, 'f', precision);
    };

    // ── خط اول: HR، PVCs، ST، دماها، NIBP و EtCO2 ──
    QString line1 = QString("HR:%1  PVCs:%2  ST:%3  T1:%4  T2:%5  DT:%6(C)  NIBP:%7 (mmHg)  EtCO2:%8 (mmHg)")
            .arg(fmtInt(hr))
            .arg(fmtInt(pvcs))
            .arg(fmtFloat(st, 2))
            .arg(fmtFloat(t1, 1))
            .arg(fmtFloat(t2, 1))
            .arg(fmtFloat(dt, 1))
            .arg(nibpStr)
            .arg(fmtFloat(etco2, 1));

    // ── خط دوم: SpO2، PR، IBP1، IBP2، AWRR و FiCO2 ──
    QString line2 = QString("SpO2:%1  PR:%2  IBP1:%3 (mmHg)  IBP2:%4 (mmHg)  AWRR:%5  FiCO2:%6 (mmHg)")
            .arg(fmtInt(spo2))
            .arg(fmtInt(pr))
            .arg(ibp1Str)
            .arg(ibp2Str)
            .arg(fmtInt(awrr))
            .arg(fmtFloat(fico2, 1));

    tem.append(RD_CursorPosition("0", "350"));
    tem.append(RD_SelectDefineTextElement("1", QString::number(line1.length()), line1));

    tem.append(RD_CursorPosition("0", "0"));
    tem.append(RD_SelectDefineTextElement("2", QString::number(line2.length()), line2));

    data_rec.append(QByteArray::fromHex(tem.toLatin1()));
    size += tem.size();
}

// ══════════════════════════════════════════════════════════
//  Build helpers
// ══════════════════════════════════════════════════════════

QByteArray Recorder::buildInfo() const
{
    QString info[11];
    info[10] = _header.date + " " + _header.time + " " + _header.rec_status + _header.rec_type;
    info[9]  = "Bed Number:" + _header.bed_number + ",Speed:" + _header.speed;
    info[8]  = "Rec Time:"   + _header.rec_time;
    info[7]  = "WaveForm 1:"   + _header.trace1;
    info[6]  = "WaveForm 2:"   + _header.trace2;
    info[5]  = "WaveForm 3:"   + _header.trace3;
    info[4]  = "Patient ID:" + _header.patient_id;
    info[3]  = "Name: "      + _header.name;
    info[2]  = "GENDER: " + _header.gender;
    info[1]  = "WEIGHT: "    + _header.weight;
    info[0]  = "HEIGHT:" + _header.height;

    int maxLen = 0;
    for (int i = 0; i < 11; ++i) {
        if (info[i].length() > maxLen)
            maxLen = info[i].length();
    }

    QString tem1;
    for (int x = 0; x < maxLen + 5; ++x) {
        for (int i = 0; i < 11; ++i) {
            if (x < info[i].size() && info[i][x] != QChar())
                tem1.append(info[i][x]);
            else
                tem1.append(QChar(0x20));
        }
    }

    tem1.append(QChar(0x03));
    return tem1.toLatin1();
}

// ══════════════════════════════════════════════════════════
//  Timer / Serial callbacks
// ══════════════════════════════════════════════════════════


void Recorder::Timer_Data_Log_real_timeout()
{
    if (!_PortRecorder.isOpen()) {
        Timer_Data_Log_real.stop();
        return;
    }

    Timer_Data_Log_real.setInterval(60);

    if (con < data_rec.size()) {
        int bytesToSend = qMin(300, int(data_rec.size() - con));
        _PortRecorder.write(data_rec.mid(con, bytesToSend));
        con += bytesToSend;
        return;
    }

    if (!_waveQueue.isEmpty()) {
        int bytesToSend = qMin(500, int(_waveQueue.size()));
        _PortRecorder.write(_waveQueue.left(bytesToSend));
        _waveQueue.remove(0, bytesToSend);
        return;
    }

    if (!_isRecording) {
        QString tem = RD_StopRecording(IMMEDIATE);
        _PortRecorder.write(QByteArray::fromHex(tem.toLatin1()));
        _PortRecorder.flush();

        printEmptyPage();

        // توقف همهٔ تایمرها به جز دوره‌ای اگر توقف دستی نبوده و دوره‌ای فعاله
        Timer_Data_Log_real.stop();
        _delay.stop();
        _delay_readmsg.stop();

        // فقط در توقف دستی، یا اگر کلاً دوره‌ای خاموشه، تایمر دوره‌ای رو متوقف کن
        if (_stopIsManual || _settings.periodicInterval() == EnumREC::REC_PERIODIC_INTERVAL_Off) {
            _periodicTimer.stop();
        }

        sendRecorderStatus();

        // پاکسازی
        data_rec.clear();
        _waveQueue.clear();
        con = 0;
        size = 0;
        first = true;
    }
}



void Recorder::delay_timeout()
{
    if (first)
    {
        first = false;
#if defined(Q_PROCESSOR_ARM)
        QProcess::execute("/bin/sh -c \"raspi-gpio set 10 op\"");
        QProcess::execute("/bin/sh -c \"raspi-gpio set 10 dl\"");
        QProcess::execute("/bin/sh -c \"raspi-gpio set 10 dh\"");
#endif
    }
    else
    {
        _delay.stop();
        Timer_Data_Log_real.start();
    }
}

void Recorder::ReadyReadStatus()
{
    _delay_readmsg.start(1000);
}

void Recorder::delay_readmsg_timeout()
{
    _delay_readmsg.stop();
    rec_msg.clear();
    rec_msg.append(_PortRecorder.readAll());
    qDebug() << rec_msg;
}

// helpers:
QString Recorder::getGainToStr() {
    switch(_gain) {
    case EnumECG::ECG_GAIN_0_25: return "2.5";
    case EnumECG::ECG_GAIN_0_5:  return "5";
    case EnumECG::ECG_GAIN_1:    return "10";
    case EnumECG::ECG_GAIN_2:    return "20";
    case EnumECG::ECG_GAIN_AUTO: return "10";
    case EnumECG::ECG_GAIN_4:    return "40";
    default: return "10";
    }
}

QString Recorder::generateWaveFormName(QString name){
    if(name.contains ("ECG")){
        return  "ECG-" +name.split ("ECG")[1] + "(" + getGainToStr () + " mm/mV" + "," + ecgFilterTypeToString (_ecg->lastEcgSetting ().filter ()) + ")";
    }
    return name;
}

QString Recorder::recPeriodicIntervalToString(const int enumValue){
    return QString(metaREC_PERIODIC_INTERVAL.valueToKey(enumValue))
            .replace("REC_PERIODIC_INTERVAL", "")
            .replace("_", "");
}

QString Recorder::recTimeTypeToString(const int enumValue){
    return QString(metaREC_TIME.valueToKey(enumValue))
            .replace("REC_TIME_", "")
            .replace("_", " ")
            .replace(" ", ".");
}

QString Recorder::ecgFilterTypeToString(const int enumValue){
    return QString(metaECG_FILTER_TYPE.valueToKey(enumValue))
            .replace("ECG_FILTER_", "")
            .replace("_", " ")
            .replace(" ", ".");
}

QString Recorder::ecgSweepTypeToString(const int enumValue)
{
    return QString(metaREC_SWEEP.valueToKey(enumValue))
            .replace("REC_SWEEP_", "")
            .replace("_", " ")
            .replace(" ", ".");
}
QString Recorder::recWaveformTypeToString(const int enumValue)
{
    return QString(metaREC_WAVEFORM.valueToKey(enumValue))
            .replace("REC_WAVEFORM_", "")
            .replace("_", " ")
            .replace(" ", ".");
}

QString Recorder::patientGenderTypeToString(const int enumValue)
{
    return QString(metaPATIENT_GENDER.valueToKey(enumValue))
            .replace("PATIENT_GENDER_", "")
            .replace("_", " ")
            .replace(" ", ".");
}
