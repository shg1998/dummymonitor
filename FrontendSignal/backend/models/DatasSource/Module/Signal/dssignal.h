#ifndef DSSIGNAL_H
#define DSSIGNAL_H

#include <QtCharts/QAbstractSeries>
#include <QtCharts/QChartView>
#include <QtCharts/QXYSeries>
#include <QtCharts/QScatterSeries>
#include "qdatetime.h"
#include "qqmlpropertymap.h"
#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include "backend/models/DatasSource/Module/Signal/wsignal.h"
#include "extra/propertyhelper.h"

#include "enumeration/edevice.h"

using namespace EnumDevice;

QT_CHARTS_USE_NAMESPACE
class DSSignal: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP

    Q_PROPERTY(bool initialized READ initialized NOTIFY initializedChanged)

    Q_PROPERTY(RepLayout layout READ layout NOTIFY layoutChanged)
    Q_PROPERTY(int layoutChartWidth  READ layoutChartWidth  NOTIFY layoutChartWidthChanged)
    Q_PROPERTY(int layoutChartHeight READ layoutChartHeight NOTIFY layoutChartHeightChanged)
    Q_PROPERTY(RepEcgSetting ecgSetting READ ecgSetting NOTIFY    ecgSettingChanged)
    Q_PROPERTY(RepSpo2Setting spo2Setting READ spo2Setting NOTIFY spo2SettingChanged)
    Q_PROPERTY(RepRespSetting respSetting READ respSetting NOTIFY respSettingChanged)
    Q_PROPERTY(RepIbpSetting ibp1Setting READ ibp1Setting NOTIFY  ibp1SettingChanged)
    Q_PROPERTY(RepIbpSetting ibp2Setting READ ibp2Setting NOTIFY  ibp2SettingChanged)
    Q_PROPERTY(RepIbpSetting ibp3Setting READ ibp3Setting NOTIFY  ibp3SettingChanged)
    Q_PROPERTY(RepIbpSetting ibp4Setting READ ibp4Setting NOTIFY  ibp4SettingChanged)
    Q_PROPERTY(RepGasSetting gasSetting READ gasSetting NOTIFY    gasSettingChanged)
    Q_PROPERTY(int currentAutoGain READ currentAutoGain NOTIFY currentAutoGainChanged)

    Q_PROPERTY(bool isGas READ gasModuleActive NOTIFY gasSettingChanged)

