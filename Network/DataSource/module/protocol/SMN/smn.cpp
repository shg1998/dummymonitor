#include "smn.h"
#include <QElapsedTimer>
#include <QFile>
#include <QMutexLocker>
#include <QtMath>
#include <limits>
#include "DataSource/network/centrallog.h"

namespace {

// Number of raw samples consumed by one (1 second) packet and the maximum number of raw samples kept
// waiting for the sender. The buffers are trimmed from the oldest side, so the waveform shown on the
// Central can never lag more than ~2.5 s behind the bedside, whatever the source/network speed was.
const int ECG_PER_PACKET  = 400;   // raw 400 Hz -> 200 Hz on the network
const int ECG_READY       = 600;   // samples needed before the first packet (reserve = READY - PER_PACKET)
const int ECG_BUF_MAX     = 1200;
const int SPO2_PER_PACKET = 100;   // raw 100 Hz -> 100 Hz
const int SPO2_BUF_MAX    = 250;
const int RESP_PER_PACKET = 100;   // raw 100 Hz -> 50 Hz
const int RESP_BUF_MAX    = 250;
const int IBP_PER_PACKET  = 200;   // raw 200 Hz -> 100 Hz
const int IBP_BUF_MAX     = 500;
const quint16 IBP_RAW_ZERO = 0x7FFF;   // raw word of 0 mmHg (code 1401)
const quint16 IBP_RAW_NO_SENSOR = 65400;   // from this value on the analog board reports "no sensor"
const double IBP_RAW_PER_MMHG = 32.767;    // raw words of 1 mmHg (Data_16_Cof of the IBP algorithm)
const int GAS_PER_PACKET  = 400;   // raw 400 Hz -> 50 Hz on the network
const int GAS_BUF_MAX     = 1000;

const int SMN_CODE_RTCP   = 360;   // cuff pressure while a NIBP measurement runs, 9999 = measurement finished

const int NIBP_REPEAT_COUNT   = 5;    // the measured values are sent 5 times after each measurement
const int PATIENT_RESEND_SECS = 60;   // patient info is repeated to be safe against a lost packet

// state shared by all SMN instances, protected by SMN::sharedMutex()
bool g_patientDirty = true;
int  g_patientCounter = 0;
int  g_nibpRepeat = 0;
bool g_nibpDone = false;     // a measurement just finished : send "RTCP = 9999" before the values

// diagnostics (written to the Central log every 10 s)
qint64 g_ecgIn = 0, g_spo2In = 0, g_respIn = 0, g_ibpIn = 0;   // samples received from the hardware
int    g_ecgBufMin = 100000, g_ecgBufMax = 0;                  // ECG backlog when a packet was taken
int    g_lastPacketBytes = 0;
int    g_ibpRawMin = 65535, g_ibpRawMax = 0;                     // raw IBP1 samples of the packets
QByteArray g_lastPacket;                                       // last packet (dump when /home/Monitor/central_dump exists)

// module activation (appendix 22 "Active modules packet") : sent at connection, when it changes and every minute
bool g_modulesDirty = true;
int  g_modulesCounter = 0;

// protocol lead order (SMN_ECGLEADTYPE) -> index of the signal buffer (ECG_LEAD_TYPE)
const int kSmnLeadToSignal[12] = {
    ECG_LEAD_I, ECG_LEAD_II, ECG_LEAD_III, ECG_LEAD_V1,
    ECG_LEAD_aVR, ECG_LEAD_aVL, ECG_LEAD_aVF, ECG_LEAD_V2,
    ECG_LEAD_V3, ECG_LEAD_V4, ECG_LEAD_V5, ECG_LEAD_V6
};

int ecgSignalIndex(int smnLead)
{
    if (smnLead < 0 || smnLead >= 12)
        smnLead = 0;
    return kSmnLeadToSignal[smnLead];
}

QByteArray b1(int v)
{
    return QByteArray(1, char(v & 0xFF));
}

QByteArray b2(int v)
{
    QByteArray a;
    a.append(char((v >> 8) & 0xFF));
    a.append(char(v & 0xFF));
    return a;
}

QByteArray b3(int a, int b, int c)
{
    QByteArray r;
    r.append(char(a & 0xFF));
    r.append(char(b & 0xFF));
    r.append(char(c & 0xFF));
    return r;
}

// one micro packet : code(2) len(2) data
void put(QByteArray &d, int code, const QByteArray &data = QByteArray())
{
    d.append(char((code >> 8) & 0xFF));
    d.append(char(code & 0xFF));
    d.append(char((data.size() >> 8) & 0xFF));
    d.append(char(data.size() & 0xFF));
    d.append(data);
}

// X.Y format (X = integer part, Y = first decimal), blank value is 255.0
QByteArray fmtXY(float v, bool blank)
{
    if (blank)
        return b2(0xFF00);
    int x = int(v);
    int y = int(qRound((v - x) * 10.0f));
    if (y >= 10) { x++; y = 0; }
    if (y < 0) y = -y;
    return b2(((x & 0xFF) << 8) | (y & 0xFF));
}

// 2 bytes value, BLANK = 9999
QByteArray val2(int v, bool blank)
{
    return b2(blank ? 9999 : (v & 0xFFFF));
}

template <class T>
void appendCapped(QVector<T> &dst, const QVector<T> &src, int cap)
{
    dst += src;
    if (dst.size() > cap)
        dst.remove(0, dst.size() - cap);
}

template <class T>
void padTo(QVector<T> &v, int count, T fallback)
{
    if (v.size() > count)
        v.resize(count);
    if (v.size() < count) {
        const T fill = v.isEmpty() ? fallback : v.last();
        v.insert(v.size(), count - v.size(), fill);
    }
}

// peak preserving down sampling; same algorithm as findBest(T,sample,DS) (2 output bytes for each window of DS raw samples)
QByteArray peakSamples(QVector<quint8> v, int windows, int ds)
{
    padTo<quint8>(v, windows * ds, 0x7F);

    QByteArray out;
    out.reserve(windows * 2);
    for (int j = 0; j < windows; ++j) {
        int positive = 0;
        int negative = 0;
        int mn = std::numeric_limits<int>::max();
        int mx = std::numeric_limits<int>::lowest();
        for (int i = 0; i < ds; ++i) {
            const int x = v.at(j * ds + i);
            if (mx <= x) { mx = x; positive++; }
            if (mn >= x) { mn = x; negative++; }
        }
        if (positive > negative) {
            out.append(char(mn)); out.append(char(mx));
        } else {
            out.append(char(mx)); out.append(char(mn));
        }
    }
    return out;
}

// average of every 2 raw samples
QVector<int> halfRate(QVector<quint8> v, int rawCount)
{
    padTo<quint8>(v, rawCount, 0x7F);
    QVector<int> out;
    out.reserve(rawCount / 2);
    for (int i = 0; i + 1 < rawCount; i += 2)
        out.append((int(v.at(i)) + int(v.at(i + 1))) / 2);
    return out;
}

QByteArray respSamples(const QVector<quint8> &v)
{
    QByteArray out;
    const QVector<int> half = halfRate(v, RESP_PER_PACKET);
    for (int s : half)
        out.append(char(s));
    return out;
}

// IBP: raw 16 bit words of the analog board (0..65535, zero = IBP_RAW_ZERO), average of every 2 -> 100 samples per second
// No sensor / no data : a flat line in the middle of the scale (the 0x80 of the scaled signal), not the end of the 16 bit range
QByteArray ibpSamples(QVector<quint16> v, int high, int low)
{
    const quint16 flat = quint16(qBound(0, qRound(IBP_RAW_ZERO + (high + low) / 2.0 * IBP_RAW_PER_MMHG), 65535));
    for (quint16 &x : v) {
        if (x >= IBP_RAW_NO_SENSOR)
            x = flat;
    }
    padTo<quint16>(v, IBP_PER_PACKET, flat);

    QByteArray out;
    out.reserve(IBP_PER_PACKET);
    for (int i = 0; i + 1 < IBP_PER_PACKET; i += 2)
        out.append(b2((int(v.at(i)) + int(v.at(i + 1))) / 2));
    return out;
}

// What the Central needs to turn the raw words into mmHg (1401 zero, 1402 coefficient) and the display limits of the signal
// (405 / 406, signed). The values of the Central are not in the document, so they can be changed without a new build :
// /home/Monitor/central_ibp with lines like  zero=32767  cof=100  ulo=300  llo=-50
// ulo / llo (405 / 406) are the FIXED limits of the signal (the full measuring range of the module, -50 .. 300 mmHg as in the
// old bedside firmware), they must NOT follow the display scale : the display scale is only sent in code 1404.
struct IbpTuning
{
    int zero = IBP_RAW_ZERO;
    int cof = 100;
    int ulo = 300;
    int llo = -50;
};

IbpTuning ibpTuning()
{
    static IbpTuning cached;
    static qint64 readAt = 0;
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (now - readAt < 2000)
        return cached;
    readAt = now;

    IbpTuning t;
    QFile file("/home/Monitor/central_ibp");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        const QList<QByteArray> lines = file.readAll().split('\n');
        for (const QByteArray &line : lines) {
            const QList<QByteArray> kv = line.trimmed().split('=');
            if (kv.size() != 2)
                continue;
            bool ok = false;
            const int v = kv.at(1).trimmed().toInt(&ok);
            if (!ok)
                continue;
            const QByteArray key = kv.at(0).trimmed().toLower();
            if (key == "zero")      t.zero = v;
            else if (key == "cof")  t.cof = v;
            else if (key == "ulo")  t.ulo = v;
            else if (key == "llo")  t.llo = v;
        }
    }
    cached = t;
    return t;
}

