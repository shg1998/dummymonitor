#include "wavewindow.h"

#include <QOpenGLContext>
#include <QPainter>
#include <QDateTime>

WaveWindow::WaveWindow()
{
    m_startTimer.start();
}

void WaveWindow::startSignal()
{
    m_renderer.startSignal ();
}

void WaveWindow::stopSignal()
{
    m_renderer.stopSignal ();
}

void WaveWindow::resetSignal()
{
    m_renderer.resetSignal();
}

void WaveWindow::freezeSignal(bool enable)
{
    m_renderer.freezeSignal (enable);
}

void WaveWindow::pushEcgPacket(const RepEcgResult &packet)
{
    m_renderer.pushEcgPacket(packet);
}

void WaveWindow::pushSpo2Packet(const RepSpO2Result &packet)
{
    m_renderer.pushSpo2Packet (packet);
}

void WaveWindow::pushRespPacket(const RepRespResult &packet)
{
    if(!packet.respData().isEmpty () && m_respSetting.isModuleActive ()){
        m_renderer.pushRespPacket (packet);
    }
}

void WaveWindow::pushIbp1Packet(const RepIbpSignalResult &packet)
{
    m_renderer.pushIbp1Packet (packet);
}

void WaveWindow::pushIbp2Packet(const RepIbpSignalResult &packet)
{
    m_renderer.pushIbp2Packet (packet);
}

void WaveWindow::pushIbp3Packet(const RepIbpSignalResult &packet)
{
  //  m_renderer.pushIbp3Packet (packet);
}

void WaveWindow::pushIbp4Packet(const RepIbpSignalResult &packet)
{
   // m_renderer.pushIbp4Packet (packet);
}

void WaveWindow::pushGasPacket(const RepGasResult &packet)
{
    if(!packet.Data ().isEmpty () && !m_respSetting.isModuleActive()){
        m_renderer.pushGasPacket (packet);
        m_renderer.autoScaleCallbackGas (packet.autoscale ());
    }
}

void WaveWindow::getEcgSignalSetting(RepEcgSetting data)
{
    if (m_isFirstEcgSetting || m_EcgSetting.sweep() != data.sweep())
        m_renderer.sweepCallbackEcg(data.sweep());

    if (m_isFirstEcgSetting || m_EcgSetting.gain() != data.gain())
        m_renderer.gainCallbackEcg(data.gain());

    if (m_isFirstEcgSetting || m_EcgSetting.lead() != data.lead())
    {
        m_ecgLead = data.lead();
        m_renderer.leadCallbackEcg(data.lead());
    }

    if (m_isFirstEcgSetting || m_EcgSetting.filter() != data.filter())
        m_renderer.filterCallbackEcg(data.filter());

    if (m_isFirstEcgSetting || m_EcgSetting.paceDetect() != data.paceDetect())
        m_renderer.paceDetectCallbackEcg(data.paceDetect());

    if (m_isFirstEcgSetting || m_EcgSetting.isModuleActive() != data.isModuleActive())
        m_renderer.isActiveCallbackEcg(data.isModuleActive());

    // ذخیره مقادیر جدید
    m_EcgSetting = data;

    // از این به بعد فقط تغییرات callback می‌شوند
    m_isFirstEcgSetting = false;
}

void WaveWindow::getSpo2SignalSetting(RepSpo2Setting data)
{
    m_renderer.sweepCallbackSpo2 (data.plethSweep ());

    m_renderer.sensivityCallbackSpo2 (data.sensivityMode ());

    m_renderer.isActiveCallbackSpo2 (data.isModuleActive ());
}

void WaveWindow::getRespSignalSetting(RepRespSetting data)
{
    m_respSetting = data;

    m_renderer.sweepCallbackResp (data.sweep ());

    m_renderer.gainCallbackResp (data.gain ());

    m_renderer.leadCallbackResp (data.lead ());

    m_renderer.isActiveCallbackResp (data.isModuleActive ());

}

