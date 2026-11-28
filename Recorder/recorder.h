#pragma once

#include <QObject>
#include <QTimer>
#include <QSerialPort>
#include <QProcess>
#include <enumeration/eecg.h>
#include <enumeration/erecorder.h>
#include <enumeration/epatient.h>
#include "extra/propertyhelper.h"
#include "module/ecg.h"
#include "module/spo2.h"
#include "module/temp.h"
#include "module/nibp.h"
#include "module/ibp.h"
#include "module/resp.h"
#include "module/gas.h"

#include "rep_ipcGlobal_merged.h"

struct RecorderHeader {
    QString date;
    QString time;
    QString patient_id;
    QString name;
    QString gender;
    QString blood_type;
    QString height;
    QString weight;
    QString dOB;
    QString hospital_ward;
    QString physician_name;
    QString bed_number;
    QString gain;
    QString speed;
    QString heart_rate;
    QString rec_status;
    QString rec_type;
    QString rec_time;
    QString trace1;
    QString trace2;
    QString trace3;
};

class Recorder : public QObject
{
    Q_OBJECT
public:
    explicit Recorder(Ecg *ecg, Temp *temp, Nibp *nibp, Ibp *ibp, Spo2 *spO2, Resp *resp,Gas *gas,
                      QObject *parent = nullptr);
    ~Recorder();
    const int SAMPLE_RATE = 400;
    QMETA_ENUM(EnumREC, REC_SWEEP)
    QMETA_ENUM(EnumREC,REC_WAVEFORM);
    QMETA_ENUM(EnumREC,REC_TIME);
    QMETA_ENUM(EnumPATIENT,PATIENT_GENDER);
    QMETA_ENUM(EnumECG,ECG_FILTER_TYPE);
    QMETA_ENUM(EnumREC,REC_PERIODIC_INTERVAL);

public slots:
    void getDeviceSetting(RepDeviceSetting value);
    void getPatientSetting(RepPatientSetting value);
    void getRecorderSetting(RepRecorderSetting value);
    void getNIBPListSetting(RepNIBPListSetting value);
    void getNIBPList(RepDBCom value);
    void onNewECG(RepEcgResult v);
    void onNewIBP1Wave(QVector<ECG_DATA_TYPE> data);
    void onNewIBP2Wave(QVector<ECG_DATA_TYPE> data);
    void onNewSpO2Wave(QVector<SPO2_DATA_TYPE> data);
    void onNewRespWave(QVector<RESP_DATA_TYPE> data);
    void onNewGasWave(QVector<Gas_DATA_TYPE> data);

private slots:
    void delay_timeout();
    void delay_readmsg_timeout();
    void Timer_Data_Log_real_timeout();
    void ReadyReadStatus();
    void onPeriodicTimeout();




signals:
    void sendOutDeviceData(RepDeviceSetting value);
    void sendRecorderSetting(RepRecorderSetting value);

private:
    static constexpr int MAX_BUF_IBP  = 3000;
    static constexpr int MAX_BUF_SPO2 = 1500;
    static constexpr int MAX_BUF_RESP = 1500;
    bool _portAvailable = false;
    RepDBCom _last_DbCom;

    Ecg *_ecg;
    Temp *_temp;
    Nibp *_nibp;
    Ibp *_ibp;
    Spo2 *_spo2;
    Resp *_resp;
    Gas *_gas;

    // QConverter converter;

    QTimer _periodicTimer;
    bool _stopIsManual = false;
    bool _standby = false;      // UI standby: no recording until Resume Monitor
    int _downSampleNumber = 2;
    int _gain = EnumECG::ECG_GAIN_4;
    float _currentGain = 1.0f;
    int _totalSamplesToRecord = 0;
    int _samplesRecordedSoFar = 0;
    QVector<QVector<ECG_DATA_TYPE>> _lastEcg;
    QVector<SPO2_DATA_TYPE> _lastSpO2Wave;
    QVector<Gas_DATA_TYPE> _lastGasWave;
    QVector<ECG_DATA_TYPE> _lastIBP1Wave;
    QVector<ECG_DATA_TYPE> _lastIBP2Wave;
    QVector<RESP_DATA_TYPE> _lastRespWave;

    QSerialPort _PortRecorder;
    QByteArray  rec_msg;
    QByteArray  buff;

    QTimer _delay;
    QTimer _delay_readmsg;
    QTimer Timer_Data_Log_real;

    QByteArray data_rec;
    QByteArray _waveQueue;

    RepRecorderSetting _settings;
    RecorderHeader     _header;
    bool               first;
    int                con = 0;
    quint32            size;

    bool _isRecording = false;
    int  _recDelaySec = 0;
    int    _traceOffset[3] = {0,0,0};
    double _traceScaling[3] = {1.0,1.0,1.0};

    QVector<ECG_DATA_TYPE> _ibp1Buffer;
    QVector<ECG_DATA_TYPE> _ibp2Buffer;
    QVector<ECG_DATA_TYPE> _spo2Buffer;
    QVector<ECG_DATA_TYPE> _respBuffer;


    void        initPort();
    void        startRecorderTest();
    void        stopRecorder(bool manual = false);
    void        printHeader();
    void        prepareAnnot();
    QByteArray  buildInfo() const;
    void        startRecordingWithSettings(const RepRecorderSetting &settings);
    void        scheduleNextPeriodic();
    int         _leadIndexForWaveform(int waveformEnum) const;

    QVector<ECG_DATA_TYPE> resampleWave(const QVector<ECG_DATA_TYPE> &src,
                                        int targetLength) const;

    QByteArray mV_print() const;
    QString ecgSweepTypeToString(const int enumValue);
    QString recWaveformTypeToString(const int enumValue);
    QString recTimeTypeToString(const int enumValue);
    QString patientGenderTypeToString(const int enumValue);
    QString ecgFilterTypeToString(const int enumValue);
    void printEmptyPage();
    void executeCommand(const QString &command);
    void sendRecorderStatus();
    QString getGainToStr();
    QString generateWaveFormName(QString name);
    QString recPeriodicIntervalToString(const int enumValue);
    QByteArray encodeWaveChunk(const QVector<QVector<ECG_DATA_TYPE>> &signal, int idx1, int idx2, int idx3, int &samplesProcessed);
    void printNibpTablePage(const QVariantList &records);
    QByteArray buildNibpTable(const QVariantList &records) const;
    QByteArray buildNibpInfo() const;
};