void validIbpScale(int &high, int &low)
{
    // the values may still be legacy "index" values coming from the first start of the application
    if (high - low < 10 || high > 500 || low < -100) {
        high = 200;     // default scale of the application (IBP label : -20 .. 200)
        low = -20;
    }
}

// SMN lead (protocol order) of a signal buffer index
int signalToSmnLead(int signalIndex)
{
    for (int i = 0; i < 12; ++i) {
        if (kSmnLeadToSignal[i] == signalIndex)
            return i;
    }
    return 0;
}

// The buffer of the selected lead is used while it receives data. A lead that has no data (module that does
// not deliver it) must not stop the packets, so the lead with the most data is sent instead.
int pickEcgIndex(const CentralObject &o)
{
    const int wanted = ecgSignalIndex(o.ecg.lead);
    if (wanted < o.ecg.Signal.size() && o.ecg.Signal.at(wanted).size() >= ECG_PER_PACKET / 4)
        return wanted;
    int best = wanted;
    int bestSize = -1;
    for (int i = 0; i < o.ecg.Signal.size(); ++i) {
        if (o.ecg.Signal.at(i).size() > bestSize) {
            bestSize = o.ecg.Signal.at(i).size();
            best = i;
        }
    }
    return best;
}

// Takes one second of samples out of the buffer.
// The packets are paced by the clock of this device, the samples by the clock of the hardware. When the hardware is a
// little faster than nominal the buffer would grow and the Central would show the waveform later and later (and a slower
// one would make it run dry). So the amount consumed follows the backlog : the second is stretched/squeezed by a few %,
// which is invisible, instead of cutting out pieces.
template <class T>
QVector<T> takePacket(QVector<T> &buf, int perPacket, int reserve, T fallback)
{
    const int available = buf.size();
    int n = available;
    if (available >= perPacket) {
        const int extra = qBound(0, (available - perPacket - reserve) / 4, perPacket / 10);
        n = qMin(available, perPacket + extra);
    }

    QVector<T> out;
    if (n >= perPacket * 3 / 4) {
        out.reserve(perPacket);
        for (int i = 0; i < perPacket; ++i)
            out.append(buf.at(int((qint64(i) * n) / perPacket)));
    } else {
        out = buf.mid(0, n);
        padTo<T>(out, perPacket, fallback);
    }
    buf.remove(0, n);
    return out;
}

// ---- alarm limits (codes 500-525) -------------------------------------------------------------------------------

int limitByte(float v)
{
    return qBound(0, qRound(v), 255);
}

// 2 bytes high, 2 bytes low
QByteArray limit16(const CentralObject_Limit &l)
{
    return b2(qBound(0, qRound(l.high), 9998)) + b2(qBound(0, qRound(l.low), 9998));
}

// X.Y high, X.Y low
QByteArray limitXY(const CentralObject_Limit &l)
{
    return fmtXY(l.high, false) + fmtXY(l.low, false);
}

// sign, 2 bytes high, sign, 2 bytes low (sign 1 = negative)
QByteArray limitSigned(const CentralObject_Limit &l)
{
    const int h = qRound(l.high);
    const int lo = qRound(l.low);
    QByteArray d;
    d.append(char(h < 0 ? 1 : 0));
    d.append(b2(qAbs(h)));
    d.append(char(lo < 0 ? 1 : 0));
    d.append(b2(qAbs(lo)));
    return d;
}

// code 213 : alarm of a parameter on/off + level
void putAlarmOnOff(QByteArray &d, int paramCode, const CentralObject_Limit &l)
{
    QByteArray data = b2(paramCode);
    data.append(char(l.enabled ? qBound(1, l.level, 3) : 0));
    put(d, SMN_SETTING_ALARM_ONOFF, data);
}

// Code 600 "Unit Module Select" (pSMN appendix 1 + 22) : ONE byte, valid for the module whose code (1300 / 1400 / 1500 / 1800)
// was sent before it :  NIBP 0 mmHg 1 kPa ; IBP 0 mmHg 1 kPa 2 cmH2O ; GAS 0 mmHg 1 kPa 2 %V ; TEMP 0 F 1 C
// The codes 601..620 of the table are only the names of the units, they carry no length and are NOT sent.
// Everything that is not a gas value is kept by the application in mmHg / C (it converts only to show it), so that is what is sent.
const int UNIT_SELECT_MMHG   = 0;
const int UNIT_SELECT_TEMP_C = 1;

void putUnit(QByteArray &d, int unitSelect)
{
    put(d, SMN_UNIT_MODULE_SELECT, b1(unitSelect));
}

// GAS_CO2_UNIT of the application (0 %V, 1 mmHg, 2 kPa) -> value of code 600 for the GAS module (0 mmHg, 1 kPa, 2 %V)
int gasUnitSelect(int gasUnit)
{
    switch (gasUnit) {
    case 0:  return 2;      // %V
    case 2:  return 1;      // kPa
    default: return 0;      // mmHg
    }
}