public:
    explicit  DSSignal(QObject *parent = nullptr);
    ~DSSignal();

    Q_INVOKABLE void qxySeries(QAbstractSeries *PaceI,
                               QAbstractSeries *PaceII,
                               QAbstractSeries *PaceIII,
                               QAbstractSeries *PaceaVR,
                               QAbstractSeries *PaceaVL,
                               QAbstractSeries *PaceaVF,
                               QAbstractSeries *PaceV1,
                               QAbstractSeries *PaceV2,
                               QAbstractSeries *PaceV3,
                               QAbstractSeries *PaceV4,
                               QAbstractSeries *PaceV5,
                               QAbstractSeries *PaceV6,
                               QAbstractSeries *Graph1,
                               QAbstractSeries *Graph2,
                               QAbstractSeries *Graph3,
                               QAbstractSeries *Graph4,
                               QAbstractSeries *Graph5,
                               QAbstractSeries *Graph6,
                               QAbstractSeries *Graph7,
                               QAbstractSeries *Graph8,
                               QAbstractSeries *Graph9,
                               QAbstractSeries *Graph10,
                               QAbstractSeries *Graph11,
                               QAbstractSeries *Graph12,
                               QAbstractSeries *Graph13,
                               QAbstractSeries *Graph14,
                               QAbstractSeries *Graph15,
                               QAbstractSeries *Graph16,
                               QAbstractSeries *Graph17,
                               QAbstractSeries *Graph18,
                               QAbstractSeries *Graph19,
                               QAbstractSeries *Graph20,
                               QAbstractSeries *Graph21,
                               QAbstractSeries *Graph22,
                               QAbstractSeries *Graph23,
                               QAbstractSeries *Graph24

                               );

    bool initialized() const { return m_initialized; }

    void setInitialized(bool value) {
        if (m_initialized == value) return;
        m_initialized = value;
        emit initializedChanged(m_initialized);
    }

    void startSignal();
    Q_INVOKABLE void stopSignal();
    Q_INVOKABLE void resetSignal();
    Q_INVOKABLE void freeze();

    //ecg
    Q_INVOKABLE void sweepCallbackEcg(int value);
    Q_INVOKABLE int bufferSizeECG();
    int _bufferSizeECG;
    int currentAutoGain() const { return m_currentAutoGain; }

    //Spo2
    Q_INVOKABLE void sweepCallbackSpo2(int value);
    Q_INVOKABLE int bufferSizeSpo2();
    Q_INVOKABLE void syncUpdateSpo2(int status);
    int _bufferSizeSpo2;

    //Resp
    Q_INVOKABLE void sweepCallbackResp(int value);
    Q_INVOKABLE void gainCallbackResp(int value);
    Q_INVOKABLE int bufferSizeResp();
    int _bufferSizeResp;

    //Ibp
    Q_INVOKABLE void sweepCallbackIbp(int value);
    Q_INVOKABLE int bufferSizeIBP();
    int _bufferSizeIBP;

    //Ibp2
    Q_INVOKABLE void sweepCallbackIbp2(int value);
    Q_INVOKABLE int bufferSizeIBP2();
    int _bufferSizeIBP2;

    //Gas
    Q_INVOKABLE void sweepCallbackGas(int value);
    Q_INVOKABLE void isGas(bool value);
    bool _isGas=false;
    Q_INVOKABLE int bufferSizeGAS();
    int _bufferSizeGAS;

    Q_INVOKABLE void demoCallback(bool value);

    RepLayout layout() const { return _Layout; }
    int layoutChartWidth() const { return _Layout.chartWidth(); }
    int layoutChartHeight() const { return _Layout.chartHeight(); }

    RepEcgSetting  ecgSetting() const { return  _EcgSetting; }
    RepSpo2Setting spo2Setting() const { return _Spo2Setting; }
    RepRespSetting respSetting() const { return _RespSetting; }
    RepIbpSetting  ibp1Setting() const { return _Ibp1Setting; }
    RepIbpSetting  ibp2Setting() const { return _Ibp2Setting; }
    RepIbpSetting  ibp3Setting() const { return _Ibp3Setting; }
    RepIbpSetting  ibp4Setting() const { return _Ibp4Setting; }
    RepGasSetting  gasSetting() const { return  _GasSetting; }

    bool gasModuleActive() const
    {
        return _GasSetting.isModuleActive();
    }


signals:
    void initializedChanged(bool initialized);

    void startWorker();
    void stopWorker();

    void sresetSignal();
    void sweepEcg(int value);
    void sweepSpo2(int value);
    void sweepResp(int value);
    void sweepIbp(int value);
    void sweepIbp2(int value);
    void sweepGas(int value);

    void currentAutoGainChanged();
    void gainResp(int value);

    void calculateLayoutChart(int cellWidth,
                              int chartHeight,
                              int curentPage,
                              int countSignal,
                              int boxtHeightSpo2,
                              int boxtHeightResp,
                              int boxtHeightGas,
                              int boxtHeightIbp1,
                              int boxtHeightIbp2
                              );

    void ecg12LeadResult (QVector<QVector<quint8>> value,int gain,int sweep,bool paceDetect);
    void ecgResult (QVector<quint8> value,int lead,int gain,int sweep,bool paceDetect);
    void spo2Result(QVector<quint8> value);
    void respResult(QVector<quint8> value);
    void ibp1Result(QVector<quint8> value);
    void ibp2Result(QVector<quint8> value);
    void gasResult(QVector<quint8> value);

    void demo(bool value);

    void layoutChanged();
    void layoutChartWidthChanged();
    void layoutChartHeightChanged();

    void ecgSettingChanged();
    void spo2SettingChanged();
    void respSettingChanged();
    void ibp1SettingChanged();
    void ibp2SettingChanged();
    void ibp3SettingChanged();
    void ibp4SettingChanged();
    void gasSettingChanged();


