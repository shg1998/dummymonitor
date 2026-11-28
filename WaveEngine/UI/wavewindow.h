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
    RepIbpSetting m_ibp1SignalSetting;
    RepIbpSetting m_ibp2SignalSetting;

    bool m_hasIbp1SignalSetting = false;
    bool m_hasIbp2SignalSetting = false;

    bool m_isFirstEcgSetting = true;
    RepEcgSetting m_EcgSetting;
    bool m_layoutReady = false;
    QElapsedTimer m_startTimer;
    // last resort if BedUI never reveals its UI (not started, crashed): the splash would otherwise stay up for ever
    static const int LAYOUT_WAIT_TIMEOUT_MS = 60000;

    // ─── Splash (لوگو + شعار + لودینگ) تا آماده شدن UI ───────────────────────
    // به‌جای صفحه‌ی خالی، تا وقتی Frontend رابط کامل‌شده‌اش را نشان نداده splash رسم می‌شود (پنجره‌ی Frontend تا آن لحظه
    // کاملا شفاف است و فقط همین splash دیده می‌شود).
    // پایان: (حداقل SPLASH_MIN_MS از شروع نمایش) و (SPLASH_SETTLE_MS بعد از ساخته شدن فایل marker توسط Frontend) یا timeout.
    void restoreRendererGlState();

    SplashPainter m_splash;
    bool m_splashActive = true;
    bool m_firstLayoutSeen = false;
    bool m_interfaceLoading = false;
    qint64 m_layoutReadyAtMs = 0;
    qint64 m_splashStartWallMs = 0;
    int m_glWidth = 0;
    int m_glHeight = 0;

    // BedUI creates a marker file when it reveals its finished UI (main.qml -> dsDevice.uiRevealed()). The splash ends
    // SPLASH_SETTLE_MS after the marker appears and not before: BedUI builds its UI while its window is fully
    // transparent, its replica connects, the layout reaches this process, and the user sees only this splash, which keeps
    // moving whatever BedUI's main thread is doing. The layout arrives long before the marker, so the charts are ready
    // when the splash ends.
    bool uiMarkerPresent() const;
    bool m_uiVisible = false;
    qint64 m_uiVisibleAtMs = 0;
    qint64 m_lastMarkerCheckMs = 0;
    qint64 m_startWallMs = 0;

    static const int SPLASH_MIN_MS = 2500;
    // the UI of BedUI fades in over 200 ms from the moment it writes the marker; the splash ends a little after that
    static const int SPLASH_SETTLE_MS = 250;
};