void appendLimits(QByteArray &d, const CentralObject &o)
{
    const CentralObject_Limit &hr = o.limit[SMN_LIMIT_HR];
    if (hr.valid) {
        putAlarmOnOff(d, SMN_PARAMETER_HR, hr);
        if (hr.high <= 255 && hr.low <= 255)
            put(d, SMN_ALARM_HR, b1(limitByte(hr.high)) + b1(limitByte(hr.low)));
        else
            put(d, SMN_ALARM_HR, limit16(hr));
    } else {
        // nothing received yet : the former default (alarm on, 150 / 50)
        put(d, SMN_SETTING_ALARM_ONOFF, QByteArray::fromHex("012C01"));
        put(d, SMN_ALARM_HR, QByteArray::fromHex("9632"));
    }

    const CentralObject_Limit &spo2 = o.limit[SMN_LIMIT_SPO2];
    if (spo2.valid) {
        putAlarmOnOff(d, SMN_PARAMETER_SPO2, spo2);
        put(d, SMN_ALARM_SPO2, b1(limitByte(spo2.high)) + b1(limitByte(spo2.low)));
    }

    const CentralObject_Limit &rr = o.limit[SMN_LIMIT_RR];
    if (rr.valid) {
        putAlarmOnOff(d, SMN_PARAMETER_RR, rr);
        put(d, SMN_ALARM_RR, b1(limitByte(rr.high)) + b1(limitByte(rr.low)));
        if (rr.extra > 0)
            put(d, SMN_ALARM_APNEA, b1(limitByte(rr.extra)));
    }

    // temperature : module, channel, unit, limits
    const CentralObject_Limit *t[2] = { &o.limit[SMN_LIMIT_T1], &o.limit[SMN_LIMIT_T2] };
    if (t[0]->valid || t[1]->valid || o.limit[SMN_LIMIT_DT].valid)
        put(d, SMN_TEMP_MODULE);
    for (int ch = 0; ch < 2; ++ch) {
        if (!t[ch]->valid)
            continue;
        put(d, SMN_GENERAL_CHANNEL_NUMBER, b1(ch + 1));
        putUnit(d, UNIT_SELECT_TEMP_C);
        putAlarmOnOff(d, SMN_PARAMETER_TEMPERATURE, *t[ch]);
        put(d, SMN_ALARM_TEMP, limitXY(*t[ch]));
    }
    if (o.limit[SMN_LIMIT_DT].valid) {
        putUnit(d, UNIT_SELECT_TEMP_C);
        put(d, SMN_ALARM_DT, limitXY(o.limit[SMN_LIMIT_DT]));
    }

    // NIBP : module, unit, limits
    if (o.limit[SMN_LIMIT_NIBP_SYS].valid) {
        put(d, SMN_NIBP_MODULE);
        putUnit(d, UNIT_SELECT_MMHG);
        putAlarmOnOff(d, SMN_PARAMETER_NIBP_SYS, o.limit[SMN_LIMIT_NIBP_SYS]);
        putAlarmOnOff(d, SMN_PARAMETER_NIBP_DIA, o.limit[SMN_LIMIT_NIBP_DIA]);
        putAlarmOnOff(d, SMN_PARAMETER_NIBP_MAP, o.limit[SMN_LIMIT_NIBP_MAP]);
        put(d, SMN_ALARM_NIBP_SYS, limit16(o.limit[SMN_LIMIT_NIBP_SYS]));
        put(d, SMN_ALARM_NIBP_DIA, limit16(o.limit[SMN_LIMIT_NIBP_DIA]));
        put(d, SMN_ALARM_NIBP_MAP, limit16(o.limit[SMN_LIMIT_NIBP_MAP]));
    }

    // IBP : module, channel, unit, limits
    if (o.limit[SMN_LIMIT_IBP1_SYS].valid || o.limit[SMN_LIMIT_IBP2_SYS].valid)
        put(d, SMN_IBP_MODULE);
    for (int ch = 0; ch < 2; ++ch) {
        const CentralObject_Limit &sys = o.limit[SMN_LIMIT_IBP1_SYS + ch * 3];
        const CentralObject_Limit &dia = o.limit[SMN_LIMIT_IBP1_DIA + ch * 3];
        const CentralObject_Limit &map = o.limit[SMN_LIMIT_IBP1_MAP + ch * 3];
        if (!sys.valid)
            continue;
        put(d, SMN_GENERAL_CHANNEL_NUMBER, b1(ch + 1));
        putUnit(d, UNIT_SELECT_MMHG);
        putAlarmOnOff(d, SMN_PARAMETER_IBP_SYS, sys);
        putAlarmOnOff(d, SMN_PARAMETER_IBP_DIA, dia);
        putAlarmOnOff(d, SMN_PARAMETER_IBP_MAP, map);
        put(d, SMN_ALARM_IBP_SYS, limitSigned(sys));
        put(d, SMN_ALARM_IBP_DIA, limitSigned(dia));
        put(d, SMN_ALARM_IBP_MAP, limitSigned(map));
    }

    // gas : module, unit, limits (the limits are in the unit of the gas setting)
    if (o.gas.active) {
        const CentralObject_Limit &et = o.limit[SMN_LIMIT_ETCO2];
        const CentralObject_Limit &fi = o.limit[SMN_LIMIT_FICO2];
        const CentralObject_Limit &aw = o.limit[SMN_LIMIT_AWRR];
        if (et.valid || fi.valid || aw.valid) {
            put(d, SMN_CO2_MODULE);
            putUnit(d, gasUnitSelect(o.gas.unit));
        }
        if (et.valid) {
            putAlarmOnOff(d, SMN_PARAMETER_ETCO2, et);
            put(d, SMN_ALARM_ETCO2, limitXY(et));
        }
        if (fi.valid) {
            putAlarmOnOff(d, SMN_PARAMETER_FICO2, fi);
            put(d, SMN_ALARM_FICO2, limitXY(fi));
        }
        if (aw.valid) {
            putAlarmOnOff(d, SMN_PARAMETER_AWRR, aw);
            put(d, SMN_ALARM_AWRR, b1(limitByte(aw.high)) + b1(limitByte(aw.low)));
            if (aw.extra > 0)
                put(d, SMN_ALARM_APNEA, b1(limitByte(aw.extra)));
        }
    }
}

// The settings are repeated in every packet (like the old bedside does) and the Central reacts when one of them is
// different from the previous packet. So a setting section must be byte-identical from packet to packet unless the
// user changed something. This logs every section that changed, so an unexpected change is easy to find.
void noteSettingSection(const char *name, const QByteArray &now)
{
    static QMap<QByteArray, QByteArray> last;
    const QByteArray key(name);
    const auto it = last.constFind(key);
    if (it != last.constEnd() && it.value() != now)
        centralLog(QString("SETTING CHANGED %1 : %2 -> %3")
                   .arg(QString::fromLatin1(name), QString::fromLatin1(it.value().toHex()), QString::fromLatin1(now.toHex())));
    last[key] = now;
}

} // namespace

QMutex &SMN::sharedMutex()
{
    static QMutex m;
    return m;
}

SMN::SMN(QObject *parent) :
    QObject(parent),
    mutex(sharedMutex())
{
    _working =false;
    _abort = false;
    contfile = 0;
    HostToSmn_CheckSum = 0;

    seq = (char)0xb0;

    QMutexLocker locker(&mutex);
    if (_CObject->ecg.Signal.size() < ECG_LEAD_NUM_SIZE)
        _CObject->ecg.Signal.resize (ECG_LEAD_NUM_SIZE);
}

SMN::~SMN()
{

}

void SMN::requestWork()
{
    mutex.lock();
    _working = true;
    _abort = false;
    qDebug()<<"Request worker start in Thread "<<thread()->currentThreadId();
    mutex.unlock();

    removeAll ();

    // a new Central connection : it needs the patient info and the last NIBP measurement
    mutex.lock();
    g_patientDirty = true;
    g_patientCounter = 0;
    g_modulesDirty = true;
    if (_CObject->nibp.sys > 0 && _CObject->nibp.dia > 0)
        g_nibpRepeat = NIBP_REPEAT_COUNT;
    mutex.unlock();

    emit workRequested();
}

void SMN::abort()
{
    mutex.lock();
    if (_working) {
        _abort = true;
        qDebug()<<"Request worker aborting in Thread "<<thread()->currentThreadId();
    }
    mutex.unlock();
}

void SMN::getSMN_ECG(const CentralObject_ECG& value)
{
    QMutexLocker locker(&mutex);
    const int count = qMin(int(ECG_LEAD_NUM_SIZE), int(value.Signal.size()));
    for (int i = 0; i < count; i++) {
        if (!value.Signal[i].isEmpty()) {
            appendCapped<ECG_DATA_TYPE>(_CObject->ecg.Signal[i], value.Signal[i], ECG_BUF_MAX);
            if (i == ecgSignalIndex(_CObject->ecg.lead))
                g_ecgIn += value.Signal[i].size();
        }
    }
    _CObject->ecg.heartRate = value.heartRate;
    _CObject->ecg.pvc = value.pvc;
    _CObject->ecg.stValue = value.stValue;
    _CObject->ecg.gain = value.gain;
    _CObject->ecg.lead = value.lead;
    _CObject->ecg.filter = value.filter;
    _CObject->ecg.wire = value.wire;
    _CObject->ecg.sweep = value.sweep;
}

