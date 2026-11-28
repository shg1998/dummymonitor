#ifndef SMM_H
#define SMM_H
#include "SharedClock.h"
#include "module/Simulator/tempsimulator.h"
#define DEBUG_MODE 0  // 1 = فعال

#include <QObject>
#include <QVector>
#include <QTimer>
#include <QFile>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QtSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QMutex>
#include "types.h"
#include "rep_ipcGlobal_merged.h"

#include "Simulator/ecgsimulator.h"
#include "Simulator/ibpsimulator.h"
#include "Simulator/respsimulator.h"
#include "Simulator/spo2simulator.h"
#include "Simulator/tempsimulator.h"

#include <enumeration/esmm.h>
#include <enumeration/espo2.h>
#include <enumeration/eresp.h>
#include <enumeration/eecg.h>
#include <enumeration/epatient.h>
//#include "demoloader.h"
#include <QScopedPointer>



#include "recordercoordinator.h"
#include "timedchannelbuffer.h"

#include <array>
#include <QQueue>


// DEMO files
#define DEMO_TEMP ":/demofiles/demofiles/demo_temp.txt"
#define DEMO_RESP_RESULT ":/demofiles/demofiles/demo_resp_RepRespResultBuffer.txt"
#define DEMO_RESP_PARAM ":/demofiles/demofiles/demo_resp_param.txt"
#define DEMO_IBP ":/demofiles/demofiles/demo_ibp1_RepIbpBuffer_selected_lines.txt"
#define DEMO_RAINBOW_PARAM ":/demofiles/demofiles/demo_rainbowRawData_param.txt"
#define DEMO_RAINBOW_WAVE ":/demofiles/demofiles/demo_rainbowWaveform_trimmed_by_value_index.txt"

#define DEMO_ECG_RESULT ":/demofiles/demofiles/demo_ecg_RepEcgResultBuffer_Clean_selected.txt"
#define DEMO_ECG_RAW_CHOSEN ":/demofiles/demofiles/demo_ecg_RepEcgRawChosenBuffer_Clean_selected.txt"
#define DEMO_ECG_RAW ":/demofiles/demofiles/demo_ecg_RepEcgRawBuffer_Clean_selected.txt"
#define DEMO_ECG_FLAG ":/demofiles/demofiles/demo_ecg_RepEcgFlag_Clean_selected.txt"



using namespace EnumSMM;
using namespace EnumSPO2;
using namespace EnumRESP;
using namespace EnumECG;
using namespace EnumPATIENT;



class SMM: public QObject
{
    Q_OBJECT
public:
    explicit SMM(QObject *parent = 0);
    ~SMM();
    void Run();
    void Stop();
    void initConnections(void);
    void DeviceStatus(RepDeviceSetting value);
    void PatientSetting(RepPatientSetting value);
    void ECGSetting(RepEcgSetting value);
    void SPO2Setting(RepSpo2Setting value);
    void RESPSetting(RepRespSetting value);

