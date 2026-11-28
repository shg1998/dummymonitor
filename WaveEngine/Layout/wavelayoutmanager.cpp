#include "wavelayoutmanager.h"

void WaveLayoutManager::setEcgCascadeLines(int lines)
{
    m_registry.ecg().setCascadeLines(lines);
    m_registry.resetAll();
}

void WaveLayoutManager::setSpo2CascadeLines(int lines)
{
    m_registry.spo2().setCascadeLines(lines);
    m_registry.resetAll();
}

void WaveLayoutManager::setRespCascadeLines(int lines)
{
    m_registry.resp().setCascadeLines(lines);
    m_registry.resetAll();
}

void WaveLayoutManager::setIbp1CascadeLines(int lines)
{
    m_registry.ibp1().setCascadeLines(lines);
    m_registry.resetAll();
}

void WaveLayoutManager::setIbp2CascadeLines(int lines)
{
    m_registry.ibp2().setCascadeLines(lines);
    m_registry.resetAll();
}

void WaveLayoutManager::setLayout(const RepLayout &layout)
{
    m_registry.resetAll();

    m_layout = layout;

    m_registry.ibp1().setReferenceLines(false);
    m_registry.ibp2().setReferenceLines(false);
    m_registry.gas ().setReferenceLines(false);

    performUpdateLayout();
}

void WaveLayoutManager::updateLayout()
{

    if(!m_updateLayoutTimer)
        {
            m_updateLayoutTimer = std::make_unique<QTimer>();
            m_updateLayoutTimer->setSingleShot(true);

            QObject::connect(m_updateLayoutTimer.get(), &QTimer::timeout, [this]()
            {
                performUpdateLayout();
            });
        }

        constexpr int debounceMs = 30;
        m_updateLayoutTimer->start(debounceMs);

}