void SMN::getSMN_SPO2(const CentralObject_SPO2& value)
{
    QMutexLocker locker(&mutex);
    if (!value.Signal.isEmpty()) {
        appendCapped<SPO2_DATA_TYPE>(_CObject->spo2.Signal, value.Signal, SPO2_BUF_MAX);
        g_spo2In += value.Signal.size();
    }
    _CObject->spo2.spo2 = value.spo2;
    _CObject->spo2.pi = value.pi;
    _CObject->spo2.pr = value.pr;
    _CObject->spo2.pvi = value.pvi;
    _CObject->spo2.sweep = value.sweep;
}

void SMN::getSMN_NIBP(const CentralObject_NIBP& value)
{
    QMutexLocker locker(&mutex);
    const bool valid = value.sys > 0 && value.dia > 0;
    const bool changed = value.sys != _CObject->nibp.sys ||
                         value.dia != _CObject->nibp.dia ||
                         value.map != _CObject->nibp.map ||
                         value.pulse != _CObject->nibp.pulse;
    _CObject->nibp.dia = value.dia;
    _CObject->nibp.map = value.map;
    _CObject->nibp.sys = value.sys;
    _CObject->nibp.pulse = value.pulse;
    // a new measurement : the values are sent 5 times (pSMN appendix 16)
    if (valid && changed) {
        g_nibpRepeat = NIBP_REPEAT_COUNT;
        g_nibpDone = true;
    }
}

void SMN::getSMN_Resp(const CentralObject_RESP& value)
{
    QMutexLocker locker(&mutex);
    if (!value.Signal.isEmpty()) {
        appendCapped<RESP_DATA_TYPE>(_CObject->resp.Signal, value.Signal, RESP_BUF_MAX);
        g_respIn += value.Signal.size();
    }
    _CObject->resp.respRate = value.respRate;
    _CObject->resp.apnea = value.apnea;
    _CObject->resp.gain = value.gain;
    _CObject->resp.lead = value.lead;
    _CObject->resp.sweep = value.sweep;
}

void SMN::getSMN_TEMP(const CentralObject_TEMP& value)
{
    QMutexLocker locker(&mutex);
    _CObject->temp.t1 = value.t1;
    _CObject->temp.t2 = value.t2;
}

void SMN::getSMN_IBP(const CentralObject_IBP& value,int chanel)
{
    QMutexLocker locker(&mutex);
    CentralObject_IBP *ibp = nullptr;
    switch (chanel) {
    case 1: ibp = &_CObject->ibp1; break;
    case 2: ibp = &_CObject->ibp2; break;
    case 3: ibp = &_CObject->ibp3; break;
    case 4: ibp = &_CObject->ibp4; break;
    default: return;
    }
    ibp->dia = value.dia;
    ibp->map = value.map;
    ibp->sys = value.sys;
}

void SMN::getSMN_IBP_SIGNAL(const QVector<quint8> &signal, int chanel)
{
    if (signal.isEmpty())
        return;
    QMutexLocker locker(&mutex);
    CentralObject_IBP *ibp = nullptr;
    switch (chanel) {
    case 1: ibp = &_CObject->ibp1; break;
    case 2: ibp = &_CObject->ibp2; break;
    case 3: ibp = &_CObject->ibp3; break;
    case 4: ibp = &_CObject->ibp4; break;
    default: return;
    }
    appendCapped<quint8>(ibp->Signal, signal, IBP_BUF_MAX);
}

void SMN::getSMN_IBP_RAW(const QVector<quint16> &signal, int chanel)
{
    if (signal.isEmpty())
        return;
    QMutexLocker locker(&mutex);
    CentralObject_IBP *ibp = nullptr;
    switch (chanel) {
    case 1: ibp = &_CObject->ibp1; break;
    case 2: ibp = &_CObject->ibp2; break;
    case 3: ibp = &_CObject->ibp3; break;
    case 4: ibp = &_CObject->ibp4; break;
    default: return;
    }
    appendCapped<quint16>(ibp->Raw, signal, IBP_BUF_MAX);
    if (chanel == 1)
        g_ibpIn += signal.size();
}

void SMN::getSMN_IBP_SETTING(int chanel, int highScale, int lowScale, int label, bool active)
{
    QMutexLocker locker(&mutex);
    CentralObject_IBP *ibp = nullptr;
    switch (chanel) {
    case 1: ibp = &_CObject->ibp1; break;
    case 2: ibp = &_CObject->ibp2; break;
    case 3: ibp = &_CObject->ibp3; break;
    case 4: ibp = &_CObject->ibp4; break;
    default: return;
    }
    ibp->highScale = highScale;
    ibp->lowScale = lowScale;
    ibp->label = label;
    if (ibp->active != active)
        g_modulesDirty = true;
    ibp->active = active;
}

void SMN::getSMN_LIMIT(int id, float high, float low, bool enabled, int level, int extra)
{
    if (id < 0 || id >= SMN_LIMIT_COUNT)
        return;
    QMutexLocker locker(&mutex);
    CentralObject_Limit &l = _CObject->limit[id];
    l.valid = true;
    l.high = high;
    l.low = low;
    l.enabled = enabled;
    l.level = level;
    l.extra = extra;
}

void SMN::getSMN_GAS(const CentralObject_GAS& value)
{
    QMutexLocker locker(&mutex);
    if (!value.Signal.isEmpty())
        appendCapped<quint8>(_CObject->gas.Signal, value.Signal, GAS_BUF_MAX);
    if (_CObject->gas.active != value.active)
        g_modulesDirty = true;
    _CObject->gas.active = value.active;
    _CObject->gas.connected = value.connected;
    _CObject->gas.etco2 = value.etco2;
    _CObject->gas.fico2 = value.fico2;
    _CObject->gas.awrr = value.awrr;
    _CObject->gas.unit = value.unit;
    _CObject->gas.scale = value.scale;
    _CObject->gas.apnea = value.apnea;
}

void SMN::getSMN_NIBP_RTCP(int pressure)
{
    QMutexLocker locker(&mutex);
    _CObject->nibpRtcp = pressure;
    _CObject->nibpRtcpAt = QDateTime::currentMSecsSinceEpoch();
}

void SMN::getSMN_ALARM(const CentralObject_Alarm& value)
{
    QMutexLocker locker(&mutex);
    _CObject->alarm.list = value.list;
}

void SMN::getSMN_PATIENT(const CentralObject_Patient& value)
{
    QMutexLocker locker(&mutex);
    _CObject->patient = value;
    g_patientDirty = true;
}

void SMN::resendPatient()
{
    QMutexLocker locker(&mutex);
    g_patientDirty = true;
}