    qint64 nextSpo2Timestamp(int sampleCountThisCall)
    {
        qint64 realNow = SharedClockNowMs();

        if(!m_spo2HasTimestamp)
        {
            m_spo2LastAssignedTimestamp = realNow;
            m_spo2HasTimestamp = true;
            return m_spo2LastAssignedTimestamp;
        }

        qint64 expectedNext =
                m_spo2LastAssignedTimestamp
                + qint64(sampleCountThisCall * kSpo2NominalIntervalMs);

        qint64 deviation = realNow - expectedNext;

        // ─── جدا کردن دو حالت ───
        // حالت ۱: انحراف خیلی بزرگ (device واقعاً قطع/وصل شده، یا
        // برنامه یه وقفه‌ی طولانی داشته) -- اینجا واقعاً باید فوری
        // sync بشیم، پرش قابل‌قبوله چون یه وضعیت واقعاً غیرعادیه.
        constexpr qint64 kHardResyncMs = 2000;

        if(std::abs(deviation) > kHardResyncMs)
        {
            m_spo2LastAssignedTimestamp = realNow;
        }
        else
        {
            // حالت ۲: انحراف کوچیک (drift طبیعی به خاطر نرخ نامی که
            // دقیقاً ۱۰۰.۰۰۰۰Hz نیست) -- به‌جای پرش، فقط یه کسر کوچیک
            // از انحراف رو هر بار جبران می‌کنیم. این یعنی دیگه هیچ‌وقت
            // یه جهش بزرگ و یهویی نداریم؛ تصحیح در طول چندین فراخوانی
            // پخش میشه و کاملاً نامحسوسه.
            constexpr double kPullFraction = 0.02;
            m_spo2LastAssignedTimestamp =
                    expectedNext + qint64(deviation * kPullFraction);
        }

        return m_spo2LastAssignedTimestamp;
    }

public Q_SLOTS:
    //Demo
    void getSimulatorECGData(RepEcgResult value);
    void getSimulatorECGChosenData(RepEcgRawChosen value);
    void getSimulatorECGRowData(RepEcgRaw value);
    void getSimulatorECGFlag(RepEcgFlag value);
    void getSimulatorIBPData(RepIbp value);
    void getSimulatorRESPData(RepRespResult value);
    void getSimulatorRESPParamData(RepRespParamResult value);
//    void getSimulatorSPO2Data(RepRainbow value);
    void getSimulatorSPO2ParamData(RepRainbow value);
    void getSimulatorSPO2WaveData(RepSpO2Result value);
    void getSimulatorTempData(RepTempResult value);

Q_SIGNALS:
    void sendDeviceData(RepDeviceSetting value);
    void sendEcgFlag(RepEcgFlag value);
    void sendOutRawECG(RepEcgRaw value);
    void sendOutRawECGIIData(RepEcgRawChosen value);
    void sendOutEcgData(RepEcgResult value);
    void sendOutRESPData(RepRespResult value);
    void sendOutRESPParamData(RepRespParamResult value);
    void sendOutRespFlag(RepRespFlag value);
    void sendOutTempData(RepTempResult value);
    void sendOutIBP1Data(RepIbp value);
    void sendOutIBP2Data(RepIbp value);
    void sendOutIBP3Data(RepIbp value);
    void sendOutIBP4Data(RepIbp value);
    void sendOutCOData(RepCo value);
    void sendOutRAINBOWData(RepRainbow value);
    void sendOutSpo2SignalData(RepSpO2Result value);
    void sendOutSpo2ParamData(RepSpO2ParamResult value);
    void sendEcgSetting2Simulator(RepEcgSetting value);

    //QQueue Setting
    void commandFinished();

    void DemoRespGain(int value);
    void DemoEcgGain(int value);


private slots:
    bool openSerialPort();
    void closeSerialPort();
    void writeData(const QByteArray &data);
    void handleError(QSerialPort::SerialPortError error);
    void showStatusMessage(const QString &message,qint8 code);
    void readData();
    void writetoFile(const QVector<quint16> &data);
    void dataAnalyst();
    void StartSequencer();
    void CmdSendSequencer();
    void CmdSendSPO2Sequencer();
    float masimoRound_10(quint16 Input,quint16 Limit,quint16 Divide,quint8 DigitPoint);
    RepSpO2Result deCodeSpo2Signal(quint8 w1, quint8 w2, bool beat = false);
    quint8 checkSUM(uint8_t len,SMM_CODE code);
    quint8 checkSUM_Rainbow(qint16 seq);
    quint16 Byte2Word(quint8 byte1, quint8 byte2);



    //QQueue Setting
    void applyECG_RESP_Settings();
    void applySPO2_Settings();
    void processNextCommand();

    void setSendPeriodically(bool enable);
    void onPeriodicSend();

    QString generateVersion();

    void processRainbowData(bool emitWaveform);



private:

    QByteArray rainbowBuffer;
    const int PACKET_SIZE = 14;
    const quint8 START = 0x02;
    const quint8 END   = 0x03;



    bool sendPeriodically = false; // حالت پیش‌فرض: false = فقط در صورت تغییر
    QTimer _periodicSendTimer;


    //QQueue Setting
    QQueue<QString> commandQueue;
    bool isCommandRunning = false;
    QTimer _ecgRespTimer;
    QTimer _spo2Timer;
    bool _ecgRespChanged = false;
    bool _spo2Changed = false;