public slots:
    //signal
    void getEcgSignalResult(RepEcgResult data);
    void getSpo2SignalResult(RepSpO2Result data);
    void getRespSignalResult(RepRespResult data);
    void getIbp1SignalResult(RepIbpSignalResult data);
    void getIbp2SignalResult(RepIbpSignalResult data);
    void getIbp3SignalResult(RepIbpSignalResult data);
    void getIbp4SignalResult(RepIbpSignalResult data);
    void getGasSignalResult(RepGasResult data);
    //setting
    void getEcgSignalSetting(RepEcgSetting data);
    void getSpo2SignalSetting(RepSpo2Setting data);
    void getRespSignalSetting(RepRespSetting data);
    void getIbp1SignalSetting(RepIbpSetting data);
    void getIbp2SignalSetting(RepIbpSetting data);
    void getIbp3SignalSetting(RepIbpSetting data);
    void getIbp4SignalSetting(RepIbpSetting data);
    void getGasSignalSetting(RepGasSetting data);

    void getLayout(RepLayout data);

    void buffSize(int ecg,int spo2,int resp,int ibp1,int ibp2,int gas);

private slots:
    void handleDataReadyEcg12(const QVector<QVector<QPointF>> &data1, const QVector<QVector<QPointF>> &data2,const QVector<QVector<QPointF>> &data3);
    void handleDataReadyEcg(const QVector<QVector<QPointF>> &data1, const QVector<QVector<QPointF>> &data2,const QVector<QVector<QPointF>> &data3);
    void handleDataReadySpo2(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void handleDataReadyResp(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void handleDataReadyIbp(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void handleDataReadyIbp2(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void handleDataReadyGas(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void resetChart();

private:
    bool m_initialized;
    QThread m_workerThread;
    WSignal *m_worker;
    bool m_running{false};
    QElapsedTimer debounceTimer;
    bool m_freeze{false};
    int refreshRate=19;

    int m_currentAutoGain = ECG_GAIN_1;

    QVector<quint8> m_ecgDataBuff;
    QVector<quint8> m_spo2DataBuff;
    QVector<quint8> m_respDataBuff;
    QVector<quint8>  m_ibp1DataBuff;


    QPointer<QXYSeries> xySeries1;
    QPointer<QXYSeries> xySeries2;
    QPointer<QXYSeries> xySeries3;
    QPointer<QXYSeries> xySeries4;
    QPointer<QXYSeries> xySeries5;
    QPointer<QXYSeries> xySeries6;
    QPointer<QXYSeries> xySeries7;
    QPointer<QXYSeries> xySeries8;
    QPointer<QXYSeries> xySeries9;
    QPointer<QXYSeries> xySeries10;
    QPointer<QXYSeries> xySeries11;
    QPointer<QXYSeries> xySeries12;
    QPointer<QXYSeries> xySeries13;
    QPointer<QXYSeries> xySeries14;
    QPointer<QXYSeries> xySeries15;
    QPointer<QXYSeries> xySeries16;
    QPointer<QXYSeries> xySeries17;
    QPointer<QXYSeries> xySeries18;
    QPointer<QXYSeries> xySeries19;
    QPointer<QXYSeries> xySeries20;
    QPointer<QXYSeries> xySeries21;
    QPointer<QXYSeries> xySeries22;
    QPointer<QXYSeries> xySeries23;
    QPointer<QXYSeries> xySeries24;

    QPointer<QScatterSeries> paceI;
    QPointer<QScatterSeries> paceII;
    QPointer<QScatterSeries> paceIII;
    QPointer<QScatterSeries> paceaVR;
    QPointer<QScatterSeries> paceaVL;
    QPointer<QScatterSeries> paceaVF;
    QPointer<QScatterSeries> paceV1;
    QPointer<QScatterSeries> paceV2;
    QPointer<QScatterSeries> paceV3;
    QPointer<QScatterSeries> paceV4;
    QPointer<QScatterSeries> paceV5;
    QPointer<QScatterSeries> paceV6;

    RepEcgSetting _EcgSetting;
    RepSpo2Setting _Spo2Setting;
    RepRespSetting _RespSetting;
    RepIbpSetting _Ibp1Setting;
    RepIbpSetting _Ibp2Setting;
    RepIbpSetting _Ibp3Setting;
    RepIbpSetting _Ibp4Setting;
    RepGasSetting _GasSetting;


    RepLayout _Layout;

};

#endif // DSSIGNAL_H