void WaveLayoutManager::performUpdateLayout()
{
    WaveChannel &ecg  = m_registry.ecg();
    WaveChannel &spo2 = m_registry.spo2();
    WaveChannel &resp = m_registry.resp();
    WaveChannel &gas  = m_registry.gas();
    WaveChannel &ibp1 = m_registry.ibp1();
    WaveChannel &ibp2 = m_registry.ibp2();
    auto &ecgFullScreen = m_registry.ecgFullScreenChannels();

    qreal currentY = 80;


    switch (m_layout.currentPage())
    {
    case CURRENT_PAGE_NORMAL:
        for(auto &lead : ecgFullScreen)
            lead.setVisible(false);

        ecg.setVisible(true);
        spo2.setVisible(true);
        resp.setVisible(m_settings.isRespActive());
        gas.setVisible(m_settings.isGasActive());
        ibp1.setVisible(true);
        ibp2.setVisible(false);

        setEcgCascadeLines(2);

        currentY = 80;

        ecg.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightEcg()));
        ecg.t_title.visible = true;
        ecg.t_title.position = ecg.rect().topLeft()    + QPointF(15,10);
        ecg.t_lead.position  = ecg.rect().topLeft()    + QPointF(15,40);
        ecg.t_sweep.position = ecg.rect().topRight()   + QPointF(-80,10);
        ecg.t_gain.position  = ecg.rect().topRight()   + QPointF(-180,10);
        ecg.t_filter.position= ecg.rect().topRight()   + QPointF(-280,10);
        ecg.setCalibrationTickPosition(
            QPointF(
                ecg.t_lead.position.x() + 50,
                (ecg.rect().center().y() / 2) + 40
            )
        );
        ecg.t_mv.position = QPointF(
            ecg.calibrationTickPosition().x() + 10,
            ecg.calibrationTickPosition().y() + 10
        );
        ecg.requestCalibrationTick();

        currentY = ecg.rect().bottom() + 5;

        spo2.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightSpo2()));
        spo2.t_title.visible = true;
        spo2.t_title.position = spo2.rect().topLeft()    + QPointF(15,10);
        spo2.t_sweep.position = spo2.rect().topRight()   + QPointF(-80,10);
        spo2.t_sensivity.position = spo2.rect().topRight() + QPointF(-180,10);

        currentY = spo2.rect().bottom() + 5;

        if(resp.isVisible())
        {
            resp.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightResp()));
            resp.t_title.visible = true;
            resp.t_title.position = resp.rect().topLeft()    + QPointF(15,10);
            resp.t_sweep.position = resp.rect().topRight()   + QPointF(-80,10);
            resp.t_gain.position  = resp.rect().topRight()   + QPointF(-180,10);
            resp.t_lead.position  = resp.rect().topRight()   + QPointF(-280,10);
            currentY = resp.rect().bottom() + 5;
        }
        else if(gas.isVisible())
        {
            gas.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightGas ()));
            gas.t_title.visible = true;
            gas.t_title.position = gas.rect().topLeft()    + QPointF(15,10);
            gas.t_sweep.position = gas.rect().topRight()   + QPointF(-80,10);
            gas.t_gain.position  = gas.rect().topRight()   + QPointF(-180,10);
            gas.t_highScale.position = gas.rect().topLeft()    + QPointF(60,10);
            gas.t_lowScale.position  = gas.rect().bottomLeft() + QPointF(60,-20);
            currentY = gas.rect().bottom() + 5;
        }
        gas.setReferenceLines(m_settings.isGasActive(),false);

        ibp1.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightIBP1()));
        ibp1.t_title.visible = true;
        ibp1.t_title.position = ibp1.rect().topLeft()    + QPointF(15,10);
        ibp1.t_sweep.position = ibp1.rect().topRight()   + QPointF(-80,10);
        ibp1.t_highScale.position = ibp1.rect().topLeft()    + QPointF(60,10);
        ibp1.t_midScale.position  = QPointF(ibp1.rect().left() + 60, ibp1.rect().center().y());
        ibp1.t_lowScale.position  = ibp1.rect().bottomLeft() + QPointF(60,-20);
        ibp1.setReferenceLines(true);

        ibp2.setReferenceLines(false);

        break;

    case CURRENT_PAGE_FULPARAMETER:
        for(auto &lead : ecgFullScreen)
            lead.setVisible(false);

        ecg.setVisible(true);
        spo2.setVisible(true);
        resp.setVisible(m_settings.isRespActive());
        gas.setVisible(m_settings.isGasActive());
        ibp1.setVisible(true);
        ibp2.setVisible(true);

        setEcgCascadeLines(1);

        currentY = 75;

        ecg.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightEcg()));
        ecg.t_title.visible = true;
        ecg.t_title.position = ecg.rect().topLeft()    + QPointF(15,20);
        ecg.t_lead.position  = ecg.rect().topLeft()    + QPointF(15,40);
        ecg.t_sweep.position = ecg.rect().topRight()   + QPointF(-80,20);
        ecg.t_gain.position  = ecg.rect().topRight()   + QPointF(-180,20);
        ecg.t_filter.position= ecg.rect().topRight()   + QPointF(-280,20);
        ecg.setCalibrationTickPosition(
            QPointF(
                ecg.t_lead.position.x() + 50,
                (ecg.rect().center().y() )
            )
        );
        ecg.t_mv.position = QPointF(
            ecg.calibrationTickPosition().x() + 10,
            ecg.calibrationTickPosition().y() + 10
        );
        ecg.requestCalibrationTick();

        currentY = ecg.rect().bottom() + 5;

        spo2.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightSpo2()));
        spo2.t_title.visible = true;
        spo2.t_title.position = spo2.rect().topLeft()    + QPointF(15,20);
        spo2.t_sweep.position = spo2.rect().topRight()   + QPointF(-80,20);
        spo2.t_sensivity.position = spo2.rect().topRight() + QPointF(-180,20);

        currentY = spo2.rect().bottom() + 5;

        if(resp.isVisible())
        {
            resp.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightResp()));
            resp.t_title.visible = true;
            resp.t_title.position = resp.rect().topLeft()    + QPointF(15,20);
            resp.t_sweep.position = resp.rect().topRight()   + QPointF(-80,10);
            resp.t_gain.position  = resp.rect().topRight()   + QPointF(-180,10);
            resp.t_lead.position  = resp.rect().topRight()   + QPointF(-280,10);

            currentY = resp.rect().bottom() + 5;
        }
        else if(gas.isVisible())
        {
            gas.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightGas ()));
            gas.t_title.visible = true;
            gas.t_title.position = gas.rect().topLeft()    + QPointF(15,20);
            gas.t_sweep.position = gas.rect().topRight()   + QPointF(-80,10);
            gas.t_gain.position  = gas.rect().topRight()   + QPointF(-180,10);
            gas.t_highScale.position = gas.rect().topLeft()    + QPointF(60,10);
            gas.t_lowScale.position  = gas.rect().bottomLeft() + QPointF(60,-20);

            currentY = gas.rect().bottom() + 5;
        }
        gas.setReferenceLines(m_settings.isGasActive(),false);

        ibp1.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightIBP1()));
        ibp1.t_title.visible = true;
        ibp1.t_title.position = ibp1.rect().topLeft()    + QPointF(15,20);
        ibp1.t_sweep.position = ibp1.rect().topRight()   + QPointF(-80,10);
        ibp1.t_highScale.position = ibp1.rect().topLeft()    + QPointF(60,10);
        ibp1.t_midScale.position  = QPointF(ibp1.rect().left() + 60, ibp1.rect().center().y());
        ibp1.t_lowScale.position  = ibp1.rect().bottomLeft() + QPointF(60,-20);
        ibp1.setReferenceLines(true);

        currentY = ibp1.rect().bottom() + 5;

        ibp2.setRect(QRectF(0,currentY,m_layout.cellWidth(),m_layout.boxHeightIBP2()));
        ibp2.t_title.visible = true;
        ibp2.t_title.position = ibp2.rect().topLeft()    + QPointF(15,20);
        ibp2.t_sweep.position = ibp2.rect().topRight()   + QPointF(-80,10);
        ibp2.t_highScale.position = ibp2.rect().topLeft()    + QPointF(60,10);
        ibp2.t_midScale.position  = QPointF(ibp2.rect().left() + 60, ibp2.rect().center().y());
        ibp2.t_lowScale.position  = ibp2.rect().bottomLeft() + QPointF(60,-20);
        ibp2.setReferenceLines(true);

        break;

    case CURRENT_PAGE_BIGNUMERIC:
        for(auto &lead : ecgFullScreen)
            lead.setVisible(false);

        ecg.setVisible(true);
        spo2.setVisible(true);
        resp.setVisible(m_settings.isRespActive());
        gas.setVisible(m_settings.isGasActive());
        ibp1.setVisible(true);
        ibp2.setVisible(false);

        setEcgCascadeLines(1);

        ecg.setRect(QRectF(10,350,m_layout.cellWidth(),m_layout.boxHeightEcg()));
        ecg.t_title.visible = false;
        ecg.t_lead.position  = ecg.rect().topLeft()    + QPointF(15,-20);
        ecg.t_sweep.position = ecg.rect().topRight()   + QPointF(-80,-20);
        ecg.t_gain.position  = ecg.rect().topRight()   + QPointF(-169,-20);
        ecg.t_filter.position= ecg.rect().topRight()   + QPointF(-80,-50);
        ecg.setCalibrationTickPosition(
            QPointF(
                ecg.t_lead.position.x() + 50,
                (ecg.rect().center().y())
            )
        );
        ecg.t_mv.position = QPointF(
            ecg.calibrationTickPosition().x() + 10,
            ecg.calibrationTickPosition().y() + 10
        );
        ecg.requestCalibrationTick();

        spo2.setRect(QRectF(10,820,m_layout.cellWidth(),m_layout.boxHeightSpo2()));
        spo2.t_title.visible = false;
        spo2.t_sweep.position = spo2.rect().topRight() + QPointF(-80,-20);
        spo2.t_sensivity.position = spo2.rect().topRight() + QPointF(-180,-20);

        if(resp.isVisible())
        {
//            resp.setRect(QRectF(m_layout.cellWidth()+20,380,m_layout.cellWidth(),m_layout.boxHeightResp()));
            const qreal respHeight = m_layout.boxHeightResp();
            const qreal respTop = ecg.rect().center().y() - respHeight / 2.0;

            resp.setRect(QRectF(
                m_layout.cellWidth() + 20,
                respTop,
                m_layout.cellWidth(),
                respHeight
            ));
            resp.t_title.visible = false;
            resp.t_sweep.position = resp.rect().topRight() + QPointF(-80,-20);
            resp.t_gain.position  = resp.rect().topRight() + QPointF(-180,-20);
            resp.t_lead.position  = resp.rect().topRight() + QPointF(-280,-20);
        }
        else if(gas.isVisible())
        {
            gas.setRect(QRectF(m_layout.cellWidth()+20,380,m_layout.cellWidth(),m_layout.boxHeightGas ()));
            gas.t_title.visible = false;
            gas.t_sweep.position = gas.rect().topRight() + QPointF(-80,-20);
            gas.t_gain.position  = gas.rect().topRight() + QPointF(-180,-20);
            gas.t_highScale.position = gas.rect().topLeft()    + QPointF(60,10);
            gas.t_lowScale.position  = gas.rect().bottomLeft() + QPointF(60,-20);
        }
        gas.setReferenceLines(m_settings.isGasActive(),false);

        ibp1.setRect(QRectF(m_layout.cellWidth()+20,820,m_layout.cellWidth(),m_layout.boxHeightIBP1()));
        ibp1.t_title.visible = true;
        ibp1.t_title.position = ibp1.rect().topLeft() + QPointF(15, -20);
        ibp1.t_sweep.position = ibp1.rect().topRight() + QPointF(-80,-20);
        ibp1.t_highScale.position = ibp1.rect().topLeft()    + QPointF(60,10);
        ibp1.t_midScale.position  = QPointF(ibp1.rect().left() + 60, ibp1.rect().center().y());
        ibp1.t_lowScale.position  = ibp1.rect().bottomLeft() + QPointF(60,-20);
        ibp1.setReferenceLines(true);

        ibp2.setReferenceLines(false);

        break;

    case CURRENT_PAGE_ECGFULLSCREEN:
    {
        for(auto &lead : ecgFullScreen)
            lead.setVisible(true);

        ecg.setVisible(false);
        spo2.setVisible(false);
        resp.setVisible(false);
        gas.setVisible(false);
        ibp1.setVisible(false);
        ibp2.setVisible(false);

        ibp1.setReferenceLines(false);
        ibp2.setReferenceLines(false);
        gas.setReferenceLines(false);

        setEcgCascadeLines(1);

        float w = m_layout.chartWidth();
        float h = m_layout.chartHeight();

        const float topMargin       = 100.0f;
        const float leftMargin      = 30.0f;
        const float bottomMargin    = 50.0f;
        const float leadGap         = 0.0f;
        const float leadRightMargin = 50.0f;
        const float titleMargin     = 25.0f;

        float leadHeight = (h - bottomMargin) / 6.0f;
        float leadWidth  = w / 2.0f;

        for(int i = 0; i < 12; ++i)
        {
            int row = i % 6;
            int col = i / 6;

            QRectF rect(
                        col * leadWidth + leftMargin,
                        row * leadHeight + topMargin,
                        leadWidth - leadRightMargin,
                        leadHeight - leadGap);

            ecgFullScreen[i].setRect(rect);

            ecgFullScreen[i].t_title.position = QPointF(
                        rect.left() - titleMargin,
                        rect.center().y() - 10);

            ecgFullScreen[i].setCalibrationTickPosition(
                QPointF(
                    ecgFullScreen[i].t_title.position.x() + 50,
                    (ecgFullScreen[i].rect().center().y())
                )
            );
            ecgFullScreen[i].t_mv.position = QPointF(
                ecgFullScreen[i].calibrationTickPosition().x() + 10,
                ecgFullScreen[i].calibrationTickPosition().y() + 10
            );
            ecgFullScreen[i].requestCalibrationTick();
        }

        ecg.t_sweep.position  = ecgFullScreen[6].rect().topRight() + QPointF(-80,-20);
        ecg.t_gain.position   = ecgFullScreen[6].rect().topRight() + QPointF(-180,-20);
        ecg.t_filter.position = ecgFullScreen[6].rect().topRight() + QPointF(-280,-20);

        break;
    }
    }
}