    QString SmmStartString = "BF5FFF";
    QString SmmStartChar1 = "BF";
    QString SmmStartChar2 = "5F";
    QString SmmStartChar3 = "FF";
    QByteArray SmmStartCmd = QByteArray::fromHex(SmmStartString.toLatin1());


    QByteArray Header_1;
    QByteArray Header_2;
    QByteArray Header_3;
    int counter =0;


    QByteArray All_Module[16];
    QByteArray Module_Data_Failed[2];


    qint8 lastCODE=0;
    qint8 curentCODE=0;

    // new Code
    QSerialPort *serial;
    QQueue<uint8_t> Qdata;

    int GrpBufPageCnt=0;
    QQueue<uint8_t> GrpBufLeadI;

    //QQueue<quint16> file;
    QVector<quint8> file;
    qint16 contfile =0;

    uint8_t Startstep;

    uint8_t Masimostep;

    QQueue<uint8_t> SmmPacket;
    QQueue<uint8_t> SmmRainbowPacket;
    QQueue<uint8_t> EcgGrpdata;

    QQueue<uint16_t> EcgRawSigLeadI;   //code 15
    QQueue<uint16_t> EcgRawSigLeadII;  //code 2
    QQueue<uint16_t> EcgRawSigLeadIII; //code 15
    QQueue<uint16_t> EcgRawSigLeadV;   //code 15
    QQueue<uint16_t> EcgRawSigLeadV2;  //code 15
    QQueue<uint16_t> EcgRawSigLeadV3;  //code 15
    QQueue<uint16_t> EcgRawSigLeadV4;  //code 15
    QQueue<uint16_t> EcgRawSigLeadV5;  //code 15
    QQueue<uint16_t> EcgRawSigLeadV6;  //code 15

    uint8_t Lead_OFF_V26;
    uint8_t SMM_FLAG1;
    uint8_t SMM_FLAG2;
    uint8_t SMM_FLAG3;
    uint8_t SMM_FLAG4;

    QQueue<uint8_t> GrpResp;
    uint16_t HeartRate;
    uint8_t RespRate;
    uint8_t Apnea;
    uint16_t Temperature1;
    uint16_t Temperature2;

    QQueue<uint16_t> CO_TB;
    QQueue<uint16_t> CO_TBc;
    QQueue<uint16_t> CO_TI;
    QQueue<uint16_t> CO_TIc;

    QQueue<uint8_t> EcgGrpLeadV2;
    QQueue<uint8_t> EcgGrpLeadV3;
    QQueue<uint8_t> EcgGrpLeadV4;
    QQueue<uint8_t> EcgGrpLeadV5;
    QQueue<uint8_t> EcgGrpLeadV6;

    QQueue<uint8_t> GrpIBP1;
    QQueue<uint8_t> GrpIBP2;
    QQueue<uint8_t> GrpIBP3;
    QQueue<uint8_t> GrpIBP4;

    QQueue<uint8_t> GrpSpo2Waveform; //indirect /pleth

    //Masimo parameters ??????????????????????????????????
    QQueue<uint8_t> Spo2Parameters;
    //????????????????????????????????????????????????????
    QQueue<uint8_t> IntroduceStrings;

    uint8_t Main_version;
    uint8_t ECG_version;
    uint8_t IBP_version;
    uint8_t SPO2_version;
    uint8_t Masimo_version;

    QQueue<uint8_t> RainbowPacket;
    QQueue<uint8_t> ExtSpo2Packet;

    uint8_t Code1_step; //Host to SMM code1 bytesend step
    uint8_t Code2_step; //Host to SMM code2 bytesend step

    //Host to SMM
    //    uint8_t ECG_LEAD;
    //    uint8_t ECG_10_35_FILTER;
    //    uint8_t ECG_GAIN;
    //    uint8_t RESP_GAIN;
    //    uint8_t ECG_CPAN;
    //    uint8_t RESP_DS_LEAD;
    //    uint8_t MASIMO_AP;
    //    uint8_t SPO2_SM_FILTER;
    //    uint8_t SPO2_GAIN;
    //    uint8_t SPEC_FLAG1;
    //    uint8_t MODULES_ONOFF;
    uint8_t HostToSmm_CheckSum;
    uint8_t HostToSmmMasimo_CheckSum;
    uint8_t HostToMasimo_CheckSum;
    uint8_t HostToMasimo_Command;
    uint8_t HostToMasimo_Value1;
    uint8_t HostToMasimo_Value2;