QByteArray SMN::SMNPacket()
{
    // everything is built from a snapshot, so the (slow) building never blocks the producers
    CentralObject snap;
    bool sendPatient = false;
    bool sendNibp = false;
    // exactly one second of every signal, taken out of the buffers
    QVector<quint8> ecgOut, spo2Out, respOut, gasOut;
    QVector<quint16> ibpOut[2];
    int ecgLead = 0;
    bool sendRtcpDone = false;
    bool sendModules = false;
    int rtcpPressure = -1;
    {
        QMutexLocker locker(&mutex);

        const int ecgIdx = pickEcgIndex(*_CObject);
        // The lead that is announced (1001 / 1011) is the SETTING, not the buffer that happens to be sent : when the buffer
        // of the selected lead is momentarily short, pickEcgIndex() takes another one, and announcing that would make
        // the lead flip from packet to packet (the Central treats every change as a new setting).
        ecgLead = qBound(0, _CObject->ecg.lead, 11);
        if (ecgIdx < _CObject->ecg.Signal.size()) {
            const int before = _CObject->ecg.Signal.at(ecgIdx).size();
            g_ecgBufMin = qMin(g_ecgBufMin, before);
            g_ecgBufMax = qMax(g_ecgBufMax, before);
            ecgOut = takePacket<quint8>(_CObject->ecg.Signal[ecgIdx], ECG_PER_PACKET, ECG_READY - ECG_PER_PACKET, 0x7F);
            const int consumed = before - _CObject->ecg.Signal.at(ecgIdx).size();
            // the other leads advance together, so a lead switch never shows old samples
            for (int i = 0; i < _CObject->ecg.Signal.size(); ++i) {
                if (i != ecgIdx)
                    _CObject->ecg.Signal[i].remove(0, qMin(int(_CObject->ecg.Signal.at(i).size()), consumed));
            }
        } else {
            ecgOut = QVector<quint8>(ECG_PER_PACKET, 0x7F);
        }
        spo2Out = takePacket<quint8>(_CObject->spo2.Signal, SPO2_PER_PACKET, 50, 0x7F);
        respOut = takePacket<quint8>(_CObject->resp.Signal, RESP_PER_PACKET, 50, 0x7F);
        ibpOut[0] = takePacket<quint16>(_CObject->ibp1.Raw, IBP_PER_PACKET, 100, IBP_RAW_ZERO);
        ibpOut[1] = takePacket<quint16>(_CObject->ibp2.Raw, IBP_PER_PACKET, 100, IBP_RAW_ZERO);
        for (quint16 raw : ibpOut[0]) {
            g_ibpRawMin = qMin(g_ibpRawMin, int(raw));
            g_ibpRawMax = qMax(g_ibpRawMax, int(raw));
        }
        gasOut = takePacket<quint8>(_CObject->gas.Signal, GAS_PER_PACKET, 200, 0);

        // NIBP : cuff pressure while measuring, then "9999" when the measurement is finished
        if (_CObject->nibpRtcp >= 0 && QDateTime::currentMSecsSinceEpoch() - _CObject->nibpRtcpAt < 3000)
            rtcpPressure = _CObject->nibpRtcp;
        if (g_nibpDone) {
            sendRtcpDone = true;
            g_nibpDone = false;
            _CObject->nibpRtcp = -1;
            rtcpPressure = -1;
        }

        snap = *_CObject;

        if (g_modulesDirty || ++g_modulesCounter >= PATIENT_RESEND_SECS) {
            sendModules = true;
            g_modulesDirty = false;
            g_modulesCounter = 0;
        }
        if (++g_patientCounter >= PATIENT_RESEND_SECS) {
            g_patientCounter = 0;
            g_patientDirty = true;
        }
        if (g_patientDirty && snap.patient.valid) {
            sendPatient = true;
            g_patientDirty = false;
        }
        if (g_nibpRepeat > 0) {
            sendNibp = snap.nibp.sys > 0 && snap.nibp.dia > 0;
            g_nibpRepeat--;
        }
    }

    HostToSmn_CheckSum=0;
    QByteArray datagram;

    //*** General

    //109
    put(datagram, SMN_GENERAL_NUMBER_SUBSYSTEM, b1(2));

    //111
    {
        QByteArray s;
        s.append(char(0));
        s.append(seq);
        put(datagram, SMN_GENERAL_COUNTER_TCP, s);
    }

    //102
    put(datagram, SMN_GENERAL_CHANNEL_NUMBER, b1(1));

    //*** Setting

    //214
    put(datagram, SMN_SETTING_SYSTEM_MODE, b1(snap.patient.mode));

    //202
    put(datagram, SMN_SETTING_DEVICE_MODEL, b1(0x29));

    //213 / 500-525 : alarm on/off and limits, see appendLimits()

    //217
    for (int i = 0; i < snap.alarm.list.count(); ++i) {
        const QMap<int, int> &a = snap.alarm.list.at(i);
        QByteArray d = b2(a.value(0, 0));
        d.append(char(a.value(1, 0) & 0xFF));
        put(datagram, SMN_SETTING_ADJUSTED_ALARM, d);
    }

    //223
    put(datagram, SMN_SETTING_HR_SOURCE, QByteArray::fromHex("0101"));

    //1400 / 1500 + 229 : which modules are active (IBP : 0 off, 1 channels 1-2 ; gas : 0 off, 1 CO2)
    if (sendModules) {
        const bool ibpOn = snap.ibp1.active || snap.ibp2.active;
        put(datagram, SMN_IBP_MODULE);
        put(datagram, SMN_SETTING_MODULE_ACTIVATION, b1(ibpOn ? 1 : 0));
        put(datagram, SMN_CO2_MODULE);
        put(datagram, SMN_SETTING_MODULE_ACTIVATION, b1(snap.gas.active ? 1 : 0));
    }

    //*** Patient info (on connection and when it changes)
    if (sendPatient) {
        const CentralObject_Patient &p = snap.patient;
        //201
        put(datagram, SMN_SETTING_BED_NO, b1(p.bedNo));
        //200
        if (!p.name.trimmed().isEmpty())
            put(datagram, SMN_SETTING_PATIENT_NAME, p.name.trimmed().toLatin1());
        //204
        if (!p.id.trimmed().isEmpty())
            put(datagram, SMN_SETTING_PATIENT_ID, p.id.trimmed().toLatin1());
        //207
        put(datagram, SMN_SETTING_PATIENT_GENDER, b1(p.gender));
        //215
        if (p.birthYear > 0) {
            QByteArray d = b2(p.birthYear);
            d.append(char(p.birthMonth & 0xFF));
            d.append(char(p.birthDay & 0xFF));
            put(datagram, SMN_SETTING_BIRTHDAY, d);
        }
        //208
        if (p.weight > 0)
            put(datagram, SMN_SETTING_PATIENT_WEIGHT, fmtXY(p.weight, false));
        //209
        if (p.height > 0)
            put(datagram, SMN_SETTING_PATIENT_HEIGHT, b1(p.height));
    }

    //*** Parameters

    //300
    put(datagram, SMN_PARAMETER_HR, val2(snap.ecg.heartRate, snap.ecg.heartRate <= 0));

    //326
    put(datagram, SMN_PARAMETER_PVC, b1(snap.ecg.pvc));

    //327 (blank)
    put(datagram, SMN_PARAMETER_ST, b3(0x32, 0, 0));

    //335-346 : ST value of every lead * 100 (mV), protocol order I, II, III, aVR, aVF, aVL, V1..V6
    if (snap.ecg.stValue.size() == ECG_LEAD_NUM_SIZE) {
        static const int stOrder[12] = {
            ECG_LEAD_I, ECG_LEAD_II, ECG_LEAD_III, ECG_LEAD_aVR, ECG_LEAD_aVF, ECG_LEAD_aVL,
            ECG_LEAD_V1, ECG_LEAD_V2, ECG_LEAD_V3, ECG_LEAD_V4, ECG_LEAD_V5, ECG_LEAD_V6
        };
        for (int i = 0; i < 12; ++i) {
            const int v = snap.ecg.stValue.at(stOrder[i]);
            put(datagram, SMN_PARAMETER_MULTI_ST_LEAD_I + i, b2(v == 9999 ? 9999 : (v & 0xFFFF)));
        }
    }

    //303
    const bool spo2Valid = snap.spo2.spo2 > 0 && snap.spo2.spo2 <= 100;
    put(datagram, SMN_PARAMETER_SPO2, b1(spo2Valid ? qRound(snap.spo2.spo2) : 255));

    //301
    put(datagram, SMN_PARAMETER_PR, val2(qRound(snap.spo2.pr), snap.spo2.pr <= 0 || snap.spo2.pr > 9000));

    //328
    put(datagram, SMN_PARAMETER_PI, fmtXY(snap.spo2.pi, !spo2Valid || snap.spo2.pi <= 0 || snap.spo2.pi > 20));

    //329
    put(datagram, SMN_PARAMETER_PVI, b1((spo2Valid && snap.spo2.pvi > 0 && snap.spo2.pvi <= 100) ? qRound(snap.spo2.pvi) : 255));

    //302
    put(datagram, SMN_PARAMETER_RR, b1((snap.resp.respRate > 0 && snap.resp.respRate < 254) ? snap.resp.respRate : RESP_BLANK_NUMBER));

    //temperature : module, channel, unit, value (the application keeps the temperature in C and converts it only to show it)
    {
        const float t[2] = { snap.temp.t1, snap.temp.t2 };
        //1300
        put(datagram, SMN_TEMP_MODULE);
        for (int ch = 0; ch < 2; ++ch) {
            put(datagram, SMN_GENERAL_CHANNEL_NUMBER, b1(ch + 1));
            putUnit(datagram, UNIT_SELECT_TEMP_C);
            put(datagram, SMN_PARAMETER_TEMPERATURE, fmtXY(t[ch], t[ch] <= 0 || t[ch] > 50));
        }
    }

    //NIBP cuff pressure while a measurement runs / "finished" (pSMN appendix 16)
    if (rtcpPressure >= 0)
        put(datagram, SMN_CODE_RTCP, b2(rtcpPressure));
    if (sendRtcpDone)
        put(datagram, SMN_CODE_RTCP, b2(9999));

    //NIBP (only after a measurement, see pSMN appendix 16)
    //(the application shows "--" for 0, so an empty value must be BLANK on the Central too, never 0)
    if (sendNibp) {
        //1800
        put(datagram, SMN_NIBP_MODULE);
        putUnit(datagram, UNIT_SELECT_MMHG);
        put(datagram, SMN_PARAMETER_NIBP_SYS, val2(snap.nibp.sys, snap.nibp.sys <= 0 || snap.nibp.sys >= 9998));
        put(datagram, SMN_PARAMETER_NIBP_DIA, val2(snap.nibp.dia, snap.nibp.dia <= 0 || snap.nibp.dia >= 9998));
        put(datagram, SMN_PARAMETER_NIBP_MAP, val2(snap.nibp.map, snap.nibp.map <= 0 || snap.nibp.map >= 9998));
        put(datagram, SMN_PARAMETER_NIBP_PULSE, b1((snap.nibp.pulse > 0 && snap.nibp.pulse < 240) ? snap.nibp.pulse : 255));
    }

    //1400
    put(datagram, SMN_IBP_MODULE);

    //IBP parameters : channel, unit, sys, dia, map (mmHg ; the application converts only to show it)
    //IBP_BLANK_NUMBER 9999 / IBP_INVALID_NUMBER 9998 are both "--" in the application, both are sent as BLANK
    const CentralObject_IBP *ibps[2] = { &snap.ibp1, &snap.ibp2 };
    for (int ch = 0; ch < 2; ++ch) {
        const CentralObject_IBP &ibp = *ibps[ch];
        const bool none = ibp.sys == 0 && ibp.dia == 0 && ibp.map == 0;
        put(datagram, SMN_GENERAL_CHANNEL_NUMBER, b1(ch + 1));
        putUnit(datagram, UNIT_SELECT_MMHG);
        put(datagram, SMN_PARAMETER_IBP_SYS, val2(ibp.sys, none || ibp.sys >= 9998));
        put(datagram, SMN_PARAMETER_IBP_DIA, val2(ibp.dia, none || ibp.dia >= 9998));
        put(datagram, SMN_PARAMETER_IBP_MAP, val2(ibp.map, none || ibp.map >= 9998));
    }

    //gas : module, unit, EtCO2 (313), AWRR (312), FiCO2 (314) in the unit of the gas setting. 255 = invalid / no module
    //the application shows "--" for every gas value while the sensor is not connected
    {
        const CentralObject_GAS &g = snap.gas;
        const bool gasOk = g.active && g.connected;
        //Exactly the sequence of the old bedside, which the Central displays correctly : module (1500), unit (600, one byte),
        //scale (1501 : low, high in that unit), then the values. The Central has to know the unit BEFORE it reads EtCO2 / FiCO2.
        //The codes 1502 / 1503 / 1504 are NOT sent : the old bedside never sent them, and a 1502 whose unit number the Central
        //does not know (3 for %V is only in the table, not in the examples) overwrites the unit of the 600 with mmHg.
        //1500
        put(datagram, SMN_CO2_MODULE);
        //600 : 0 mmHg, 1 kPa, 2 %V
        putUnit(datagram, gasUnitSelect(g.unit));
        //1501 : low, high of the waveform in the unit above (the old bedside sent them in mmHg, 2 bytes)
        if (g.active && g.scale > 0)
            put(datagram, SMN_CO2_SCALE, b1(0) + b1(g.scale));
        const bool etBlank = !gasOk || g.etco2 >= 254 || g.etco2 < 0;
        const bool fiBlank = !gasOk || g.fico2 >= 254 || g.fico2 < 0;
        put(datagram, SMN_PARAMETER_ETCO2, fmtXY(g.etco2, etBlank));
        put(datagram, SMN_PARAMETER_AWRR, b1((gasOk && g.awrr < 254) ? g.awrr : 255));
        put(datagram, SMN_PARAMETER_FICO2, fmtXY(g.fico2, fiBlank));
    }


    //*** Signals

    //ECG : 400 raw samples -> 200 samples/s
    {

        //401
        put(datagram, SMN_SIGNAL_SAMPLE_RATE, QByteArray::fromHex("00C80000"));
        //405
        put(datagram, SMN_SIGNAL_UPPER_LIMIT, QByteArray::fromHex("00FF"));
        //406
        put(datagram, SMN_SIGNAL_LOWER_LIMIT, QByteArray::fromHex("0000"));
        //407
        put(datagram, SMN_SIGNAL_SPECIFIES_NUMBER_BYTES, b1(1));
        //408
        put(datagram, SMN_SIGNAL_ECG, peakSamples(ecgOut, ECG_PER_PACKET / 4, 4));
    }

    //RESP : 100 raw samples -> 50 samples/s
    //401
    put(datagram, SMN_SIGNAL_SAMPLE_RATE, QByteArray::fromHex("00320000"));
    //405
    put(datagram, SMN_SIGNAL_UPPER_LIMIT, QByteArray::fromHex("00FF"));
    //406
    put(datagram, SMN_SIGNAL_LOWER_LIMIT, QByteArray::fromHex("0000"));
    //407
    put(datagram, SMN_SIGNAL_SPECIFIES_NUMBER_BYTES, b1(1));
    //409
    put(datagram, SMN_SIGNAL_RESP, respSamples(respOut));

    //SPO2 : 100 raw samples -> 100 samples/s
    //401
    put(datagram, SMN_SIGNAL_SAMPLE_RATE, QByteArray::fromHex("00640000"));
    //405
    put(datagram, SMN_SIGNAL_UPPER_LIMIT, QByteArray::fromHex("00FF"));
    //406
    put(datagram, SMN_SIGNAL_LOWER_LIMIT, QByteArray::fromHex("0000"));
    //407
    put(datagram, SMN_SIGNAL_SPECIFIES_NUMBER_BYTES, b1(1));
    //410
    put(datagram, SMN_SIGNAL_SPO2, peakSamples(spo2Out, SPO2_PER_PACKET / 2, 2));

    //332
    put(datagram, SMN_PARAMETER_SPMET, QByteArray::fromHex("FF00"));
    //331
    put(datagram, SMN_PARAMETER_SPCO, QByteArray::fromHex("FF00"));
    //330
    put(datagram, SMN_PARAMETER_SPOC, QByteArray::fromHex("FF00"));
    //333
    put(datagram, SMN_PARAMETER_SPHB, QByteArray::fromHex("FF00"));

    const IbpTuning tune = ibpTuning();

    //IBP : raw 16 bit words of the analog board, 200 -> 100 samples/s.
    //The order is the one of the old bedside (Network.cpp, updateRTSendState) : the module code first, then for every channel
    //  102, 1401 zero, 1402 coefficient, 401, 405, 406, 407, 1403 label, 1404 scale, 411 signal
    //The Central needs the zero / coefficient / scale of a channel in front of its signal and inside the IBP module context
    //(a 1400 after the 102 of a channel moves the following codes to another channel).
    //1400
    put(datagram, SMN_IBP_MODULE);
    for (int ch = 0; ch < 2; ++ch) {
        const CentralObject_IBP &ibp = *ibps[ch];
        int high = ibp.highScale;
        int low = ibp.lowScale;
        validIbpScale(high, low);

        const int ibpSettingStart = datagram.size();
        //102
        put(datagram, SMN_GENERAL_CHANNEL_NUMBER, b1(ch + 1));
        //1401
        put(datagram, SMN_IBP_ZERO, b2(tune.zero & 0xFFFF));
        //1402
        put(datagram, SMN_IBP_COF, b1(tune.cof & 0xFF));
        //401
        put(datagram, SMN_SIGNAL_SAMPLE_RATE, QByteArray::fromHex("00640000"));
        //405 / 406 : fixed limits of the signal (signed), NOT the display scale
        put(datagram, SMN_SIGNAL_UPPER_LIMIT, b2(tune.ulo & 0xFFFF));
        put(datagram, SMN_SIGNAL_LOWER_LIMIT, b2(tune.llo & 0xFFFF));
        //407
        put(datagram, SMN_SIGNAL_SPECIFIES_NUMBER_BYTES, b1(2));
        //1403
        put(datagram, SMN_IBP_LABEL, b1((ibp.label >= 0 && ibp.label <= 8) ? ibp.label : 0));
        //1404 : the display scale, LOW first then HIGH (the old bedside sends Scale[LOW], Scale[HIGH]), always autoscale 0 (off)
        {
            QByteArray scale = b2(low & 0xFFFF);
            scale.append(b2(high & 0xFFFF));
            scale.append(char(0));
            put(datagram, SMN_IBP_SCALE, scale);
        }
        noteSettingSection(ch == 0 ? "IBP1" : "IBP2", datagram.mid(ibpSettingStart));
        //411
        put(datagram, SMN_SIGNAL_IBP, ibpSamples(ibpOut[ch], high, low));
    }

    //CO2 (not available) : 50 samples/s
    //401
    put(datagram, SMN_SIGNAL_SAMPLE_RATE, QByteArray::fromHex("00320000"));
    //405
    put(datagram, SMN_SIGNAL_UPPER_LIMIT, QByteArray::fromHex("00FF"));
    //406
    put(datagram, SMN_SIGNAL_LOWER_LIMIT, QByteArray::fromHex("0000"));
    //407
    put(datagram, SMN_SIGNAL_SPECIFIES_NUMBER_BYTES, b1(1));
    //412 : 400 raw samples -> 50 samples/s (average of 8), 0 when there is no gas module
    {
        QByteArray co2(50, char(0));
        if (snap.gas.active) {
            for (int i = 0; i < 50; ++i) {
                int sum = 0;
                for (int j = 0; j < 8; ++j)
                    sum += gasOut.at(i * 8 + j);
                co2[i] = char(sum / 8);
            }
        }
        put(datagram, SMN_SIGNAL_CO2, co2);
    }

    //*** Alarms (500-525)

    //500-525
    {
        const int limitsStart = datagram.size();
        appendLimits(datagram, snap);
        noteSettingSection("LIMITS", datagram.mid(limitsStart));
    }

    //*** Units (600-620)

    //*** ECG Module (1000-1036)

    const int modulesStart = datagram.size();
    //1000
    put(datagram, SMN_ECG_MODULE);
    //227 : sweep speed (0: 3, 1: 6, 2: 12.5, 3: 25, 4: 50 mm/s) ; ours are 12.5, 25, 50
    put(datagram, SMN_SETTING_SIGNAL_SPEED, b1(qBound(0, snap.ecg.sweep, 2) + 2));
    //1001
    {
        // 1001 has its own numbering (1 I, 2 II, 3 III, 4 V, 5 aVR, 6 aVF, 7 aVL) ; 1011 uses the order of SMN_ECGLEADTYPE
        static const int lead1001[12] = { 1, 2, 3, 4, 5, 7, 6, 4, 4, 4, 4, 4 };
        const int lead = qBound(0, ecgLead, 11);
        put(datagram, SMN_ECG_LEAD, b1(lead1001[lead]));
        //1011
        put(datagram, SMN_ECG_LEAD_PRIMARY, b1(lead));
    }
    //1002 : pSMN 0 Normal 0.5-40 Hz, 1 Extended 0.05-100 Hz, 2 Surgery (NA), 3 Extended + HUM (Monitor).
    //The application numbers its filters differently (ECG_FILTER_TYPE : 0 normal, 1 diagnos, 2 extended, 3 monitor) and its
    //"extended" is run by the analog board as the 0.05-100 Hz filter (smm.cpp), which is the protocol's 1. The raw 2 would be
    //the "Surgery (NA)" value that the Central does not know.
    {
        int filter = 0;
        switch (snap.ecg.filter) {
        case ECG_FILTER_DIAGNOS:
        case ECG_FILTER_EXTENDED: filter = 1; break;
        case ECG_FILTER_MONITOR:  filter = 3; break;
        default:                  filter = 0; break;
        }
        put(datagram, SMN_ECG_FILTER, b1(filter));
    }
    //1003
    put(datagram, SMN_ECG_GAIN, b1(snap.ecg.gain));
    //1007 : only while the gain is automatic (the old bedside never sends it for a fixed gain)
    if (snap.ecg.gain == ECG_GAIN_AUTO)
        put(datagram, SMN_ECG_GAIN_AUTO, b1(snap.ecg.gain));
    //1036
    put(datagram, SMN_ECG_LEADTYPE, b1(snap.ecg.wire));

    //*** Spo2 Module (1100-1113)
    put(datagram, SMN_SPO2_MODULE);
    //227 : ours are 12.5, 25
    put(datagram, SMN_SETTING_SIGNAL_SPEED, b1(qBound(0, snap.spo2.sweep, 1) + 2));

    //*** Resp Module (1200-1204)
    put(datagram, SMN_RESP_MODULE);
    //1201 : lead (0 RA-LA, 1 RA-LL)
    put(datagram, SMN_RESP_LEAD, b1(qBound(0, snap.resp.lead, 1)));
    //1202 : gain (0 auto, 1 x0.25 .. 5 x4) ; ours start with x0.25
    put(datagram, SMN_RESP_GAIN, b1(qBound(0, snap.resp.gain, 4) + 1));
    //227 : ours are 3, 6, 12.5, 25 (same numbering)
    put(datagram, SMN_SETTING_SIGNAL_SPEED, b1(qBound(0, snap.resp.sweep, 3)));
    noteSettingSection("MODULES", datagram.mid(modulesStart));

    //*** Temp Module (1300-1300)
    put(datagram, SMN_TEMP_MODULE);

    //*** IBP Module (1400-1408) : zero, coefficient, label and scale of every channel are sent with the signal (see above)

    //*** Co2 Module (1500-1513)

    //1500-1504 (unit, waveform, scale) are sent in front of the gas values, see above.
    //1501 is NOT used : the old bedside sent the scale there as 2 bytes in mmHg, the scale index belongs to 1504.

    //*** ST Module (1550-1551)

    //*** Arrhythmia Module (1600-1619)

    //*** ST Module (1700-1705)

    //*** NIBP Module (1800-1802)

    //*** Recorder Module (1900-1903)

    //*** BFI Module (2000-2002)

    //*** Bed to Bed (3000-3001)

    //3000
    put(datagram, SMN_BEDTOBED_LEN, QByteArray::fromHex("FF"));

    //END
    datagram.append(QByteArray::fromHex("FFFF0000"));

    //Header *******************
    const QByteArray header = QByteArray::fromHex("55AA0099");
    //110 => len ( +10 => Header(4)+LenTcp(6) )
    QByteArray lenTcp;
    put(lenTcp, SMN_GENERAL_LENGTH_TCP, b2(datagram.length() + 10));

    datagram.prepend(lenTcp);
    datagram.prepend(header);

    seq +=0x01;

    g_lastPacketBytes = datagram.size();
    g_lastPacket = datagram;
    return datagram;
}