void WaveWindow::getIbp1SignalSetting(RepIbpSetting data)
{
    m_renderer.sweepCallbackIbp (data.sweep ());

    m_renderer.labelCallbackIbp (data.label ());

    m_renderer.rengeCallbackIbp(data.highScale (),data.lowScale ());

    m_renderer.isActiveCallbackIbp (data.isModuleActive ());
}

void WaveWindow::getIbp2SignalSetting(RepIbpSetting data)
{
    m_renderer.sweepCallbackIbp2 (data.sweep ());

    m_renderer.labelCallbackIbp2 (data.label ());

    m_renderer.rengeCallbackIbp2(data.highScale (),data.lowScale ());

    m_renderer.isActiveCallbackIbp2 (data.isModuleActive ());
}

void WaveWindow::getIbp3SignalSetting(RepIbpSetting data)
{

}

void WaveWindow::getIbp4SignalSetting(RepIbpSetting data)
{

}

void WaveWindow::getGasSignalSetting(RepGasSetting data)
{
    m_renderer.isActiveCallbackGas (data.isModuleActive ());

    m_renderer.sweepCallbackGas (data.sweep ());

    m_renderer.scaleCallbackIGas(
                data.scale(),
                data.co2Unit()
                );

    m_renderer.fillCallbackGas (data.fillSignal ());
}

void WaveWindow::getGasParamData(RepGasParamResult data)
{
    m_renderer.sidestreamCallbackGas (data.isSidestream ());
}

void WaveWindow::getEcgLeadOff(RepEcgParamResult data)
{

    const QMap<int, bool> leadOff = data.leadOff();

    for (auto it = leadOff.constBegin(); it != leadOff.constEnd(); ++it) {
        const int leadIndex = it.key();
        const bool isOff = it.value();

        if(m_ecgLead == leadIndex){
            m_renderer.setEcgSignalValid(!isOff);
        }

        m_renderer.setEcg12SignalValid (leadIndex,!isOff);

    }
}

void WaveWindow::getEcgFlag(RepEcgFlag data)
{

    m_ecgLeadValid = !data.noCable();

    //        qDebug() << "ECG:"
    //                 << "noCable =" << data.noCable()
    //                 << "m_ecgLeadValid =" << m_ecgLeadValid
    //                 << "m_respLeadValid =" << m_respLeadValid
    //                 << "result =" << (m_respLeadValid || m_ecgLeadValid);

    m_renderer.setRespSignalValid(
                m_respLeadValid && m_ecgLeadValid
                );
}

void WaveWindow::getRainbow(RepRainbow data)
{

    m_renderer.setSpo2SignalValid (data.exceptions3_1 () == 0x1 || data.exceptions3_1 () == 0x80?false:true);
}

void WaveWindow::getRespLeadOff(RepRespFlag data)
{
    m_respLeadValid = !data.checkLead();

    //        qDebug() << "RESP:"
    //                 << "checkLead =" << data.checkLead()
    //                 << "m_respLeadValid =" << m_respLeadValid
    //                 << "m_ecgLeadValid =" << m_ecgLeadValid
    //                 << "result =" << (m_respLeadValid || m_ecgLeadValid);

    m_renderer.setRespSignalValid(
                m_respLeadValid && m_ecgLeadValid
                );
}

void WaveWindow::getIbpLeadOff(RepIbpParamResult data)
{

    m_renderer.setIbp1SignalValid (data.msgFlag () == IBP_FLAG_NO_SENSOR?false:true);
}

void WaveWindow::getIbp2LeadOff(RepIbpParamResult data)
{
    m_renderer.setIbp2SignalValid (data.msgFlag () == IBP_FLAG_NO_SENSOR?false:true);
}