    //RainBow
    uint8_t RainBow_d1;
    uint8_t RainBow_d2;
    uint16_t Spo2Parameter;
    QQueue<uint8_t> SPO2Signal;
    uint8_t SPO2SignalBack;
    int PLETHSignalAverage;



    SMMConfig smmconfig = {};
    SPO2Config spo2config = {};
    // SPO2PARAM SPO2PARAM = {};


    RepRainbow myRainbow;
    RepRespResult myRespData;
    RepRespParamResult myRespParamData;
    //RepSMMFlag mySMMFlag;
    RepEcgFlag myEcgFlag;
    RepEcgResult myEcgData;
    RepRespFlag myRespFlag;
    QVector<QVector<ECG_DATA_TYPE>> EcgSig;
    RepEcgSetting  ecgSetting;

    int timestampCounter;

    QVector<ECG_RAWDATA_TYPE> wFile;

    qint16 oldseq = 0;


    struct spo2Param
    {
        quint16 spo2;
        quint16 pr;
        quint16 pi;
        quint16 pvi;
    };
    spo2Param paramSpo2;


    //TimedChannelBuffer<ECG_DATA_TYPE> ecgBuffer{"/root/ecg_ch1_sample.txt"};
    void startRecordingRawRainbow();
    void stopRecordingRawRainbow();
    void writeRawRainbow(const RepRainbow &data);

    QFile m_rawRainbowFile;
    bool m_isRecordingRawRainbow = false;
    QScopedPointer<SPO2Simulator> _SPO2Simulator;
    QScopedPointer<ECGSimulator> _ECGSimulator;
    QScopedPointer<IBPSimulator> _IBPSimulator;
    QScopedPointer<RESPSimulator> _RESPimulator;
    QScopedPointer<TempSimulator> _TEMPSimulator;

    qint64 m_spo2LastAssignedTimestamp = 0;
    bool   m_spo2HasTimestamp = false;
    static constexpr double kSpo2NominalIntervalMs = 10.0; // 1000/100Hz


    struct MasimoTxCommand
    {
        quint8 command {0};
        std::array<quint8, 6> data {};
    };

    void enqueueMasimoCommand(
        quint8 command,
        const std::array<quint8, 6> &data);

    void startNextMasimoCommand();

    QQueue<MasimoTxCommand> _masimoCommandQueue;
    std::array<quint8, 6> HostToMasimo_Data {};

    bool _masimoCommandInProgress {false};
    bool _masimoWaveformConfigRequested {false};
};



inline QTextStream &operator<<(QTextStream &out, const RepRainbow &flag)
{

    out << flag.pId() << ","
        << flag.timestamp() << ",";

    // نوشتن وکتور signalData با جداکننده‌ی semicolon
    const auto &vec = flag.signalData();
    for (int i = 0; i < vec.size(); ++i) {
        if (i > 0) out << "-";
        out << vec[i];
    }
    out << ","
        << flag.spo2() << ","
        << flag.pr() << ","
        << flag.pi() << ","
        << flag.exceptions1() << ","
        << flag.sensorType() << ","
        << flag.waveformMode() << ","
        << flag.exceptions2() << ","
        << flag.productID() << ","
        << flag.dspFirmware() << ","
        << flag.mcuFirmware() << ","
        << flag.hwRevision() << ","
        << flag.sensorFailure() << ","
        << flag.boardMode() << ","
        << flag.waveform01() << ","
        << flag.waveform23() << ","
        << flag.waveform45() << ","
        << flag.averagingTime() << ","
        << flag.algorithmMode() << ","
        << flag.pvi() << ","
        << flag.alarmSpo2() << ","
        << flag.exceptions3_1() << ","
        << flag.exceptions3_2() << ","
        << flag.hostConfigurableFeatures() << ","
        << flag.diagnosticFailureCode() << ","
        << flag.boardFailureCode();
    return out;
}

#endif // SMM_H
