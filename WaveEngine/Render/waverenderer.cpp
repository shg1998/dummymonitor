#include "waverenderer.h"
#include "Core/SharedClock.h"
#include "Core/DisplayCalibration.h"
#include "extra/ibppressure.h"


WaveRenderer::WaveRenderer()
{
    m_layout.setChartWidth (1410);
    m_layout.setChartHeight(886);


    ecg.setRect(QRectF(0,50,1409.7,300));

    spo2.setRect(QRectF(0,350,1409.7,189));

    resp.setRect(QRectF(0,550,1409.7,180));

    ibp1.setRect(QRectF(0,700,1409.7,215));

    ibp2.setRect(QRectF(0,700,1409.7,215));

    gas.setRect(QRectF(0,550,1409.7,180));


    ecg.setColor(Qt::green);

    spo2.setColor(QColor("#9400D3"));

    resp.setColor(Qt::yellow);

    ibp1.setColor(Qt::red);

    ibp2.setColor(QColor("#1E90FF"));

    gas.setColor(Qt::yellow);



    ecg.t_title.text = "ECG";
    ecg.t_title.color = QColor(Qt::green).darker(150);
    ecg.t_title.size = 42;
    ecg.t_lead.color = QColor(Qt::green).darker(150);
    ecg.t_gain.color = QColor(Qt::green).darker(150);
    ecg.t_sweep.color = QColor(Qt::green).darker(150);
    ecg.t_filter.color = QColor(Qt::green).darker(150);
    ecg.t_mv.color = QColor(Qt::white).darker(150);
    ecg.t_mv.text = "1mV";

    spo2.t_title.text = "Pleth";
    spo2.t_title.color = QColor("#9400D3").darker(150);
    spo2.t_sweep.color = QColor("#9400D3").darker(150);
    spo2.t_sensivity.color = QColor("#9400D3").darker(150);

    resp.t_title.text = "RESP";
    resp.t_title.color = QColor(Qt::yellow).darker(150);
    resp.t_sweep.color = QColor(Qt::yellow).darker(150);
    resp.t_gain.color = QColor(Qt::yellow).darker(150);
    resp.t_lead.color = QColor(Qt::yellow).darker(150);


    ibp1.t_title.text = "IBP";
    ibp1.t_title.color = QColor(Qt::red).darker(150);
    ibp1.t_sweep.color =  QColor(Qt::red).darker(150);
    ibp1.t_highScale.color =  QColor(Qt::white).darker(150);
    ibp1.t_midScale.color =  QColor(Qt::white).darker(150);
    ibp1.t_lowScale.color =  QColor(Qt::white).darker(150);

    ibp2.setVisible (false);
    ibp2.t_title.text = "IBP";
    ibp2.t_title.color = ibp2.color().darker(150);
    ibp2.t_sweep.color = ibp2.color().darker(150);
    ibp2.t_highScale.color =  QColor(Qt::white).darker(150);
    ibp2.t_midScale.color =  QColor(Qt::white).darker(150);
    ibp2.t_lowScale.color =  QColor(Qt::white).darker(150);

    gas.t_title.text = "CO2";
    gas.t_title.color = QColor(Qt::yellow).darker(150);
    gas.t_sweep.color = QColor(Qt::yellow).darker(150);
    gas.t_gain.color = QColor(Qt::yellow).darker(150);
    gas.t_highScale.color = QColor(Qt::white).darker(150);
    gas.t_lowScale.color = QColor(Qt::white).darker(150);


    ecg.setSampleRate(400);
    resp.setSampleRate(100);
    spo2.setSampleRate(100);
    ibp1.setSampleRate(200);
    ibp2.setSampleRate(200);
    gas.setSampleRate(400);


    ibp1.setReferenceLines (true);
    ibp2.setReferenceLines (false);


    m_ecgFullScreen[0].t_title.text = "I";
    m_ecgFullScreen[1].t_title.text = "II";
    m_ecgFullScreen[2].t_title.text = "III";
    m_ecgFullScreen[3].t_title.text = "aVR";
    m_ecgFullScreen[4].t_title.text = "aVL";
    m_ecgFullScreen[5].t_title.text = "aVF";
    m_ecgFullScreen[6].t_title.text = "V1";
    m_ecgFullScreen[7].t_title.text = "V2";
    m_ecgFullScreen[8].t_title.text = "V3";
    m_ecgFullScreen[9].t_title.text = "V4";
    m_ecgFullScreen[10].t_title.text = "V5";
    m_ecgFullScreen[11].t_title.text = "V6";

    m_ecgFullScreen[0].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[1].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[2].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[3].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[4].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[5].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[6].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[7].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[8].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[9].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[10].t_title.color = QColor(Qt::green).darker(150);
    m_ecgFullScreen[11].t_title.color = QColor(Qt::green).darker(150);


    setCursorGapWidth(1.0f);
    setCursorLeadWidth(4.0f);

    ecg.setAbsoluteScale(true);//gain standard
    spo2.setAbsoluteScale (false);//FitToRect
    resp.setAbsoluteScale (false);//FitToRect
    ibp1.setAbsoluteScale (false);//FitToRect
    ibp2.setAbsoluteScale (false);//FitToRect
    gas.setAbsoluteScale (false);//FitToRect
    for(auto &lead : m_ecgFullScreen)
        lead.setAbsoluteScale(true);//gain standard



    ecg.setPaceMarkerHeight(0.3f);
    for(auto &lead : m_ecgFullScreen)
        lead.setPaceMarkerHeight(0.3f);



    ReleaseTuning baseTuning;
    baseTuning.renderDelayMs = 300;
    // baseTuning.correctionKp = 0.0002f;
    baseTuning.maxCorrectionFraction = 1.0f;

    ecg.setReleaseTuning(baseTuning);
    spo2.setReleaseTuning(baseTuning);
    resp.setReleaseTuning(baseTuning);
    ibp1.setReleaseTuning(baseTuning);
    ibp2.setReleaseTuning(baseTuning);
    gas.setReleaseTuning(baseTuning);

    for(auto &lead : m_ecgFullScreen)
        lead.setReleaseTuning(baseTuning);


}