void SMN::doWork()
{

    qDebug()<<"Starting worker process in Thread "<<thread()->currentThreadId();

    // Packets are paced by the clock of this device : exactly one per second, whatever the sample rate of the
    // hardware is (see takePacket). The first one waits until a little reserve has been collected.
    QElapsedTimer clock;
    clock.start();
    qint64 nextDue = -1;

    qint64 lastPacketAt = -1, lastLogAt = 0;
    qint64 minInterval = 1000000, maxInterval = 0;
    int packets = 0;
    centralLog("SMN worker started");

    for (;;) {

        // Checks if the process should be aborted
        mutex.lock();
        bool abort = _abort;
        mutex.unlock();

        if (abort) {
            qDebug()<<"Aborting worker process in Thread "<<thread()->currentThreadId();
            break;
        }

        // wake up exactly when the packet is due (a fixed 10 ms step gives up to 10 ms of jitter in every packet)
        int waitMs = 10;
        if (nextDue >= 0)
            waitMs = int(qBound(qint64(1), nextDue - clock.elapsed(), qint64(10)));
        QEventLoop loop;
        QTimer::singleShot(waitMs, Qt::PreciseTimer, &loop, SLOT(quit()));
        loop.exec();

        const qint64 now = clock.elapsed();
        bool due = false;
        if (nextDue < 0) {
            bool ready = false;
            {
                QMutexLocker locker(&mutex);
                const int idx = pickEcgIndex(*_CObject);
                ready = idx < _CObject->ecg.Signal.size() && _CObject->ecg.Signal.at(idx).size() >= ECG_READY;
            }
            // without ECG samples a packet is still sent, so the Central never sees a silent bedside
            due = ready || now >= 1500;
            if (due)
                nextDue = now + 1000;
        } else if (now >= nextDue) {
            due = true;
            nextDue += 1000;
            if (nextDue < now)          // the thread was stalled : do not try to catch up with a burst
                nextDue = now + 1000;
        }

        if (due) {
            emit valueChanged(SMNPacket());
            ++packets;
            if (lastPacketAt >= 0) {
                minInterval = qMin(minInterval, now - lastPacketAt);
                maxInterval = qMax(maxInterval, now - lastPacketAt);
            }
            lastPacketAt = now;
        }

        // diagnostics : sample rates the hardware really delivers, packet pacing, backlog
        if (now - lastLogAt >= 10000) {
            const double secs = (now - lastLogAt) / 1000.0;
            QString line;
            {
                QMutexLocker locker(&mutex);
                line = QString("SMN %1s: packets=%2 interval_ms(min/max)=%3/%4 packetBytes=%5 | in/s ecg=%6 spo2=%7 resp=%8 ibp1=%9 | ecgBacklog(min/max)=%10/%11 lead=%12")
                       .arg(secs, 0, 'f', 1).arg(packets).arg(minInterval == 1000000 ? 0 : minInterval).arg(maxInterval)
                       .arg(g_lastPacketBytes)
                       .arg(g_ecgIn / secs, 0, 'f', 1).arg(g_spo2In / secs, 0, 'f', 1)
                       .arg(g_respIn / secs, 0, 'f', 1).arg(g_ibpIn / secs, 0, 'f', 1)
                       .arg(g_ecgBufMin == 100000 ? 0 : g_ecgBufMin).arg(g_ecgBufMax).arg(_CObject->ecg.lead);
                g_ecgIn = g_spo2In = g_respIn = g_ibpIn = 0;
                g_ecgBufMin = 100000; g_ecgBufMax = 0;
            }
            centralLog(line);

            QString ibpLine;
            {
                QMutexLocker locker(&mutex);
                const CentralObject_IBP &b = _CObject->ibp1;
                ibpLine = QString("SMN ibp1: sys/dia/map=%1/%2/%3 scale=%4..%5 label=%6 active=%7 raw(min/max)=%8/%9 ibp2 active=%10 zero/cof/ulo/llo=%11/%12/%13/%14")
                          .arg(b.sys).arg(b.dia).arg(b.map).arg(b.lowScale).arg(b.highScale).arg(b.label)
                          .arg(int(b.active)).arg(g_ibpRawMin).arg(g_ibpRawMax).arg(int(_CObject->ibp2.active))
                          .arg(ibpTuning().zero).arg(ibpTuning().cof).arg(ibpTuning().ulo).arg(ibpTuning().llo);
                g_ibpRawMin = 65535; g_ibpRawMax = 0;
            }
            centralLog(ibpLine);

            // what is sent for the gas module : unit of the application, the value of code 600, the values
            QString gasLine;
            {
                QMutexLocker locker(&mutex);
                const CentralObject_GAS &g = _CObject->gas;
                static const char *names[3] = { "%V", "mmHg", "kPa" };
                gasLine = QString("SMN gas: active=%1 connected=%2 appUnit=%3 code600=%4 etco2/fico2/awrr=%5/%6/%7")
                          .arg(int(g.active)).arg(int(g.connected))
                          .arg(names[qBound(0, g.unit, 2)])
                          .arg(gasUnitSelect(g.unit))
                          .arg(g.etco2).arg(g.fico2).arg(g.awrr);
            }
            centralLog(gasLine);
            if (QFile::exists("/home/Monitor/central_dump")) {
                QFile dump("/home/Monitor/central_packet.hex");
                if (dump.open(QIODevice::WriteOnly | QIODevice::Text))
                    dump.write(g_lastPacket.toHex(' '));
            }
            packets = 0; minInterval = 1000000; maxInterval = 0;
            lastLogAt = now;
        }
    }
    mutex.lock();
    _working = false;
    mutex.unlock();
    qDebug()<<"Worker process finished in Thread "<<thread()->currentThreadId();
    emit finished();
}


