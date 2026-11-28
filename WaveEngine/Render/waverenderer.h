#pragma once

#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include "Core/WaveChannelRegistry.h"
#include "Core/wavechannel.h"
#include "Ingest/wavedataingestor.h"
#include "Layout/wavelayoutmanager.h"
#include "Settings/wavesettingscontroller.h"
#include "Text/bitmapfont.h"
#include "Text/textrenderer.h"
#include "Text/overlaymanager.h"
#include "rep_ipcGlobal_merged.h"



// یه helper ساده — می‌تونی توی waverenderer.h یا یه فایل جدا بذاری
struct RateCounter
{
    QElapsedTimer timer;
    int count = 0;

    void tick(const QString &label)
    {
        if(!timer.isValid())
            timer.start();

        count++;

        if(timer.elapsed() >= 1000)
        {
            qDebug() << label << "actual rate:" << count << "Hz";
            count = 0;
            timer.restart();
        }
    }
};
enum class ChannelType
{
    ECG,
    SPO2,
    RESP,
    IBP1,
    IBP2,
    IBP3,
    IBP4,
    GAS,

    Count
};
class WaveRenderer : protected QOpenGLFunctions
{
public:
    WaveRenderer();

    void initialize();
    void resize(int w, int h);
    void render();
    void drawCalibrationTick(WaveChannel &channel);

    void pushEcgPacket(const RepEcgResult& packet);
    void pushSpo2Packet(const RepSpO2Result&);
    void pushRespPacket(const RepRespResult&);
    void pushIbp1Packet(const RepIbpSignalResult&);
    void pushIbp2Packet(const RepIbpSignalResult&);
    void pushIbp3Packet(const RepIbpSignalResult&);
    void pushIbp4Packet(const RepIbpSignalResult&);
    void pushGasPacket(const  RepGasResult&);

    //ecg
    void sweepCallbackEcg(int value);
    void gainCallbackEcg(int value);
    void leadCallbackEcg(int value);
    void filterCallbackEcg(int value);
    void paceDetectCallbackEcg(bool value);
    void isActiveCallbackEcg(bool value);

    //spo2
    void sweepCallbackSpo2(int value);
    void sensivityCallbackSpo2(int value);
    void isActiveCallbackSpo2(bool value);

    //Resp
    void sweepCallbackResp(int value);
    void gainCallbackResp(int value);
    void leadCallbackResp(int value);
    void isActiveCallbackResp(bool value);

    //ibp1
    void sweepCallbackIbp(int value);
    void labelCallbackIbp(int value);
    void rengeCallbackIbp(int highScale,int lowScale);
    void isActiveCallbackIbp(bool value);

    //ibp2
    void sweepCallbackIbp2(int value);
    void labelCallbackIbp2(int value);
    void rengeCallbackIbp2(int highScale,int lowScale);
    void isActiveCallbackIbp2(bool value);

    //Gas
    void sweepCallbackGas(int value);
    void isActiveCallbackGas(bool value);
    void scaleCallbackIGas(int scale, int unit);
    void fillCallbackGas(bool value);
    void sidestreamCallbackGas(bool value);
    void autoScaleCallbackGas(int value);

    void setEcgCascadeLines(int lines);
    void setSpo2CascadeLines(int lines);
    void setRespCascadeLines(int lines);
    void setIbp1CascadeLines(int lines);
    void setIbp2CascadeLines(int lines);

    void setEcgSignalValid(bool valid);
    void setSpo2SignalValid(bool valid);
    void setRespSignalValid(bool valid);
    void setIbp1SignalValid(bool valid);
    void setIbp2SignalValid(bool valid);
    void setGasSignalValid(bool valid);

    void setEcg12SignalValid(int lead,bool valid);




    void updateChannel(WaveChannel &channel);
    void drawChannel(WaveChannel &channel);
    void drawLineStrip(WaveChannel &channel, int first, int count, bool forceDashed);

    void startSignal();
    void stopSignal();
    void resetSignal();
    void freezeSignal(bool enable);

    void setLayout(const RepLayout &layout);
    void updateLayout();

    void updateOverlay();

    void drawReference(WaveChannel &channel);

    void setCursorGapWidth(float pixels);
    void setCursorLeadWidth(float pixels);

    void setPixelPerMM(float value);

    void drawPaceMarkers(WaveChannel &channel);

    void drawFreezeMarkers(WaveChannel &channel);

    void updateIbpScaleText(
        int channel,
        int unit,
        int highScale,
        int lowScale);


private:


    QOpenGLShaderProgram m_program;

    int m_ibp1LowScale = 50;
    int m_ibp1HighScale = 120;
    int m_ibp2LowScale = 50;
    int m_ibp2HighScale = 120;


    static constexpr int WaveWidth = 1920;

    int m_head = 0;
    std::array< WaveChannel, static_cast<int>(ChannelType::Count) > m_channels;


    WaveChannel& ecg = m_channels[(int)ChannelType::ECG];
    WaveChannel& spo2 = m_channels[(int)ChannelType::SPO2];
    WaveChannel& resp = m_channels[(int)ChannelType::RESP];
    WaveChannel& ibp1 = m_channels[(int)ChannelType::IBP1];
    WaveChannel& ibp2 = m_channels[(int)ChannelType::IBP2];
    WaveChannel& gas = m_channels[(int)ChannelType::GAS];

    std::array<WaveChannel, 12> m_ecgFullScreen;

    WaveChannelRegistry m_registry{ecg, spo2, resp, ibp1, ibp2, gas, m_ecgFullScreen};
    WaveDataIngestor m_ingestor{m_registry};
    WaveSettingsController m_settings{m_registry, m_ingestor};
    WaveLayoutManager m_layoutManager{m_registry, m_settings};


    bool m_started = true;

    bool m_freezed = false;

    RepLayout m_layout;

    OverlayManager m_overlay;

    BitmapFont m_font;

    TextRenderer m_textRenderer;


    int m_viewportWidth  = 1920;
    int m_viewportHeight = 1080;
};