void WaveRenderer::initialize()
{

    m_font.load(
                ":/Fonts/Text/Font/Roboto20_0.png",
                ":/Fonts/Text/Font/Roboto20.fnt");

    // qDebug()<<"m_font: "<< m_font.texture();

    m_textRenderer.initialize();


    m_textRenderer.setFont(&m_font);


    initializeOpenGLFunctions();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    //fill
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_program.addShaderFromSourceCode(
                QOpenGLShader::Vertex,
                R"(

               attribute vec2 position;

               void main()
               {
                   gl_Position = vec4(position, 0.0, 1.0);
               }

               )");

    m_program.addShaderFromSourceCode(
                QOpenGLShader::Fragment,
                R"(

#ifdef GL_ES
precision mediump float;
#endif

uniform vec4 uColor;
uniform float uDashed;
uniform float uDashPeriod;

void main()
{
    if(uDashed > 0.5)
    {
        float phase = mod(gl_FragCoord.x, uDashPeriod);

        if(phase > uDashPeriod * 0.5)
            discard;
    }

    gl_FragColor = uColor;
}

)");

    m_program.link();

    for(auto &channel : m_channels)
    {
        channel.vbo().create();
        channel.referenceVbo().create();
        channel.paceVbo().create();
        channel.fillVbo().create();
        channel.calibrationVbo().create();
        channel.freezeVbo().create();


        channel.vbo().bind();

        channel.vbo().allocate(
                    channel.buffer().data(),
                    sizeof(Vertex) * WaveBuffer::MaxVertex);   // به‌جای channel.buffer().size()

        channel.vbo().release();


        channel.fillVbo().bind();     // ← جدید
        channel.fillVbo().allocate(sizeof(Vertex) * WaveBuffer::MaxVertex * 2);
        channel.fillVbo().release();


        channel.buildReference();
    }

    for(auto &lead : m_ecgFullScreen)
    {
        lead.vbo().create();

        lead.paceVbo().create();

        lead.calibrationVbo().create();

        lead.freezeVbo().create();

        lead.vbo().bind();

        lead.vbo().allocate(
                    lead.buffer().data(),
                    sizeof(Vertex) * WaveBuffer::MaxVertex);   // به‌جای lead.buffer().size()

        lead.vbo().release();

        lead.setColor(Qt::green);

        lead.setSampleRate(400);

        lead.sweep().setSweepMM(25);
    }

}
void WaveRenderer::render()
{

    //    if(m_freezed)
    //        return;

    //--------------------------------------------------
    // Update Channels
    //--------------------------------------------------

    for(auto &channel : m_channels)
        updateChannel(channel);

    for(auto &lead : m_ecgFullScreen)
        updateChannel(lead);



    //--------------------------------------------------
    // Clear
    //--------------------------------------------------

    glClearColor(0.04706f, 0.04706f, 0.06275f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    //--------------------------------------------------
    // Draw
    //--------------------------------------------------

    m_program.bind();

    int location =
            m_program.attributeLocation("position");

    m_program.enableAttributeArray(location);

    for(auto &channel : m_channels){
        drawReference(channel);


        drawChannel(channel);

        drawFreezeMarkers(channel);

        drawPaceMarkers(channel);


        drawCalibrationTick(channel);

    }

    for(auto &lead : m_ecgFullScreen){

        drawChannel(lead);

        drawFreezeMarkers(lead);

        drawPaceMarkers(lead);

        drawCalibrationTick(lead);

    }

    m_program.disableAttributeArray(location);

    m_program.release();

    //text

    updateOverlay();

    m_textRenderer.render(m_overlay);
}

void WaveRenderer::drawCalibrationTick(WaveChannel &channel)
{
    if(!channel.isVisible())
        return;

    if(channel.calibrationVertices().empty())
        return;

    channel.calibrationVbo().bind();

    int location = m_program.attributeLocation("position");
    glVertexAttribPointer(location, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glEnableVertexAttribArray(location);

    QColor c = channel.t_mv.color;
    m_program.setUniformValue(
                "uColor",
                QVector4D(c.redF(), c.greenF(), c.blueF(), 1.0f));   // رنگ خود کانال
    m_program.setUniformValue("uDashed", 0.0f);

    glLineWidth(6.0f);

    glDrawArrays(GL_LINES, 0, int(channel.calibrationVertices().size()));

    glDisableVertexAttribArray(location);
    channel.calibrationVbo().release();
}
void WaveRenderer::pushEcgPacket(const RepEcgResult &packet)
{

    m_ingestor.pushEcgPacket(packet);

    m_settings.reportMeasuredEcgGain(packet.gain());

}

void WaveRenderer::pushSpo2Packet(const RepSpO2Result &packet)
{

    m_ingestor.pushSpo2Packet(packet);
}

void WaveRenderer::pushRespPacket(const RepRespResult &packet)
{

    m_ingestor.pushRespPacket(packet);
}

void WaveRenderer::pushIbp1Packet(const RepIbpSignalResult &packet)
{

    m_ingestor.pushIbp1Packet(packet);
}

void WaveRenderer::pushIbp2Packet(const RepIbpSignalResult &packet)
{
    m_ingestor.pushIbp2Packet(packet);
}

void WaveRenderer::pushIbp3Packet(const RepIbpSignalResult &)
{
    if(m_freezed)
        return;
}

void WaveRenderer::pushIbp4Packet(const RepIbpSignalResult &)
{
    if(m_freezed)
        return;
}

void WaveRenderer::pushGasPacket(const RepGasResult &packet)
{
    m_ingestor.pushGasPacket(packet);
}

void WaveRenderer::sweepCallbackEcg(int value)
{
    m_settings.sweepCallbackEcg(value);
}

void WaveRenderer::gainCallbackEcg(int value)
{
    m_settings.gainCallbackEcg(value);

    m_layoutManager.updateLayout();
}
void WaveRenderer::sweepCallbackSpo2(int value)
{
    m_settings.sweepCallbackSpo2(value);

}

void WaveRenderer::sensivityCallbackSpo2(int value)
{
    m_settings.sensivityCallbackSpo2(value);
}

void WaveRenderer::isActiveCallbackSpo2(bool value)
{
    m_settings.isActiveCallbackSpo2(value);

    m_registry.resetAll();

    m_layoutManager.updateLayout ();
}

void WaveRenderer::sweepCallbackResp(int value)
{
    m_settings.sweepCallbackResp(value);
}

void WaveRenderer::gainCallbackResp(int value)
{
    m_settings.gainCallbackResp(value);
}

void WaveRenderer::leadCallbackResp(int value)
{
    m_settings.leadCallbackResp(value);
}

void WaveRenderer::isActiveCallbackResp(bool value)
{
    m_settings.isActiveCallbackResp(value);

    m_registry.resetAll();

    m_layoutManager.updateLayout ();
}

void WaveRenderer::sweepCallbackIbp(int value)
{
    m_settings.sweepCallbackIbp(value);
}

void WaveRenderer::labelCallbackIbp(int value)
{

    m_settings.labelCallbackIbp(value);

}

void WaveRenderer::rengeCallbackIbp(int highScale, int lowScale)
{
    if(highScale <= lowScale)
        return;

    m_ibp1LowScale = lowScale;
    m_ibp1HighScale = highScale;

    m_settings.rengeCallbackIbp(highScale, lowScale);
}

void WaveRenderer::isActiveCallbackIbp(bool value)
{
    m_settings.isActiveCallbackIbp(value);

    m_registry.resetAll();

    m_layoutManager.updateLayout ();
}

void WaveRenderer::sweepCallbackIbp2(int value)
{
    m_settings.sweepCallbackIbp2(value);

}

void WaveRenderer::labelCallbackIbp2(int value)
{
    m_settings.labelCallbackIbp2(value);
}

void WaveRenderer::rengeCallbackIbp2(int highScale, int lowScale)
{
    if(highScale <= lowScale)
        return;

    m_ibp2LowScale = lowScale;
    m_ibp2HighScale = highScale;

    m_settings.rengeCallbackIbp2(highScale, lowScale);
}

void WaveRenderer::isActiveCallbackIbp2(bool value)
{
    m_settings.isActiveCallbackIbp2(value);

    m_registry.resetAll();

    m_layoutManager.updateLayout ();
}

void WaveRenderer::sweepCallbackGas(int value)
{
    m_settings.sweepCallbackGas(value);
}

void WaveRenderer::isActiveCallbackGas(bool value)
{
    m_settings.isActiveCallbackGas(value);

    m_registry.resetAll();

    m_layoutManager.updateLayout ();
}

void WaveRenderer::scaleCallbackIGas(int scale, int unit)
{
    m_settings.scaleCallbackIGas(scale, unit);
}

void WaveRenderer::fillCallbackGas(bool value)
{
    m_settings.fillCallbackGas(value);
}

void WaveRenderer::sidestreamCallbackGas(bool value)
{
    m_settings.sidestreamCallbackGas(value);
}

void WaveRenderer::autoScaleCallbackGas(int value)
{
    m_settings.autoScaleCallbackGas(value);
}


void WaveRenderer::leadCallbackEcg(int value)
{
    m_settings.leadCallbackEcg(value);
}

void WaveRenderer::filterCallbackEcg(int value)
{
    m_settings.filterCallbackEcg (value);

}

void WaveRenderer::paceDetectCallbackEcg(bool value)
{
    m_settings.paceDetectCallbackEcg (value);
}

void WaveRenderer::isActiveCallbackEcg(bool value)
{
    m_settings.isActiveCallbackEcg(value);

    m_registry.resetAll();

    m_layoutManager.updateLayout ();
}

void WaveRenderer::setEcgCascadeLines(int lines)
{
    ecg.setCascadeLines(lines);
    resetSignal();
}

void WaveRenderer::setSpo2CascadeLines(int lines)
{
    spo2.setCascadeLines(lines);
    resetSignal();
}

void WaveRenderer::setRespCascadeLines(int lines)
{
    resp.setCascadeLines(lines);
    resetSignal();
}

void WaveRenderer::setIbp1CascadeLines(int lines)
{
    ibp1.setCascadeLines(lines);
    resetSignal();
}

void WaveRenderer::setIbp2CascadeLines(int lines)
{

}

void WaveRenderer::setEcgSignalValid(bool valid)
{
    m_settings.setEcgSignalValid(valid);
}

void WaveRenderer::setSpo2SignalValid(bool valid)
{
    m_settings.setSpo2SignalValid(valid);
}

void WaveRenderer::setRespSignalValid(bool valid)
{
    m_settings.setRespSignalValid(valid);
}

void WaveRenderer::setIbp1SignalValid(bool valid)
{
    m_settings.setIbp1SignalValid(valid);
}

void WaveRenderer::setIbp2SignalValid(bool valid)
{
    m_settings.setIbp2SignalValid(valid);
}

void WaveRenderer::setGasSignalValid(bool valid)
{
    m_settings.setGasSignalValid(valid);
}

void WaveRenderer::setEcg12SignalValid(int lead, bool valid)
{
    m_settings.setEcg12SignalValid(lead,valid);
}

void WaveRenderer::updateChannel(WaveChannel &channel)
{
    bool visible = channel.isVisible();

    channel.syncSweepGeometry();

    if(channel.absoluteScale() && channel.consumeCalibrationTickRequest())
    {


        float heightPixels =
                channel.calibrationTickHeightMm() * channel.transform().pixelPerMM();



        Vertex top, bottom;

        channel.transform().calibrationTickBoundsAtPixel(
                    channel.calibrationTickPosition(),   // ← به‌جای columnIndex/yOffset
                    heightPixels,
                    top, bottom);

        channel.calibrationVertices().push_back(top);
        channel.calibrationVertices().push_back(bottom);

        if(channel.calibrationVbo().isCreated())
        {
            channel.calibrationVbo().bind();
            channel.calibrationVbo().allocate(
                        channel.calibrationVertices().data(),
                        channel.calibrationVertices().size() * sizeof(Vertex));
            channel.calibrationVbo().release();
        }
    }

    // فریز یعنی سیگنال دقیقاً همین‌جا بایسته -- حتی نمونه‌های مونده تو صف
    // (renderDelayMs) هم دیگه رسم نمی‌شن
    if(m_freezed)
        return;

    if(channel.samples().empty())
        return;

    const ReleaseTuning &tuning = channel.releaseTuning();

    qint64 cutoff =
            SharedClockNowMs() - tuning.renderDelayMs;

    qint64 frameElapsedMs = channel.releaseTimer().restart();
    if(frameElapsedMs <= 0 || frameElapsedMs > 200)
        frameElapsedMs = 16;

    double maxSamplesThisFrame =
            (frameElapsedMs / 1000.0)
            * channel.sweep().sampleRate()
            * channel.releaseRateMultiplier();

    if(maxSamplesThisFrame < tuning.minSamplesPerFrame)
        maxSamplesThisFrame = tuning.minSamplesPerFrame;

    int targetQueue =
            int(tuning.renderDelayMs / 1000.0
                * channel.sweep().sampleRate()
                * tuning.targetQueueFraction);

    channel.updateReleaseRateMultiplier(channel.samples().count(), targetQueue);

    if(visible)
        channel.vbo().bind();

    TimedSample sample;
    int released = 0;

    while(released < maxSamplesThisFrame &&
          channel.samples().peek(sample) &&
          sample.timestampMs <= cutoff)
    {
        channel.samples().pop(sample);

        bool dashed = channel.dashedAt(sample.timestampMs);

        channel.advanceColumnsForTimestamp(
                    sample.timestampMs,
                    [&](int writeIndex)
        {
            channel.buffer().setDashed(writeIndex, dashed);

            if(visible)
            {
                const bool pressureChannel =
                        (&channel == &ibp1 || &channel == &ibp2);

                float y = (sample.value - 128.0f) / 128.0f;

                if(pressureChannel)
                {
                    const float low =
                            (&channel == &ibp1)
                            ? m_ibp1LowScale
                            : m_ibp2LowScale;

                    const float high =
                            (&channel == &ibp1)
                            ? m_ibp1HighScale
                            : m_ibp2HighScale;

                    float fraction = 0.5f;

                    if(sample.value < 1.0e6f && high > low)
                    {
                        fraction = std::clamp(
                                    (sample.value - low) / (high - low),
                                    0.0f,
                                    1.0f);
                    }

                    y = 2.0f * fraction - 1.0f;
                }

                Vertex vertex =
                        channel.transform().map(
                            writeIndex,
                            channel.buffer().size(),
                            y);

                channel.vbo().write(
                            writeIndex * sizeof(Vertex),
                            &vertex, sizeof(Vertex));

                // ─── جدید: اگه fill فعاله، ورتکس pair (منحنی+پایه) رو بنویس ───
                if(channel.fillEnabled())
                {
                    Vertex baseline =
                            channel.transform().mapBaseline(
                                writeIndex, channel.buffer().size());

                    Vertex pair[2] = { vertex, baseline };

                    channel.fillVbo().bind();                              // ← جدید
                    channel.fillVbo().write(
                                writeIndex * 2 * sizeof(Vertex),
                                pair, sizeof(pair));
                    channel.fillVbo().release();                            // ← جدید

                    channel.vbo().bind();   // ← برگردوندن bind اصلی، چون fillVbo عوضش کرد
                }


                if(channel.consumePendingPaceFlag())
                    channel.addPaceMarker(writeIndex);
                else
                    channel.removePaceMarker(writeIndex);
            }
            channel.advanceFreezeMarkers();
            channel.buffer().advanceCursor();
        });

        channel.accumulatePendingPaceFlag(sample.isPace);



        ++released;
    }

    if(released > 0)
        channel.markReleased(SharedClockNowMs());

    if(visible)
    {
        channel.vbo().release();
        channel.rebuildPaceVertices();
    }
}

void WaveRenderer::drawChannel(WaveChannel &channel)
{
    if(!channel.isVisible())
        return;



    // ─── محاسبه‌ی مستطیل کلیپ (مختصات OpenGL: مبدأ پایین-چپ) ───
    const QRectF &r = channel.rect();

    int scissorX = int(r.left());

    int scissorY = m_viewportHeight - int(r.bottom());   // چون Qt مبدأش بالا-چپه

    int scissorW = int(r.width());

    int scissorH = int(r.height());

    // محافظت در برابر مقادیر منفی (اگر rect جزئی بیرون از صفحه بود)
    if(scissorX < 0) scissorX = 0;
    if(scissorY < 0) scissorY = 0;
    if(scissorW < 0) scissorW = 0;
    if(scissorH < 0) scissorH = 0;

    //
    //  glEnable(GL_SCISSOR_TEST);
    // glScissor(scissorX, scissorY, scissorW, scissorH);

    channel.vbo().bind();

    int location =
            m_program.attributeLocation("position");

    glVertexAttribPointer(
                location,
                2,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                nullptr);

    glEnableVertexAttribArray(location);

    int cursor =
            channel.buffer().cursor();

    int validCount =
            channel.buffer().validCount();

    int totalSize =
            channel.buffer().size();

    int lines =
            channel.cascadeLines() > 0 ?
                channel.cascadeLines() : 1;

    int pointsPerLine = totalSize / lines;

    if(pointsPerLine < 2)
        pointsPerLine = totalSize;

    QColor c = channel.color();

    m_program.setUniformValue(
                "uColor",
                QVector4D(
                    c.redF(),
                    c.greenF(),
                    c.blueF(),
                    1.0f
                    )
                );

    m_program.setUniformValue(
                "uDashed",
                channel.isDashed() ? 1.0f : 0.0f);

    m_program.setUniformValue(
                "uDashPeriod",
                14.0f);


    // ─── جدید: رسم ناحیه‌ی fill (اگه فعال باشه)، قبل از خط ───
    if(channel.fillEnabled())
    {
        channel.fillVbo().bind();

        int fillLocation = m_program.attributeLocation("position");
        glVertexAttribPointer(fillLocation, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
        glEnableVertexAttribArray(fillLocation);

        m_program.setUniformValue(
                    "uColor",
                    QVector4D(c.redF(), c.greenF(), c.blueF(), 0.3f)); // ← شفافیت ۳۰٪، قابل‌تنظیم

        m_program.setUniformValue("uDashed", 0.0f);

        // نکته: این نسخه‌ی اول، سادگی رو به دقت کامل ترجیح داده -- کل
        // بازه‌ی معتبر هر ردیف رو یک‌جا با TRIANGLE_STRIP رسم می‌کنه،
        // بدون در نظر گرفتن gap/lead مخفی‌شده‌ی نزدیک cursor (که برای
        // خط اصلی داریم). یعنی ممکنه نزدیک cursor یه مثلث کوچیک به
        // داده‌ی قدیمی وصل بشه -- اگه تو عمل محسوس بود، خبر بدید تا
        // دقیقاً مثل منطق gap/lead خط اصلی، دو تکه‌ش کنیم.
        for(int row = 0; row < lines; ++row)
        {
            int rowStart = row * pointsPerLine;
            int rowEnd = (row == lines - 1) ? totalSize : rowStart + pointsPerLine;

            if(rowStart >= validCount)
                break;

            int rowValidEnd = std::min(rowEnd, validCount);

            // ─── همون منطق gap/lead که برای خط داریم، اینجا هم تکرار
            // می‌کنیم -- فقط با ایندکس/تعداد ×۲ چون هر نمونه تو بافر
            // fill دو ورتکس (منحنی+پایه) داره، نه یکی ───
            if(cursor > rowStart && cursor < rowValidEnd)
            {
                float pixelsPerSample =
                        channel.rect().width() / float(pointsPerLine);

                int gapSamples  = 0;
                int leadSamples = 0;

                if(pixelsPerSample > 0.0f)
                {
                    gapSamples  = int(channel.cursorGapPixels()  / pixelsPerSample + 0.5f);
                    leadSamples = int(channel.cursorLeadPixels() / pixelsPerSample + 0.5f);
                }

                gapSamples = std::min(gapSamples, cursor - rowStart);

                int gapStart = cursor - gapSamples;

                int frontStart =
                        std::min(cursor + leadSamples, rowValidEnd);

                if(frontStart < rowValidEnd)
                {
                    glDrawArrays(
                                GL_TRIANGLE_STRIP,
                                frontStart * 2,
                                (rowValidEnd - frontStart) * 2);
                }

                if(gapStart > rowStart)
                {
                    glDrawArrays(
                                GL_TRIANGLE_STRIP,
                                rowStart * 2,
                                (gapStart - rowStart) * 2);
                }
            }
            else
            {
                glDrawArrays(
                            GL_TRIANGLE_STRIP,
                            rowStart * 2,
                            (rowValidEnd - rowStart) * 2);
            }
        }

        glDisableVertexAttribArray(fillLocation);
        channel.fillVbo().release();
    }



    glLineWidth(2.0f);

    // خط‌چین فقط برای ستون‌هایی که بعد از جدا شدن رسم شدن (drawLineStrip).
    // ولی اگه بعد از جدا شدن اصلاً نمونه‌ای نمیاد، چیزی هم بعد از اون
    // نقطه رسم نمی‌شه -- اون موقع کل سیگنال خط‌چین می‌شه
    constexpr qint64 kNoDataDashedMs = 1000;

    bool forceDashed =
            channel.isDashed() && !m_freezed &&
            SharedClockNowMs() - channel.lastReleaseMs() > kNoDataDashedMs;


    // هر ردیف کسکید جدا رسم می‌شود تا خط قطری بین
    // انتهای یک ردیف و ابتدای ردیف بعدی کشیده نشود
    for(int row = 0; row < lines; ++row)
    {
        int rowStart = row * pointsPerLine;

        int rowEnd =
                (row == lines - 1) ?
                    totalSize : rowStart + pointsPerLine;

        if(rowStart >= validCount)
            break; // این ردیف هنوز داده‌ای دریافت نکرده

        int rowValidEnd =
                std::min(rowEnd, validCount);



        if(cursor > rowStart && cursor < rowValidEnd)
        {
            float pixelsPerSample =
                    channel.rect().width() / float(pointsPerLine);

            int gapSamples  = 0;
            int leadSamples = 0;

            if(pixelsPerSample > 0.0f)
            {
                gapSamples  = int(channel.cursorGapPixels()  / pixelsPerSample + 0.5f);
                leadSamples = int(channel.cursorLeadPixels() / pixelsPerSample + 0.5f);
            }

            gapSamples = std::min(gapSamples, cursor - rowStart);

            int gapStart = cursor - gapSamples;

            // مرز شروع داده‌ی «قدیمی» را کمی جلوتر از cursor واقعی می‌بریم
            // تا چند نمونه‌ی تازه‌نوشته‌شده که هنوز کاملاً مستقر نشدن هم
            // داخل شکاف پنهان بمانند
            int frontStart =
                    std::min(cursor + leadSamples, rowValidEnd);

            if(frontStart < rowValidEnd)
            {
                drawLineStrip(
                            channel,
                            frontStart,
                            rowValidEnd - frontStart,
                            forceDashed);
            }

            if(gapStart > rowStart)
            {
                drawLineStrip(
                            channel,
                            rowStart,
                            gapStart - rowStart,
                            forceDashed);
            }
        }
        else
        {
            drawLineStrip(
                        channel,
                        rowStart,
                        rowValidEnd - rowStart,
                        forceDashed);
        }
    }

    glDisableVertexAttribArray(location);

    channel.vbo().release();

    glDisable(GL_SCISSOR_TEST);

}

// یک بازه‌ی LINE_STRIP رو به تکه‌های پیوسته با وضعیت خط‌چین یکسان
// می‌شکنه و هر تکه رو با uDashed خودش رسم می‌کنه. هر تکه یک ورتکس با
// تکه‌ی بعدی هم‌پوشانی داره تا محل تغییر (جدا/وصل شدن) خط قطع نشه.
void WaveRenderer::drawLineStrip(WaveChannel &channel, int first, int count, bool forceDashed)
{
    if(count <= 0)
        return;

    const WaveBuffer &buffer = channel.buffer();

    int end = first + count;

    int runStart = first;

    while(runStart < end)
    {
        bool dashed = forceDashed || buffer.isDashed(runStart);

        int runEnd = runStart + 1;

        while(runEnd < end &&
              (forceDashed || buffer.isDashed(runEnd)) == dashed)
            ++runEnd;

        int drawEnd = std::min(runEnd + 1, end);

        m_program.setUniformValue("uDashed", dashed ? 1.0f : 0.0f);

        glDrawArrays(GL_LINE_STRIP, runStart, drawEnd - runStart);

        runStart = runEnd;
    }
}

void WaveRenderer::startSignal()
{
    m_started = true;
}

void WaveRenderer::stopSignal()
{
    m_started = false;
}

void WaveRenderer::resetSignal()
{
    for(auto &channel : m_channels)
    {
        channel.samples().clear();

        channel.buffer().clear();

        channel.timeline().reset();

        channel.resetSignal();


    }

    for(auto &lead : m_ecgFullScreen)
    {
        lead.samples().clear();
        lead.buffer().clear();
        lead.timeline().reset();

        lead.resetSignal();
    }
}

void WaveRenderer::freezeSignal(bool enable)
{
    // تیرک فریز همون‌جایی که سیگنال هر کانال ایستاده
    if(enable && !m_freezed)
    {
        for(auto &channel : m_channels)
            channel.addFreezeMarker();

        for(auto &lead : m_ecgFullScreen)
            lead.addFreezeMarker();
    }

    m_freezed = enable;
    m_ingestor.setFreezed(enable);

    if(!enable)
    {
        // ادامه‌ی رسم دقیقاً از همون نقطه‌ای که فریز شده بود
        for(auto &channel : m_channels)
        {
            channel.timeline().reset();
            channel.resumeAfterFreeze();
        }

        for(auto &lead : m_ecgFullScreen)
        {
            lead.timeline().reset();
            lead.resumeAfterFreeze();
        }
    }
}

void WaveRenderer::setLayout(const RepLayout &layout)
{
    m_layoutManager.setLayout(layout);

}

void WaveRenderer::updateLayout()
{
    m_layoutManager.updateLayout();

}
static void addText(
        OverlayManager &overlay,
        const ChannelText &text)
{
    if(!text.visible)
        return;

    auto &t = overlay.add();

    t.text = text.text;
    t.position = text.position;
    t.color = text.color;
    t.size = text.size;
}

void WaveRenderer::updateOverlay()
{
    m_overlay.clear();

    if(ecg.isVisible())
    {
        addText(m_overlay, ecg.t_title);
        addText(m_overlay, ecg.t_lead);
        addText(m_overlay, ecg.t_gain);
        addText(m_overlay, ecg.t_sweep);
        addText(m_overlay, ecg.t_filter);
        addText(m_overlay, ecg.t_mv);
    }

    if(spo2.isVisible())
    {
        addText(m_overlay, spo2.t_title);
        addText(m_overlay, spo2.t_sweep);
        addText(m_overlay, spo2.t_sensivity);
    }

    if(resp.isVisible())
    {
        addText(m_overlay, resp.t_title);
        addText(m_overlay, resp.t_gain);
        addText(m_overlay, resp.t_sweep);
        addText(m_overlay, resp.t_lead);
    }

    if(ibp1.isVisible())
    {
        addText(m_overlay, ibp1.t_title);
        addText(m_overlay, ibp1.t_sweep);
        addText(m_overlay, ibp1.t_highScale);
        addText(m_overlay, ibp1.t_midScale);
        addText(m_overlay, ibp1.t_lowScale);
    }

    if(ibp2.isVisible())
    {
        addText(m_overlay, ibp2.t_title);
        addText(m_overlay, ibp2.t_sweep);
        addText(m_overlay, ibp2.t_highScale);
        addText(m_overlay, ibp2.t_midScale);
        addText(m_overlay, ibp2.t_lowScale);
    }
    if(gas.isVisible())
    {
        addText(m_overlay, gas.t_title);
        addText(m_overlay, gas.t_gain);
        addText(m_overlay, gas.t_sweep);
        addText(m_overlay, gas.t_highScale);
        addText(m_overlay, gas.t_lowScale);
    }

    if(m_ecgFullScreen[0].isVisible())
    {
        // تنظیمات کلی ECG فقط یک بار
        addText(m_overlay, ecg.t_gain);
        addText(m_overlay, ecg.t_sweep);
        addText(m_overlay, ecg.t_filter);

        // اسم هر لید
        for(auto &lead : m_ecgFullScreen)
        {
            addText(m_overlay, lead.t_title);
            addText(m_overlay, lead.t_mv);
        }
    }


}

void WaveRenderer::drawReference(WaveChannel &channel)
{
    if(!channel.referenceLines())
        return;

    auto &vbo = channel.referenceVbo();

    vbo.bind();

    int location =
            m_program.attributeLocation("position");

    glVertexAttribPointer(
                location,
                2,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                nullptr);

    glEnableVertexAttribArray(location);

    m_program.setUniformValue(
                "uColor",
                QVector4D(
                    0.35f,
                    0.35f,
                    0.35f,
                    1.0f));

    m_program.setUniformValue("uDashed", 0.0f);

    glLineWidth(1);

    glDrawArrays(
                GL_LINES,
                0,
                channel.referenceVertices().size());

    glDisableVertexAttribArray(location);

    vbo.release();
}

void WaveRenderer::setCursorGapWidth(float pixels)
{
    ecg.setCursorGapPixels(pixels);
    spo2.setCursorGapPixels(pixels);
    resp.setCursorGapPixels(pixels);
    ibp1.setCursorGapPixels(pixels);
    ibp2.setCursorGapPixels(pixels);
    gas.setCursorGapPixels(pixels);

    for(auto &lead : m_ecgFullScreen)
        lead.setCursorGapPixels(pixels);
}
void WaveRenderer::setCursorLeadWidth(float pixels)
{
    ecg.setCursorLeadPixels(pixels);
    spo2.setCursorLeadPixels(pixels);
    resp.setCursorLeadPixels(pixels);
    ibp1.setCursorLeadPixels(pixels);
    ibp2.setCursorLeadPixels(pixels);
    gas.setCursorLeadPixels(pixels);

    for(auto &lead : m_ecgFullScreen)
        lead.setCursorLeadPixels(pixels);
}

void WaveRenderer::setPixelPerMM(float value)
{
    ecg.sweep().setPixelPerMM(value);
    spo2.sweep().setPixelPerMM(value);
    resp.sweep().setPixelPerMM(value);
    ibp1.sweep().setPixelPerMM(value);
    ibp2.sweep().setPixelPerMM(value);
    gas.sweep().setPixelPerMM(value);

    for(auto &lead : m_ecgFullScreen)
        lead.sweep().setPixelPerMM(value);
}

void WaveRenderer::drawPaceMarkers(WaveChannel &channel)
{

    if(!channel.isVisible())
        return;

    if(channel.paceVertices().empty())
        return;

    channel.paceVbo().bind();

    int location =
            m_program.attributeLocation("position");

    glVertexAttribPointer(
                location,
                2,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                nullptr);

    glEnableVertexAttribArray(location);

    QColor c = QColor(Qt::red).darker(150);
    m_program.setUniformValue(
                "uColor",
                 QVector4D(c.redF(), c.greenF(), c.blueF(), 1.0f));

    m_program.setUniformValue("uDashed", 0.0f);

    glLineWidth(4.0f);

    glDrawArrays(
                GL_LINES,
                0,
                int(channel.paceVertices().size()));

    glDisableVertexAttribArray(location);

    channel.paceVbo().release();

}

void WaveRenderer::drawFreezeMarkers(WaveChannel &channel)
{
    if(!channel.isVisible())
        return;

    if(channel.freezeMarkers().empty())
        return;

    int count = channel.buffer().size();

    int lines = channel.cascadeLines() > 0 ? channel.cascadeLines() : 1;

    int pointsPerLine = count / lines;

    if(pointsPerLine < 2)
        pointsPerLine = count;

    float pixelsPerSample = channel.rect().width() / float(pointsPerLine);

    int leadSamples = 0;

    if(pixelsPerSample > 0.0f)
        leadSamples = int(channel.cursorLeadPixels() / pixelsPerSample + 0.5f);

    // ارتفاع تیرک نسبت به ارتفاع ردیف
    constexpr float kFreezeMarkerHeight = 0.8f;

    std::vector<Vertex> vertices;

    for(const auto &marker : channel.freezeMarkers())
    {
        // sweep به چند ستونیِ تیرک رسیده (ناحیه‌ی lead جلوی مکان‌نما که
        // داده‌ی قدیمی‌اش پاک شده) -- همراه داده‌ی زیرش محو بشه
        if(marker.columnsLeft - 1 <= leadSamples)
            continue;

        Vertex top, bottom;

        channel.transform().columnBounds(
                    marker.index, count,
                    kFreezeMarkerHeight,
                    top, bottom);

        vertices.push_back(top);
        vertices.push_back(bottom);
    }

    if(vertices.empty())
        return;

    channel.freezeVbo().bind();

    channel.freezeVbo().allocate(
                vertices.data(),
                int(vertices.size() * sizeof(Vertex)));

    int location = m_program.attributeLocation("position");
    glVertexAttribPointer(location, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glEnableVertexAttribArray(location);

    QColor c("#87CEFA");   // آبی کم‌رنگ
    m_program.setUniformValue(
                "uColor",
                QVector4D(c.redF(), c.greenF(), c.blueF(), 1.0f));
    m_program.setUniformValue("uDashed", 0.0f);

    glLineWidth(4.0f);

    glDrawArrays(GL_LINES, 0, int(vertices.size()));

    glDisableVertexAttribArray(location);
    channel.freezeVbo().release();
}

void WaveRenderer::resize(int w,int h)
{

    glViewport(0,0,w,h);

    ecg.transform().setViewportSize(w,h);
    spo2.transform().setViewportSize(w,h);
    resp.transform().setViewportSize(w,h);
    ibp1.transform().setViewportSize(w,h);
    ibp2.transform().setViewportSize(w,h);
    gas.transform().setViewportSize(w,h);

    m_textRenderer.resize(w,h);


    // [Calibration] Auto-detected via EDID: 4.08511 px/mm (physical size: QSizeF(470, 260) )
    float pixelPerMM = DisplayCalibration::pixelPerMM(); // 4.08511

    ecg.setPixelPerMM(pixelPerMM);      // به‌جای ecg.sweep().setPixelPerMM(8.0f)
    spo2.setPixelPerMM(pixelPerMM);
    resp.setPixelPerMM(pixelPerMM);
    ibp1.setPixelPerMM(pixelPerMM);
    ibp2.setPixelPerMM(pixelPerMM);
    gas.setPixelPerMM(pixelPerMM);

    for(auto &lead : m_ecgFullScreen)
    {
        lead.transform().setViewportSize(w,h);

        lead.setPixelPerMM(pixelPerMM);
    }

}

void WaveRenderer::updateIbpScaleText(
    int channel,
    int unit,
    int highScale,
    int lowScale)
{
    if ((channel != 1 && channel != 2) || highScale <= lowScale)
        return;

    WaveChannel &wave = channel == 1 ? ibp1 : ibp2;

    const auto text = [unit](double mmHg) {
        return QString::number(
            IbpPressure::fromMmHg(mmHg, unit),
            'f',
            IbpPressure::decimals(unit));
    };

    wave.t_highScale.text = text(highScale);

    wave.t_midScale.text =
        text((double(highScale) + lowScale) / 2.0);

    wave.t_lowScale.text = text(lowScale);
}