void WaveWindow::getLayout(const RepLayout &data)
{
    if (!m_firstLayoutSeen) {
        m_firstLayoutSeen = true;
        m_interfaceLoading = true;   // ارتباط با CU برقرار شده => "Loading interface"

        // اگر همان اولین layout دریافتی قبلا box واقعی دارد، یعنی Frontend از قبل بالاست
        // (مثلا ری‌استارت جداگانه‌ی این سرویس) => splash لازم نیست.
        if (data.boxHeightEcg() > 0)
            m_splashActive = false;
    }

    if(_Layout.signalStart() != data.signalStart())
    {
        startSignal();
    }

    if(_Layout.signalStop() != data.signalStop())
    {
        stopSignal();
    }

    if(_Layout.signalReset() != data.signalReset())
    {
        resetSignal();
    }

    if(_Layout.signalFreeze() != data.signalFreeze())
    {
        freezeSignal(data.signalFreeze());
    }

    //  qDebug() << "_Layout: " << data.boxHeightEcg ();

    // مهم: باید همه‌ی این فیلدها بعد از تریگر شدن توی _Layout هم
    // آپدیت بشن -- وگرنه دفعه‌ی بعد مقایسه‌ی تغییر نسبت به یه
    // مقدار قدیمی/پیش‌فرض انجام می‌شه و دیگه هیچ‌وقت trigger نمی‌شه
    _Layout.setSignalStart(data.signalStart());
    _Layout.setSignalStop(data.signalStop());
    _Layout.setSignalReset(data.signalReset());
    _Layout.setSignalFreeze(data.signalFreeze());

    if (_Layout.chartWidth() != data.chartWidth()) {
        _Layout.setChartWidth(data.chartWidth());
        m_renderer.setLayout(data);
    }

    if (_Layout.chartHeight() != data.chartHeight()) {
        _Layout.setChartHeight(data.chartHeight());
        m_renderer.setLayout(data);
    }

    if (_Layout.boxHeightEcg() != data.boxHeightEcg ()) {
        _Layout.setBoxHeightEcg (data.boxHeightEcg());
        m_renderer.setLayout(data);
    }

   
    if (!m_layoutReady
            && _Layout.chartWidth() > 0
            && _Layout.chartHeight() > 0
            && _Layout.boxHeightEcg() > 0) {
        m_layoutReady = true;
        m_layoutReadyAtMs = m_startTimer.elapsed();
    }

}



void WaveWindow::initializeGL()
{
    initializeOpenGLFunctions();

    m_renderer.initialize();
}

void WaveWindow::resizeGL(int w, int h)
{
    m_glWidth = w;
    m_glHeight = h;
    m_renderer.resize(w,h);
}

// QPainter (موتور OpenGL) بعد از رسم splash وضعیت GL را عوض می‌کند (مثلا blending را خاموش می‌کند)،
// ولی WaveRenderer این وضعیت‌ها را فقط یک‌بار در initialize() تنظیم کرده؛ اینجا همان‌ها را برمی‌گردانیم.
void WaveWindow::restoreRendererGlState()
{
    glViewport(0, 0, m_glWidth, m_glHeight);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_SCISSOR_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void WaveWindow::paintGL()
{
    if (m_splashActive) {
        const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
        if (m_splashStartWallMs == 0)
            m_splashStartWallMs = nowMs;

        const qint64 shownMs = nowMs - m_splashStartWallMs;
        const qint64 elapsed = m_startTimer.elapsed();
        const bool settled = m_layoutReady && (elapsed - m_layoutReadyAtMs) >= SPLASH_SETTLE_MS;

        if ((shownMs >= SPLASH_MIN_MS && settled) || elapsed >= LAYOUT_WAIT_TIMEOUT_MS) {
            m_splashActive = false;
            restoreRendererGlState();
        } else {
            {
                QPainter painter(this);
                m_splash.paint(painter, size(), nowMs, shownMs, m_interfaceLoading);
            }
            update();
            return;
        }
    }

    m_renderer.render();

    update();
}
