#pragma once

#include <QOpenGLWindow>
#include <QOpenGLFunctions>
#include <QElapsedTimer>

#include "Ingest/wavedataingestor.h"
#include "rep_ipcGlobal_merged.h"
#include "Render/waverenderer.h"
#include "splashpainter.h"
enum class WaveType
{
    ECG,
    RESP,
    SPO2,
    IBP1,
    IBP2,
    IBP3,
    IBP4,
    CO2
};
struct Viewport
{
    int x;
    int y;
    int width;
    int height;
};
struct WaveItem
{
    WaveType type;

    WaveRenderer* renderer;

    Viewport viewport;
};

class WaveWindow :
        public QOpenGLWindow,
        protected QOpenGLFunctions
{
public:

    WaveWindow();

    void startSignal();

    void stopSignal();

    void resetSignal();

    void freezeSignal(bool enable);

public slots:
    //signal
    void pushEcgPacket(const RepEcgResult &data);
    void pushSpo2Packet(const RepSpO2Result &data);
    void pushRespPacket(const RepRespResult &data);
    void pushIbp1Packet(const RepIbpSignalResult &data);
    void pushIbp2Packet(const RepIbpSignalResult &data);
    void pushIbp3Packet(const RepIbpSignalResult &data);
    void pushIbp4Packet(const RepIbpSignalResult &data);
    void pushGasPacket(const RepGasResult &data);
    //setting
    void getEcgSignalSetting(RepEcgSetting data);
    void getSpo2SignalSetting(RepSpo2Setting data);
    void getRespSignalSetting(RepRespSetting data);
    void getIbp1SignalSetting(RepIbpSetting data);
    void getIbp2SignalSetting(RepIbpSetting data);
    void getIbp3SignalSetting(RepIbpSetting data);
    void getIbp4SignalSetting(RepIbpSetting data);
    void getGasSignalSetting(RepGasSetting data);
    //leadoff
    void getEcgLeadOff(RepEcgParamResult data);
    void getEcgFlag(RepEcgFlag data);
    void getRainbow(RepRainbow data);
    void getRespLeadOff(RepRespFlag data);
    void getIbpLeadOff(RepIbpParamResult data);
    void getIbp2LeadOff(RepIbpParamResult data);
    void getGasParamData(RepGasParamResult data);


    void getLayout(const RepLayout &data);


protected:

    void initializeGL() override;
    void resizeGL(int w,int h) override;
    void paintGL() override;

private:

    WaveRenderer m_renderer;

    RepLayout _Layout;

    int m_ecgLead;

    bool m_respLeadValid = false;
    bool m_ecgLeadValid = false;


    RepRespSetting m_respSetting;

    bool m_isFirstEcgSetting = true;
    RepEcgSetting m_EcgSetting;
    bool m_layoutReady = false;
    QElapsedTimer m_startTimer;
    static const int LAYOUT_WAIT_TIMEOUT_MS = 25000;

    // ─── Splash (لوگو + شعار + لودینگ) تا آماده شدن UI ───────────────────────
    // به‌جای صفحه‌ی خالی، تا وقتی Frontend چیدمان واقعی را نفرستاده و کمی «جا نیفتاده» splash رسم می‌شود.
    // پایان: (حداقل SPLASH_MIN_MS از شروع نمایش) و (SPLASH_SETTLE_MS بعد از آماده شدن layout) یا timeout.
    // SPLASH_SETTLE_MS عمدا کمتر از سکون ۵۰۰ms پوشش Frontend است تا نمودارها قبل از برداشته شدن پوشش آماده باشند.
    void restoreRendererGlState();

    SplashPainter m_splash;
    bool m_splashActive = true;
    bool m_firstLayoutSeen = false;
    bool m_interfaceLoading = false;
    qint64 m_layoutReadyAtMs = 0;
    qint64 m_splashStartWallMs = 0;
    int m_glWidth = 0;
    int m_glHeight = 0;
    static const int SPLASH_MIN_MS = 2500;
    static const int SPLASH_SETTLE_MS = 400;
};