QString SMN::codeSMN(int Dec,int count)
{
    QString hex = QString::number( Dec, 16 );
    if(hex.size()<count)
        hex = QString(count-hex.size(), '0')+hex;
    return hex;
}
void SMN::writetoFile(const QString &data){
    QFile file("/root/Spo2Central.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                   QFile::Text))
    {
        qDebug()<<  "Could not open file for writing";
        return;
    }else {
        qDebug() << "writetoFile";
    }

    QTextStream out(&file);
    for(int i=0;i<data.size ();++i)
        out << data[i]<<"\n";
    file.flush();
    file.close();
}

QString SMN::hex(int Dec)
{
    if(Dec == 0)
        return "FF";

    QString hex = QString::number( Dec, 16 );
    if(hex.size()<2)
        hex = QString(2-hex.size(), '0')+hex;
    return hex;
}

void SMN::remove()
{
    QMutexLocker locker(&mutex);
    for (qint16 i=0;i<_CObject->ecg.Signal.size();i++) {
        QVector<ECG_DATA_TYPE> &sig = _CObject->ecg.Signal[i];
        sig.remove(0, qMin(int(sig.size()), ECG_PER_PACKET));
    }
    _CObject->spo2.Signal.remove(0, qMin(int(_CObject->spo2.Signal.size()), SPO2_PER_PACKET));
    _CObject->resp.Signal.remove(0, qMin(int(_CObject->resp.Signal.size()), RESP_PER_PACKET));
    _CObject->ibp1.Raw.remove(0, qMin(int(_CObject->ibp1.Raw.size()), IBP_PER_PACKET));
    _CObject->ibp2.Raw.remove(0, qMin(int(_CObject->ibp2.Raw.size()), IBP_PER_PACKET));
    _CObject->ibp3.Raw.remove(0, qMin(int(_CObject->ibp3.Raw.size()), IBP_PER_PACKET));
    _CObject->ibp4.Raw.remove(0, qMin(int(_CObject->ibp4.Raw.size()), IBP_PER_PACKET));
    _CObject->ibp1.Signal.remove(0, qMin(int(_CObject->ibp1.Signal.size()), IBP_PER_PACKET));
    _CObject->ibp2.Signal.remove(0, qMin(int(_CObject->ibp2.Signal.size()), IBP_PER_PACKET));
    _CObject->ibp3.Signal.remove(0, qMin(int(_CObject->ibp3.Signal.size()), IBP_PER_PACKET));
    _CObject->ibp4.Signal.remove(0, qMin(int(_CObject->ibp4.Signal.size()), IBP_PER_PACKET));
}

void SMN::removeAll()
{
    QMutexLocker locker(&mutex);
    for (qint16 i=0;i<_CObject->ecg.Signal.size();i++) {
        _CObject->ecg.Signal[i].clear();
    }
    _CObject->spo2.Signal.clear();
    _CObject->resp.Signal.clear();
    _CObject->ibp1.Raw.clear();
    _CObject->ibp2.Raw.clear();
    _CObject->ibp3.Raw.clear();
    _CObject->ibp4.Raw.clear();
    _CObject->ibp1.Signal.clear();
    _CObject->ibp2.Signal.clear();
    _CObject->ibp3.Signal.clear();
    _CObject->ibp4.Signal.clear();
}
