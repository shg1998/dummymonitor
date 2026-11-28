#include "smm.h"
#include "SharedClock.h"
//smm -> 2040
#include <QDateTime>


SMM::SMM(QObject *parent) : QObject(parent)
{

    PLETHSignalAverage = 0;
    SPO2SignalBack = 0;
    initConnections();
    EcgSig.resize (12);
    timestampCounter = 0;

    //Demo
    //    connect(this, &SMM::DemoRespGain , &_RESPimulator, &RESPSimulator::gain);
    //    connect(this, &SMM::DemoEcgGain , &_ECGSimulator, &ECGSimulator::gain);


    //Serial
    serial = new QSerialPort(this);
    connect(serial, SIGNAL(readyRead()), this, SLOT(readData()));
    connect(serial, SIGNAL(error(QSerialPort::SerialPortError)), this,
            SLOT(handleError(QSerialPort::SerialPortError)));


    //QQueue Setting
    connect(&_ecgRespTimer, &QTimer::timeout, this, &SMM::applyECG_RESP_Settings);
    connect(&_spo2Timer, &QTimer::timeout, this, &SMM::applySPO2_Settings);
    _ecgRespTimer.setSingleShot(true);
    _spo2Timer.setSingleShot(true);

    //periodic send to smm
    connect(&_periodicSendTimer, &QTimer::timeout, this, &SMM::onPeriodicSend);
    _periodicSendTimer.setInterval(500);








    // to capture & save data for using in demo
//    auto* coord = RecorderCoordinator::instance();
//    connect(coord, &RecorderCoordinator::recordingStarted,
//            this, &SMM::startRecordingRawRainbow);
//    connect(coord, &RecorderCoordinator::recordingStopped,
//            this, &SMM::stopRecordingRawRainbow);
//    coord->setRecordingEnabled (false); // important
//    coord->setStartTime(QDateTime::currentDateTime().addSecs(30));
//    coord->setEndTime(QDateTime::currentDateTime().addSecs(120)); // same as ipcAnalogBoards
//    coord->startMonitoring(); qDebug () << "[SMM] javad's recording activated...";


}
SMM::~SMM()
{
    // delete RemoteClient;
    //delete Port;
}
bool SMM::openSerialPort()
{
    serial->setBaudRate(QSerialPort::Baud375000);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    serial->setPortName("/dev/ttyAMA0");

    if(serial->open(QIODevice::ReadWrite))
    {
        showStatusMessage("SMMport open",MSGINFO);
        return true;
    }
    else
    {
        showStatusMessage("SMMport not open",MSGINFO);
        return false;
    }
}

void SMM::closeSerialPort()
{
    if(serial->isOpen()){
        serial->close();
        showStatusMessage(tr("Disconnected"),MSGINFO);
    }
}

void SMM::writeData(const QByteArray &data)
{
    if (serial && serial->isOpen())
        serial->write(data);
}

void SMM::handleError(QSerialPort::SerialPortError error)
{
    //    if (error == QSerialPort::ResourceError) {
    showStatusMessage(serial->errorString(),MSGERROR);
    //        closeSerialPort();
    //    }
}

void SMM::showStatusMessage(const QString &message,qint8 code)
{
#if DEBUG_MODE
    switch (code) {
    case MSGERROR: qDebug() << "ERROR: " << message; break;
        //  case MSGINFO: qDebug() << "INFO: " << message; break;
        //  case MSGSMMCODE: qDebug() << "SMM CODE: " << message; break;
        //  case MSGRAINBOWCODE: qDebug() << "RAINBOW CODE: " << message; break;
    }
#endif
}
void SMM::Run()
{
    if (!openSerialPort()) {
        showStatusMessage("Failed to open serial port!", MSGERROR);
        return;
    }

    Code1_step=0;
    Startstep=0;
    Masimostep=0;


    QTimer::singleShot(10, this, [this]() { StartSequencer(); });

}

void SMM::Stop()
{
    closeSerialPort();
}

void SMM::DeviceStatus(RepDeviceSetting value)
{

    qDebug() << "Demo:" << value.demo();
    if (value.demo ()) {
        Stop();
        Qdata.clear();
        RainbowPacket.clear();
        SmmPacket.clear();
        EcgSig.fill({});

        // === SPO2 ===
        _SPO2Simulator.reset(new SPO2Simulator(this));
        connect(_SPO2Simulator.data(), &SPO2Simulator::SimulatorSpo2ParamData,
                this, &SMM::getSimulatorSPO2ParamData);
        connect(_SPO2Simulator.data(), &SPO2Simulator::SimulatorSpo2WaveData,
                this, &SMM::getSimulatorSPO2WaveData);

        _SPO2Simulator->loadDemoParamFile(DEMO_RAINBOW_PARAM);
        _SPO2Simulator->loadDemoWaveFile(DEMO_RAINBOW_WAVE);
        _SPO2Simulator->startDemoPlayback();

        // === ECG ===
        _ECGSimulator.reset(new ECGSimulator(this));

        connect(_ECGSimulator.data(), &ECGSimulator::SimulatorECGData, this, &SMM::getSimulatorECGData);
        connect(_ECGSimulator.data(), &ECGSimulator::SimulatorECGChosenData, this, &SMM::getSimulatorECGChosenData);
        connect(_ECGSimulator.data(), &ECGSimulator::SimulatorECGRowData, this, &SMM::getSimulatorECGRowData);
        connect(_ECGSimulator.data(), &ECGSimulator::SimulatorEcgFlag, this, &SMM::getSimulatorECGFlag);

        // getting ECG settings
        connect(this, &SMM::sendEcgSetting2Simulator, _ECGSimulator.data(), &ECGSimulator::getEcgSettings);
        _ECGSimulator->getEcgSettings(ecgSetting); // last settings must be sent

        _ECGSimulator->loadDemoFiles(
                    DEMO_ECG_RESULT,
                    DEMO_ECG_RAW_CHOSEN,
                    DEMO_ECG_RAW,
                    DEMO_ECG_FLAG);
        _ECGSimulator->startDemoPlayback();

        // === IBP ===
        _IBPSimulator.reset(new IBPSimulator(this));
        connect(_IBPSimulator.data(), &IBPSimulator::SimulatorIbp1Data, this, &SMM::getSimulatorIBPData);
        _IBPSimulator->loadDemoFile(DEMO_IBP);
        _IBPSimulator->startDemoPlayback();

        // === RESP ===
        _RESPimulator.reset(new RESPSimulator(this));
        connect(_RESPimulator.data(), &RESPSimulator::SimulatorRespData, this, &SMM::getSimulatorRESPData);
        connect(_RESPimulator.data(), &RESPSimulator::SimulatorRespParamData, this, &SMM::getSimulatorRESPParamData);
        _RESPimulator->loadDemoFiles(DEMO_RESP_RESULT, DEMO_RESP_PARAM);
        _RESPimulator->startDemoPlayback();

        // === TEMP ===
        _TEMPSimulator.reset(new TempSimulator(this));
        connect(_TEMPSimulator.data(), &TempSimulator::SimulatorTempData, this, &SMM::getSimulatorTempData);
        _TEMPSimulator->loadDemoFile(DEMO_TEMP);
        _TEMPSimulator->startDemoPlayback();

        emit DemoRespGain(smmconfig.RESP_GAIN);
        emit DemoEcgGain(smmconfig.ECG_GAIN);

    } else {
        if (!_SPO2Simulator.isNull()) {
            _SPO2Simulator->stopDemoPlayback();
            _SPO2Simulator.reset();
        }
        if (!_ECGSimulator.isNull()) {
            _ECGSimulator->stopDemoPlayback();
            _ECGSimulator.reset();
        }
        if (!_IBPSimulator.isNull()) {
            _IBPSimulator->stopDemoPlayback();
            _IBPSimulator.reset();
        }

        if (!_RESPimulator.isNull()) {
            _RESPimulator->stopDemoPlayback();
            _RESPimulator.reset();
        }

        if (!_TEMPSimulator.isNull()) {
            _TEMPSimulator->stopDemoPlayback();
            _TEMPSimulator.reset();
        }
        if (!serial->isOpen()) {
            Run();
        }
    }
}

void SMM::PatientSetting(RepPatientSetting value)
{
    if(value.timestamp() <= 0) return;
    smmconfig.PATIENTMODE = value.category();
}

void SMM::ECGSetting(RepEcgSetting value)
{
    emit sendEcgSetting2Simulator(value);
    qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";

    qDebug()<<"timestamp:"<<value.timestamp ();
    qDebug()<<ECG_WIRE_TYPE(value.wire ());
    qDebug()<<ECG_LEAD_TYPE(value.lead ());
    qDebug()<<ECG_GAIN_TYPE(value.gain ());
    qDebug()<<ECG_SWEEP_TYPE(value.sweep ());
    qDebug()<<ECG_FILTER_TYPE(value.filter ());
    qDebug()<<ECG_PACE_TYPE(value.paceDetect ());
    //  qDebug()<<ECG_RELEARN(value.relearn ());
    qDebug()<<ECG_ANALYSIS_MDOE(value.analysisMode ());
    qDebug()<<"calib:\t\t"<<value.calib ();
    qDebug()<<"smartLead:\t"<<value.smartLead ();
    qDebug()<<"stAnalyze:\t"<<value.stAnalyze ();
    qDebug()<<"jShift:  \t"<<value.jShift ();
    qDebug()<<"isoShift:\t"<<value.isoShift ();

    if(value.timestamp() <= 0) return;

    ecgSetting = value;


    if(ecgSetting.filter () == ECG_FILTER_EXTENDED){

        ecgSetting.setFilter (ECG_FILTER_DIAGNOS);
    }

    bool isChange=false;

    // if(!value.calib()){ //Calib == False
    // (+1) ECG_LEAD => index = 0 :: Calib
    switch (value.lead()) {
    case ECG_LEAD_I:
        if(smmconfig.ECG_LEAD != (0x01 & 0x0F)){
            smmconfig.ECG_LEAD = 0x01 & 0x0F;
            isChange = true;
        }
        break;
    case ECG_LEAD_II:
        if(smmconfig.ECG_LEAD != (0x02 & 0x0F)){
            smmconfig.ECG_LEAD = 0x02 & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_III:
        if(smmconfig.ECG_LEAD != (0x03 & 0x0F)){
            smmconfig.ECG_LEAD = 0x03 & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_aVR:
        if(smmconfig.ECG_LEAD != (0x05 & 0x0F)){
            smmconfig.ECG_LEAD = 0x05 & 0x0F;
            isChange = true;
        }
        break;
    case ECG_LEAD_aVL:
        if(smmconfig.ECG_LEAD != (0x07 & 0x0F)){
            smmconfig.ECG_LEAD = 0x07 & 0x0F;
            isChange = true;
        }
        break;
    case ECG_LEAD_aVF:
        if(smmconfig.ECG_LEAD != (0x06 & 0x0F)){
            smmconfig.ECG_LEAD = 0x06 & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_V1:
        if(smmconfig.ECG_LEAD != (0x04 & 0x0F)){
            smmconfig.ECG_LEAD = 0x04 & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_V2:
        if(smmconfig.ECG_LEAD != (0x08 & 0x0F)){
            smmconfig.ECG_LEAD = 0x08 & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_V3:
        if(smmconfig.ECG_LEAD != (0x09 & 0x0F)){
            smmconfig.ECG_LEAD = 0x09 & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_V4:
        if(smmconfig.ECG_LEAD != (0x0A & 0x0F)){
            smmconfig.ECG_LEAD = 0x0A & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_V5:
        if(smmconfig.ECG_LEAD != (0x0B & 0x0F)){
            smmconfig.ECG_LEAD = 0x0B & 0x0F;
            isChange = true;
        }

        break;
    case ECG_LEAD_V6:
        if(smmconfig.ECG_LEAD != (0x0C & 0x0F)){
            smmconfig.ECG_LEAD = 0x0C & 0x0F;
            isChange = true;
        }

        break;
    }
    //  }else {//Calib == True
    //   if(smmconfig.ECG_LEAD != (0x0 & 0x0F)){
    //      smmconfig.ECG_LEAD = 0x0 & 0x0F;
    //     isChange = true;
    // }

    // }


    if(smmconfig.ECG_GAIN != ((ECG_GAIN_TYPE)value.gain() & 0x07)){
        smmconfig.ECG_GAIN = (ECG_GAIN_TYPE)value.gain() & 0x07;
        isChange = true;
        emit DemoEcgGain(smmconfig.ECG_GAIN);
    }


    if(smmconfig.ECG_SWEEP != (ECG_SWEEP_TYPE)value.sweep()){
        smmconfig.ECG_SWEEP = (ECG_SWEEP_TYPE)value.sweep();
        isChange = true;
    }


    if((ECG_WIRE_TYPE)value.wire() == ECG_WIRE_3){
        if(smmconfig.ECG_10_35_FILTER != ((0x00)|(ECG_FILTER_TYPE)ecgSetting.filter())){
            smmconfig.ECG_10_35_FILTER = (0x00)|(ECG_FILTER_TYPE)ecgSetting.filter();
            isChange = true;
        }


    }else if((ECG_WIRE_TYPE)value.wire() == ECG_WIRE_5) {
        if(smmconfig.ECG_10_35_FILTER != ((0x04)|(ECG_FILTER_TYPE)ecgSetting.filter())){
            smmconfig.ECG_10_35_FILTER = (0x04)|(ECG_FILTER_TYPE)ecgSetting.filter();
            isChange = true;
        }


    }else if((ECG_WIRE_TYPE)value.wire() == ECG_WIRE_10) {
        if(smmconfig.ECG_10_35_FILTER != ((0x08)|(ECG_FILTER_TYPE)ecgSetting.filter())){
            smmconfig.ECG_10_35_FILTER = (0x08)|(ECG_FILTER_TYPE)ecgSetting.filter();
            isChange = true;
        }

    }


    switch ((ECG_PACE_TYPE)value.paceDetect()) {
    case ECG_PACE_OFF:
        if(smmconfig.PATIENTMODE == PATIENT_MODE_NEONATE){
            if(smmconfig.ECG_CPAN != 0x0){
                smmconfig.ECG_CPAN = 0x0;
                isChange = true;
            }

        }else if (smmconfig.PATIENTMODE == PATIENT_MODE_ADULT) {
            if(smmconfig.ECG_CPAN != 0x1){
                smmconfig.ECG_CPAN = 0x1;
                isChange = true;
            }

        }
        break;
    case ECG_PACE_ON:
        if(smmconfig.PATIENTMODE == PATIENT_MODE_NEONATE){
            if(smmconfig.ECG_CPAN != 0x2){
                smmconfig.ECG_CPAN = 0x2;
                isChange = true;
            }

        }else if (smmconfig.PATIENTMODE == PATIENT_MODE_ADULT) {
            if(smmconfig.ECG_CPAN != 0x3){
                smmconfig.ECG_CPAN = 0x3;
                isChange = true;
            }

        }
        break;

    case ECG_PACE_NUM_SIZE:
        break;
    }

    if(isChange){
        showStatusMessage("ConfigSequencer",MSGINFO);

        HostToSmm_CheckSum=0;
        Code1_step=0;
        Masimostep=0;


        // CmdSendSequencer();
        // QTimer::singleShot(1, this, SLOT(CmdSendSequencer()));
        _ecgRespChanged = true;
        if (!_ecgRespTimer.isActive()) {  // اگر در حال اجرا نیست، فقط یک بار استارت شود
            _ecgRespTimer.start(50);
        }
    }

}
void SMM::SPO2Setting(RepSpo2Setting value)
{
    if (value.timestamp() <= 0) {
        return;
    }

    if (spo2config.AVERAGETIME != value.averageTime()) {
        spo2config.AVERAGETIME = value.averageTime();

        enqueueMasimoCommand(
            HOSTTOMASIMO_COMMAND_AVERAGETIME,
            std::array<quint8, 6>{{
                static_cast<quint8>(spo2config.AVERAGETIME),
                0x00,
                0x00,
                0x00,
                0x00,
                0x00
            }});
    }

    if (spo2config.SENSIVITYMODE != value.sensivityMode() ||
        spo2config.FASTMODE != value.fastMode()) {

        spo2config.SENSIVITYMODE = value.sensivityMode();
        spo2config.FASTMODE = value.fastMode();

        quint8 algorithmMode = 0;

        if (spo2config.FASTMODE == SPO2_ALGORITHM_FAST_OFF) {
            switch (spo2config.SENSIVITYMODE) {
            case SPO2_SENSIVITYMODE_MAXIMUM:
                algorithmMode = 0;
                break;

            case SPO2_SENSIVITYMODE_NORMAL:
                algorithmMode = 1;
                break;

            case SPO2_SENSIVITYMODE_APOD:
                algorithmMode = 4;
                break;

            default:
                algorithmMode = 0;
                break;
            }
        } else if (spo2config.FASTMODE == SPO2_ALGORITHM_FAST_ON) {
            switch (spo2config.SENSIVITYMODE) {
            case SPO2_SENSIVITYMODE_MAXIMUM:
                algorithmMode = 2;
                break;

            case SPO2_SENSIVITYMODE_NORMAL:
                algorithmMode = 3;
                break;

            case SPO2_SENSIVITYMODE_APOD:
                algorithmMode = 7;
                break;

            default:
                algorithmMode = 2;
                break;
            }
        }

        enqueueMasimoCommand(
            HOSTTOMASIMO_COMMAND_ALGORITMMODE,
            std::array<quint8, 6>{{
                0x00,
                algorithmMode,
                0x00,
                0x00,
                0x00,
                0x00
            }});
    }
}
void SMM::RESPSetting(RepRespSetting value)
{
    qDebug()<<"RepRespSetting: "<<value.gain ();
    qDebug()<<"RepRespSetting: "<<value.timestamp ();
    if(value.timestamp() <= 0) return;
    if(smmconfig.RESP_DS_LEAD != (RESP_LEAD_TYPE)value.lead() || smmconfig.RESP_GAIN != (RESP_GAIN_TYPE)value.gain()){
        smmconfig.RESP_DS_LEAD = (RESP_LEAD_TYPE)value.lead();
        smmconfig.RESP_GAIN = (RESP_GAIN_TYPE)value.gain();
        emit DemoRespGain(smmconfig.RESP_GAIN);

        qDebug()<<value.gain();

        HostToSmm_CheckSum=0;
        Code1_step=0;
        Masimostep=0;

        // QTimer::singleShot(200, this, SLOT(CmdSendSequencer()));
        _ecgRespChanged = true;
        if (!_ecgRespTimer.isActive()) {
            _ecgRespTimer.start(50);
        }
    }
}

void SMM::initConnections()
{
    smmconfig.ECG_LEAD = 0x2;
    smmconfig.ECG_10_35_FILTER = 0x02;
    smmconfig.ECG_GAIN = 0x0;
    smmconfig.RESP_GAIN = 0x03;
    smmconfig.ECG_CPAN = 0x01;
    smmconfig.RESP_DS_LEAD = 0x0;
    smmconfig.MASIMO_AP = 0x0;
    smmconfig.SPO2_SM_FILTER = 0x0B;
    smmconfig.SPO2_GAIN = 0x03;
    smmconfig.SPEC_FLAG1 = 0x0E;
    smmconfig.MODULES_ONOFF = 0xFF;

    spo2config.AVERAGETIME = SPO2_AVERAGETIME_8;

}


void SMM::CmdSendSequencer()
{

    switch (Code1_step)
    {
    case 0:
        SmmStartCmd = QByteArray::fromHex((QString::number(170,16)).toLatin1());//header
        writeData(SmmStartCmd);

        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 1:
        SmmStartCmd = QByteArray::fromHex((QString::number(85,16)).toLatin1());//header
        writeData(SmmStartCmd);
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 2:
        SmmStartCmd = QByteArray::fromHex((QString::number(12,16)).toLatin1());//header//Length
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=12;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 3:
        SmmStartCmd = QByteArray::fromHex((QString::number(1,16)).toLatin1());//header//Code
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=1;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 4:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.ECG_LEAD,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.ECG_LEAD;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 5:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.ECG_10_35_FILTER,16)).toLatin1());
        writeData(SmmStartCmd);
        // qDebug() <<"ECG_10_35_FILTER"<<smmconfig.ECG_10_35_FILTER;
        HostToSmm_CheckSum+=smmconfig.ECG_10_35_FILTER;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 6:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.ECG_GAIN,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.ECG_GAIN;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 7:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.RESP_GAIN,16)).toLatin1());
        // qDebug()<<SmmStartCmd;
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.RESP_GAIN;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 8:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.ECG_CPAN,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.ECG_CPAN;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 9:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.RESP_DS_LEAD,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.RESP_DS_LEAD;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 10:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.MASIMO_AP,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.MASIMO_AP;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 11:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.SPO2_SM_FILTER,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.SPO2_SM_FILTER;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 12:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.SPO2_GAIN,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.SPO2_GAIN;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 13:
        //Code =>12 0x0E,0x04,0x0A
        switch (Masimostep) {
        case 0:
            smmconfig.SPEC_FLAG1 = 0x0E;
            SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.SPEC_FLAG1,16)).toLatin1());
            writeData(SmmStartCmd);
            HostToSmm_CheckSum+=smmconfig.SPEC_FLAG1;
            ++Code1_step;
            Masimostep++;
            QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
            break;
        case 1:
            smmconfig.SPEC_FLAG1 = 0x04;
            SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.SPEC_FLAG1,16)).toLatin1());
            writeData(SmmStartCmd);
            HostToSmm_CheckSum+=smmconfig.SPEC_FLAG1;
            ++Code1_step;
            Masimostep++;
            QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
            break;
        case 2:
            smmconfig.SPEC_FLAG1 = 0x0A;
            SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.SPEC_FLAG1,16)).toLatin1());
            writeData(SmmStartCmd);
            HostToSmm_CheckSum+=smmconfig.SPEC_FLAG1;
            ++Code1_step;
            Masimostep++;
            QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
            break;

        }
        break;
    case 14:
        SmmStartCmd = QByteArray::fromHex((QString::number(smmconfig.MODULES_ONOFF,16)).toLatin1());
        writeData(SmmStartCmd);
        HostToSmm_CheckSum+=smmconfig.MODULES_ONOFF;
        ++Code1_step;
        QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        break;
    case 15:
        //   qDebug() <<HostToSmm_CheckSum;
        SmmStartCmd = QByteArray::fromHex((QString::number(HostToSmm_CheckSum,16)).toLatin1());
        writeData(SmmStartCmd);
        Code1_step=0;

        HostToSmm_CheckSum=0;

        if(Masimostep < 3 ){

            QTimer::singleShot(20, this, SLOT(CmdSendSequencer()));
        }else {
            isCommandRunning = false;
            emit commandFinished();
            Masimostep = 0;
        }
        break;
    default:
        break;
    }
    return;
}
void SMM::CmdSendSPO2Sequencer()
{
    const auto sendByte = [this](quint8 value) {
        const QByteArray data(
            1,
            static_cast<char>(value));

        writeData(data);
    };

    const auto scheduleNextByte = [this]() {
        ++Code2_step;

        QTimer::singleShot(
            10,
            this,
            SLOT(CmdSendSPO2Sequencer()));
    };

    switch (Code2_step) {
    case 0:
        // AA
        sendByte(0xAA);
        scheduleNextByte();
        break;

    case 1:
        // 55
        sendByte(0x55);
        scheduleNextByte();
        break;

    case 2:
        // SMM payload length
        sendByte(0x0B);
        HostToSmmMasimo_CheckSum += 0x0B;
        scheduleNextByte();
        break;

    case 3:
        // SMM command code
        sendByte(0x02);
        HostToSmmMasimo_CheckSum += 0x02;
        scheduleNextByte();
        break;

    case 4:
        // SpO2 configuration header
        sendByte(0x02);
        HostToSmmMasimo_CheckSum += 0x02;
        scheduleNextByte();
        break;

    case 5:
        // Masimo command
        sendByte(HostToMasimo_Command);

        HostToMasimo_CheckSum +=
            HostToMasimo_Command;

        HostToSmmMasimo_CheckSum +=
            HostToMasimo_Command;

        scheduleNextByte();
        break;

    case 6:
        // Masimo data 0
        sendByte(HostToMasimo_Data[0]);

        HostToMasimo_CheckSum +=
            HostToMasimo_Data[0];

        HostToSmmMasimo_CheckSum +=
            HostToMasimo_Data[0];

        scheduleNextByte();
        break;

    case 7:
        // Masimo data 1
        sendByte(HostToMasimo_Data[1]);

        HostToMasimo_CheckSum +=
            HostToMasimo_Data[1];

        HostToSmmMasimo_CheckSum +=
            HostToMasimo_Data[1];

        scheduleNextByte();
        break;

    case 8:
        // Masimo data 2
        sendByte(HostToMasimo_Data[2]);

        HostToMasimo_CheckSum +=
            HostToMasimo_Data[2];

        HostToSmmMasimo_CheckSum +=
            HostToMasimo_Data[2];

        scheduleNextByte();
        break;

    case 9:
        // Masimo data 3
        sendByte(HostToMasimo_Data[3]);

        HostToMasimo_CheckSum +=
            HostToMasimo_Data[3];

        HostToSmmMasimo_CheckSum +=
            HostToMasimo_Data[3];

        scheduleNextByte();
        break;

    case 10:
        // Masimo data 4
        sendByte(HostToMasimo_Data[4]);

        HostToMasimo_CheckSum +=
            HostToMasimo_Data[4];

        HostToSmmMasimo_CheckSum +=
            HostToMasimo_Data[4];

        scheduleNextByte();
        break;

    case 11:
        // Masimo data 5
        sendByte(HostToMasimo_Data[5]);

        HostToMasimo_CheckSum +=
            HostToMasimo_Data[5];

        HostToSmmMasimo_CheckSum +=
            HostToMasimo_Data[5];

        scheduleNextByte();
        break;

    case 12: {
        // Masimo checksum
        const quint8 masimoChecksum =
            static_cast<quint8>(
                HostToMasimo_CheckSum & 0xFF);

        sendByte(masimoChecksum);

        HostToSmmMasimo_CheckSum +=
            masimoChecksum;

        scheduleNextByte();
        break;
    }

    case 13:
        // ETX
        sendByte(0x03);
        HostToSmmMasimo_CheckSum += 0x03;
        scheduleNextByte();
        break;

    case 14: {
        // SMM checksum
        const quint8 smmChecksum =
            static_cast<quint8>(
                HostToSmmMasimo_CheckSum & 0xFF);

        sendByte(smmChecksum);

        Code2_step = 0;
        HostToMasimo_CheckSum = 0;
        HostToSmmMasimo_CheckSum = 0;

        _masimoCommandInProgress = false;
        isCommandRunning = false;

        emit commandFinished();

        startNextMasimoCommand();
        break;
    }

    default:
        Code2_step = 0;
        HostToMasimo_CheckSum = 0;
        HostToSmmMasimo_CheckSum = 0;

        _masimoCommandInProgress = false;
        isCommandRunning = false;

        emit commandFinished();

        startNextMasimoCommand();
        break;
    }
}
float SMM::masimoRound_10(quint16 Input, quint16 Limit, quint16 Divide, quint8 DigitPoint)
{
    float  data1;
    float  data2;

    if(Divide<=0)
    {
        return 0;
    }

    if(Input<=(Limit*Divide))
    {
        data2=(float)(Input-(Input/Divide)*Divide);

        data2/=Divide;
        switch(DigitPoint)
        {
        case 1: // round in 1 point
            if(data2 >= 0.5)
            {
                Input/=Divide;
                Input*=Divide;
                Input+=Divide;
            }
            break;
        case 2: // round in 2 point
            data2*=100;
            data2=data2-(int)(data2/10+0.000001)*10;
            data2/=10;
            if(data2 >= 0.5)
            {
                Input/=(Divide/10);
                Input*=(Divide/10);
                Input+=(Divide/10);
            }
            break;
        case 3: // round in 3 point
            //              data2*=1000;
            //              data2=data2-(Int)(data2/10+0.000001)*10;
            //              data2/=10;
            //              if(data2 >= 0.5)
            //              {
            //                Input/=(Divide/100);
            //                Input*=(Divide/100);
            //                Input+=(Divide/100);
            //              }

            //              data2=(Float)(Input-(Input/Divide)*Divide);
            //              data2/=Divide;
            //
            data2*=100;
            data2=data2-(int)(data2/10+0.000001)*10;
            data2/=10;
            if(data2 >= 0.5)
            {
                Input/=(Divide/10);
                Input*=(Divide/10);
                Input+=(Divide/10);
            }
            break;
        }

        data1=(float)Input/Divide;
        if(data1>Limit)
        {
            data1=-1;//(float)INVALID_NUMBER;
        }
    }
    else
    {
        data1=-1;//(float)BLANK_NUMBER;
    }
    return data1;
}
void SMM::readData(){

    QByteArray data = serial->readAll();

    for (uint i=0;i<data.length();++i)
    {
        if (Qdata.size() > 1024) {
            // Qdata.dequeue();
            showStatusMessage("Overflow Qdata ",MSGERROR);
        }
        Qdata.enqueue(data[i]);
    }

    dataAnalyst();

}
void SMM::dataAnalyst()
{
    while(Qdata.length() > 255)
    {
        //for finding header------------------------------------
        for (int i=0;i<1000;++i)
        {
            if(Qdata.dequeue() == 0xAA)
            {
                if(Qdata.dequeue() == 0x55)
                {
                    break;
                }
            }
        }

        uint8_t len= Qdata.dequeue();
        SMM_CODE code = (SMM_CODE)(Qdata.dequeue());
        uint8_t Wdata0,Wdata1;

        switch(code)
        {
        case Module_ECG: //Ecg graphic Signals
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);


                //  QVector<QVector<ECG_DATA_TYPE>> EcgSig(QVector<QVector<ECG_DATA_TYPE>>(12));
                // RepEcg myEcgData;

                if(ecgSetting.wire () == ECG_WIRE_3){

                    if(ecgSetting.lead () == ECG_LEAD_I)
                    {
                        for (int i=0;i<8;++i)
                            EcgSig[ECG_LEAD_I].append(SmmPacket.dequeue());

                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_II].append(127);
                        }
                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_III].append(127);
                        }
                    }
                    else if(ecgSetting.lead () == ECG_LEAD_II)
                    {
                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_I].append(127);
                        }

                        for (int i=0;i<8;++i)
                            EcgSig[ECG_LEAD_II].append(SmmPacket.dequeue());


                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_III].append(127);
                        }
                    }
                    else if(ecgSetting.lead () == ECG_LEAD_III)
                    {
                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_I].append(127);
                        }

                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_II].append(127);
                        }


                        for (int i=0;i<8;++i)
                            EcgSig[ECG_LEAD_III].append(SmmPacket.dequeue());
                    }else {
                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_I].append(127);
                        }

                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_II].append(127);
                        }


                        for (int i=0;i<8;++i){
                            SmmPacket.dequeue();
                            EcgSig[ECG_LEAD_III].append(127);
                        }
                    }



                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_V1].append(127);
                    }

                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_aVR].append(127);
                    }

                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_aVF].append(127);
                    }

                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_aVL].append(127);
                    }


                }else {

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_I].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_II].append(SmmPacket.dequeue());


                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_III].append(SmmPacket.dequeue());



                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_V1].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_aVR].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_aVF].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_aVL].append(SmmPacket.dequeue());
                }




                myEcgData.setEcgSignal(EcgSig);
                // mySMMFlag.setFlag2(SmmPacket.dequeue());
                quint8 flag2 = SmmPacket.dequeue();

                //  qDebug() << myEcgFlag.wireType();
                // qDebug() << "Status:" << bin << flag2;
                // for(uint8_t i=0x80;i!=0;i>>=1){
                //     qDebug() << "i: "<<i;root
                //      qDebug() << ((flag2&i)?'1':'0');
                // }

                myEcgFlag.setBeat(flag2&1);
                myRespFlag.setBeat(flag2&2);
                myEcgFlag.setCheck_RF(flag2&4);
                myEcgFlag.setCheck_C1(flag2&8);

                quint8 EG0 = (flag2 & 16) >> 4;
                quint8 EG1 = (flag2 & 32) >> 5;
                quint8 EG2 = (flag2 & 64) >> 6;

                myEcgData.setGain((EG2 << 2) | (EG1 << 1) | EG0);

                //                if(myEcgFlag.wireType() != ECG_WIRE_10){
                //                    switch (((flag2&128)?'1':'0')) {
                //                    case '0':
                //                        myEcgFlag.setWireType(ECG_WIRE_3);
                //                        break;
                //                    case '1':
                //                        myEcgFlag.setWireType(ECG_WIRE_5);
                //                    break;
                //                    }
                //                }



                //  if(myEcgData.ecgSignal().at(0).length() == 16){
                myEcgData.setTimestamp(SharedClockNowMs());
                //  myEcgData.setEcgSignal (EcgDownsample(myEcgData.ecgSignal(),smmconfig.ECG_SWEEP));
                Q_EMIT sendOutEcgData(myEcgData);
                // }
                //                auto& frame = myEcgData.ecgSignal ()[1];
                //                ecgBuffer.append(frame);




                for (int i=0;i<12;++i)
                    EcgSig[i].clear();

                //  myEcgFlag.setTimestamp(SharedClockNowMs());
                Q_EMIT sendEcgFlag(myEcgFlag);

                //  myRespFlag.setTimestamp(SharedClockNowMs());
                Q_EMIT sendOutRespFlag(myRespFlag);




            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);

                //remove invalid data from graphic buffer
                SmmPacket.clear();
            }
            break;
        case Module_ECG_RawII_Signal://Ecg LeadII raw data
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                QVector<ECG_RAWDATA_TYPE> EcgRawSigLeadII;
                for (int i=0;i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRawSigLeadII.append((quint16)((Wdata1<<8)+Wdata0));
                    //EcgRawSigLeadII.enqueue((uint16_t)((Wdata1<<8)+Wdata0));
                }
                RepEcgRawChosen myEcgRawData;
                myEcgRawData.setEcgRawSignal(EcgRawSigLeadII);
                // wFile.append(EcgRawSigLeadII);

                myEcgRawData.setTimestamp(SharedClockNowMs());
                // qDebug()<<myEcgRawData.ecgRawSignal ().size ();
                Q_EMIT sendOutRawECGIIData(myEcgRawData);

                //tofile
                //                      contfile++;
                //                      if(contfile==2000){
                //                           qDebug() << " *********************************************************";
                //                          writetoFile(wFile);
                //                          exit(0);
                //                      }
            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data
                SmmPacket.clear();
            }
            break;
        case Module_RESP://Respiration graphic signal
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                QVector<RESP_DATA_TYPE> Resp;
                for (int i=0;i<8;++i)
                {
                    Resp.append (SmmPacket.dequeue());
                }



                myRespData.setRespData(Resp);



                myRespData.setTimestamp(SharedClockNowMs());
                // myRespData.setRespData(RespDownsample(myRespData.respData()));
                Q_EMIT sendOutRESPData(myRespData);
            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data
                SmmPacket.clear();
            }
            break;
        case Module_Parameters_ERT: //Parameters: HR,RR,Apnea,T1,T2
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                //  RepErtParameter myERTData;

                Wdata0=SmmPacket.dequeue();
                Wdata1=SmmPacket.dequeue();
                // myERTData.setHeartRate((quint16)((Wdata0<<8)|Wdata1));

                //Flag
                // mySMMFlag.setFlag1(SmmPacket.dequeue());
                //mySMMFlag.setFlag3(SmmPacket.dequeue());
                quint8 flag1 = SmmPacket.dequeue();
                myEcgFlag.setCheck_LA(flag1&1);
                myEcgFlag.setCheck_RA(flag1&2);
                myEcgFlag.setCheck_LL(flag1&4);
                myEcgFlag.setCheck_LEADS(flag1&8);
                myEcgFlag.setAsystole(flag1&16);
                myEcgFlag.setSignalWeak(flag1&32);
                myEcgFlag.setNoCable(flag1&64);
                myRespFlag.setCheckLead(flag1&128);

                //  qDebug()<<"flag1: "<<flag1;

                quint8 flag3 = SmmPacket.dequeue();

                //Resp
                myRespParamData.setRespRate(SmmPacket.dequeue());
                myRespParamData.setApnea(SmmPacket.dequeue());
                Q_EMIT sendOutRESPParamData(myRespParamData);
                //End Resp

                //Temp
                RepTempResult myTemp;
                Wdata1=SmmPacket.dequeue();
                Wdata0=SmmPacket.dequeue();
                myTemp.setT1(Wdata1+Wdata0/10.0);

                Wdata1=SmmPacket.dequeue();
                Wdata0=SmmPacket.dequeue();
                myTemp.setT2(Wdata1+Wdata0/10.0);

                if(myTemp.t1() != 255 && myTemp.t2() != 255)
                    myTemp.setTd(std::abs(myTemp.t2() - myTemp.t1()));
                else
                    myTemp.setTd(255);

                // myTemp.setTimestamp(SharedClockNowMs());
                Q_EMIT sendOutTempData(myTemp);
                //End Temp

            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data
                SmmPacket.clear();
            }
            break;
        case Module_IBP12://IBP1,IBP2
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                RepIbp myIBP1;
                QVector<IBP_DATA_TYPE> IBP1;
                for (int i=0;i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    IBP1.append((quint16)(Wdata1<<8)+Wdata0);

                }
                myIBP1.setIbpData(IBP1);



                myIBP1.setTimestamp(SharedClockNowMs());
                // myIBP1.setIbpData(IbpDownsample(myIBP1.ibpData()));
                Q_EMIT sendOutIBP1Data(myIBP1);


                RepIbp myIBP2;
                QVector<IBP_DATA_TYPE> IBP2;
                for (int i=0;i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    IBP2.append((quint16)(Wdata1<<8)+Wdata0);
                }
                myIBP2.setIbpData(IBP2);
                myIBP2.setTimestamp(SharedClockNowMs());
                // myIBP2.setIbpData(IbpDownsample(myIBP2.ibpData()));
                Q_EMIT sendOutIBP2Data(myIBP2);


            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data
                SmmPacket.clear();
            }
            break;
        case Module_IBP34://IBP3 , IBP4
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                RepIbp myIBP3;
                QVector<IBP_DATA_TYPE> IBP3;
                for (int i=0;i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    IBP3.append((quint16)(Wdata1<<8)+Wdata0);
                }
                myIBP3.setIbpData(IBP3);
                myIBP3.setTimestamp(SharedClockNowMs());
                // myIBP3.setIbpData(IbpDownsample(myIBP3.ibpData()));
                //  Q_EMIT sendOutIBP3Data(myIBP3);

                RepIbp myIBP4;
                QVector<IBP_DATA_TYPE> IBP4;
                for (int i=0;i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    IBP4.append((quint16)(Wdata1<<8)+Wdata0);
                }
                myIBP4.setIbpData(IBP4);
                myIBP4.setTimestamp(SharedClockNowMs());
                //myIBP4.setIbpData(IbpDownsample(myIBP4.ibpData()));
                //  Q_EMIT sendOutIBP4Data(myIBP4);

            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data
                SmmPacket.clear();
            }
            break;
        case Module_CO: //CO signal
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);

                RepCo myCO;
                QVector<CO_DATA_TYPE> TB;
                for (int i=0;i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    TB.append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                myCO.setTbData(TB);
                QVector<CO_DATA_TYPE> TI;
                for (int i=0;i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    TI.append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                myCO.setTiData(TI);
                myCO.setTimestamp(SharedClockNowMs());
                //   Q_EMIT sendOutCOData(myCO);

            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data
                SmmPacket.clear();
            }
            break;
        case Module_MASIMO_Signal://Internal Spo2 Module waveform , Flag4 (indirect)
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                SmmPacket.clear();
            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data
                SmmPacket.clear();
            }
            break;
        case Module_MASIMO_Parameters: //Masimo parameters (indirect)
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                SmmPacket.clear();
            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data from graphic buffer
                SmmPacket.clear();
            }
            break;
        case Module_Introduce://Introduce data
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                for(int i=0; i<len-1;++i)
                    IntroduceStrings.enqueue(SmmPacket.dequeue());
            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data from graphic buffer
                SmmPacket.clear();
            }
            break;
        case Module_ECG_V26_Signal://LeadV2 to LeadV6 graphic data
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);

                if(ecgSetting.wire () == ECG_WIRE_10){

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_V2].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_V3].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_V4].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_V5].append(SmmPacket.dequeue());

                    for (int i=0;i<8;++i)
                        EcgSig[ECG_LEAD_V6].append(SmmPacket.dequeue());

                }else {
                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_V2].append(127);
                    }
                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_V3].append(127);
                    }
                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_V4].append(127);
                    }
                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_V5].append(127);
                    }
                    for (int i=0;i<8;++i){
                        SmmPacket.dequeue();
                        EcgSig[ECG_LEAD_V6].append(127);
                    }
                }



                myEcgData.setEcgSignal(EcgSig);
                //mySMMFlag.setLeadOffV26(SmmPacket.dequeue());
                quint8 LeadOffV26=SmmPacket.dequeue();

                myEcgFlag.setCheck_C2(LeadOffV26&1);
                myEcgFlag.setCheck_C3(LeadOffV26&2);
                myEcgFlag.setCheck_C4(LeadOffV26&4);
                myEcgFlag.setCheck_C5(LeadOffV26&8);
                myEcgFlag.setCheck_C6(LeadOffV26&16);
                //myEcgFlag.set(LeadOffV26&32);
                //64
                myEcgFlag.setIsWire10(LeadOffV26&128);







            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data from graphic buffer
                SmmPacket.clear();
            }
            break;
            //12
        case Module_RAINBOW_Packet: // Masimo Direct packets
            if (checkSUM(len, code) != Qdata.dequeue()) {
                showStatusMessage("CheckSum error : code " + QString::number(code), MSGERROR);
                SmmPacket.clear();
                break;
            }

            showStatusMessage("Packet code " + QString::number(code), MSGSMMCODE);

            // Transfer packet data
            for (int i = 0; i < len - 1; ++i)
                RainbowPacket.append(SmmPacket.dequeue());

            // Process packets when buffer exceeds threshold
            while (RainbowPacket.length() >=14) {
                // Search for packet header (0x02)
                for (int i = 0; i < 1000 && RainbowPacket.length() >= 14; ++i) {
                    if (RainbowPacket.dequeue() != 0x02)
                        continue;

                    qint16 seq = RainbowPacket.dequeue();

                    // Verify checksum
                    if (checkSUM_Rainbow(seq) != RainbowPacket.dequeue()) {
                        showStatusMessage("CheckSum error : seq " + QString::number(seq), MSGERROR);
                        SmmRainbowPacket.clear();
                        continue;
                    }

                    showStatusMessage("Packet seq " + QString::number(seq), MSGRAINBOWCODE);

                    QVector<quint8> waveformData;
                    waveformData.reserve(8);
                    quint16 dataValue;
                    bool isReserved = false;

                    // Process sequence-specific data
                    switch (seq) {
                    case 0:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setSpo2(dataValue);
                        paramSpo2.spo2 = dataValue;
                        break;
                    case 1:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setPr(dataValue);
                        paramSpo2.pr = dataValue;
                        break;
                    case 2:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setPi(dataValue);
                        paramSpo2.pi = dataValue;
                        break;
                    case 3:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setExceptions1(dataValue);
                        break;
                    case 4:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setSensorType((SPO2_SENSORTYPE)dataValue);
                        break;
                    case 5:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setWaveformMode(dataValue);
                        break;
                    case 6:
                    case 8:
                    case 24:
                        isReserved = true;
                        SmmRainbowPacket.dequeue();
                        SmmRainbowPacket.dequeue();
                        break;
                    case 7:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setExceptions2(dataValue);
                        break;
                    case 9:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setProductID(dataValue);
                        break;
                    case 10:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setDspFirmware(dataValue);
                        break;
                    case 11:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setMcuFirmware(dataValue);
                        break;
                    case 12:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setHwRevision(dataValue);
                        break;
                    case 13:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setSensorFailure((SPO2_SENSORFAILURE)dataValue);
                        break;
                    case 14:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setBoardMode(dataValue);
                        break;
                    case 15:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setWaveform01(dataValue);
                        break;
                    case 16:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setWaveform23(dataValue);
                        break;
                    case 17:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setWaveform45(dataValue);
                        break;
                    case 18:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setAveragingTime((SPO2_AVERAGETIME)dataValue);
                        break;
                    case 19:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setAlgorithmMode(dataValue);
                        break;
                    case 20:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setPvi(dataValue);
                        paramSpo2.pvi = dataValue;
                        break;
                    case 21:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setAlarmSpo2(dataValue);
                        break;
                    case 22:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setExceptions3_1(dataValue);
                        break;
                    case 23:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setExceptions3_2(dataValue);
                        break;
                    case 25:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setHostConfigurableFeatures(dataValue);
                        break;
                    case 61:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setDiagnosticFailureCode(dataValue);
                        break;
                    case 62:
                        dataValue = (SmmRainbowPacket.dequeue() << 8) | SmmRainbowPacket.dequeue();
                        myRainbow.setBoardFailureCode(dataValue);
                        break;

                    default:
                        if (seq >= 26 && seq <= 60) {
                            // Reserved range
                            isReserved = true;
                            SmmRainbowPacket.dequeue();
                            SmmRainbowPacket.dequeue();
                        } else {
                            showStatusMessage("default::invalid data 'RainbowPacket'", MSGERROR);
                            // Remove invalid data until end marker (0x03)
                            for (int j = 0; j < 13 && RainbowPacket.dequeue() != 0x03; ++j);
                            continue;
                        }
                    }

                    // Read waveform data (8 bytes)
                    for (int j = 0; j < 8; ++j)
                        waveformData.append(SmmRainbowPacket.dequeue());

                    myRainbow.setSignalData(waveformData);





                    if (seq == 0) {
                        // cuz we need the raw values
                        RepRainbow rawCopy = myRainbow;
                        rawCopy.setSpo2(paramSpo2.spo2);
                        rawCopy.setPr(paramSpo2.pr);
                        rawCopy.setPi(paramSpo2.pi);
                        rawCopy.setPvi(paramSpo2.pvi);
                        writeRawRainbow(rawCopy);
                    }





                    // Update timestamp
                    if (timestampCounter >= 1000)
                        timestampCounter = 0;

                    //  myRainbow.setTimestamp(SharedClockNowMs());


                    processRainbowData(true);

                }
            }
            break;
        case Module_SM12: //for SM12 =>13
            showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
            SmmPacket.clear();
            break;
        case Module_ECG_Raw_Signal:// 15 Raw data : LeadI,LeadIII,LeadV1,LeadV2,LeadV3,LeadV4,LeadV5,LeadV6
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);


                QVector<QVector<ECG_RAWDATA_TYPE>> EcgRowSig(QVector<QVector<ECG_RAWDATA_TYPE>>(8));
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_I].append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_II].append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_V1].append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_V2].append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_V3].append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_V4].append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_V5].append((uint16_t)((Wdata1<<8)+Wdata0));
                }
                for(int i=0; i<8;++i)
                {
                    Wdata1=SmmPacket.dequeue();
                    Wdata0=SmmPacket.dequeue();
                    EcgRowSig[ECG_RAW_LEAD_V6].append((uint16_t)((Wdata1<<8)+Wdata0));
                }

                RepEcgRaw myEcgRow;
                myEcgRow.setEcgRawSignal(EcgRowSig);

                myEcgRow.setTimestamp(SharedClockNowMs());
                Q_EMIT sendOutRawECG(myEcgRow);
            }
            else
            {
                showStatusMessage("CheckSum error : code 15 "+QString::number(code),MSGERROR);
                //remove invalid data from graphic buffer
                SmmPacket.clear();
            }
            break;
        case Module_External_SPO2_Packet://External Masimo Direct packets
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                showStatusMessage("Packet code "+QString::number(code),MSGSMMCODE);
                for(int i=0; i<len-1;++i)
                    ExtSpo2Packet.enqueue(SmmPacket.dequeue());
            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data from buffer
                SmmPacket.clear();
            }
            break;
        case Module_Biolight_Spo2_Packet:
            if(checkSUM(len,code) == Qdata.dequeue())
            {
                // qDebug()<<"Biolight_Spo2_Packet";

                quint8 byte0 = SmmPacket.dequeue();
                quint8 byte1 = SmmPacket.dequeue();
                quint8 byte2 = SmmPacket.dequeue();
                quint8 byte3 = SmmPacket.dequeue();
                quint8 byte4 = SmmPacket.dequeue();
                quint8 byte5 = SmmPacket.dequeue();
                quint8 byte6 = SmmPacket.dequeue();
                quint8 byte7 = SmmPacket.dequeue();
                quint8 byte8 = SmmPacket.dequeue();

                // --- Parse fields ---
                quint8 signalStrength = byte0 & 0x0F;             // bits 0-3
                bool signalWeak = byte0 & 0x10;                   // bit 4
                bool beep = byte0 & 0x20;                         // bit 5
                bool sensorOff = byte0 & 0x40;                    // bit 6
                bool pulseSearch = byte0 & 0x80;                  // bit 7

                quint8 waveform = byte1;                          // 0-99 valid, 127 invalid
                quint8 bargraph = byte2;                          // 0-15
                quint8 spo2 = byte3;                              // 0-100 valid, 127 invalid
                quint16 pulseRate = (byte4 << 8) | byte5;         // 0-300 valid, 255 invalid
                quint8 mode = byte6;                              // 0/1/2 = adult/newborn/pediatric
                quint8 version = byte7 * 10 + byte8;              // version number (e.g. 12)

                // --- Debug output ---
                //                qDebug() << "SignalStrength:" << signalStrength
                //                         << "Weak:" << signalWeak
                //                         << "Beep:" << beep
                //                         << "SensorOff:" << sensorOff
                //                         << "PulseSearch:" << pulseSearch;

                //                qDebug() << "Waveform:" << waveform
                //                         << "Bargraph:" << bargraph
                //                         << "SpO2:" << spo2
                //                         << "PulseRate:" << pulseRate
                //                         << "Mode:" << mode
                //                         << "Version:" << version;


                Q_EMIT sendOutSpo2SignalData(deCodeSpo2Signal(waveform,waveform));



                RepSpO2ParamResult mySpo2Param;

                mySpo2Param.setSpo2(spo2);
                mySpo2Param.setPr(pulseRate);
                mySpo2Param.setPi(signalStrength);
                //                mySpo2Param.setPvi(myRainbow.pvi ());
                //                mySpo2Param.setSensorType(myRainbow.sensorType ());
                //                mySpo2Param.setSensorFailure(myRainbow.sensorFailure ());
                //  mySpo2Param.setTimestamp(SharedClockNowMs());

                Q_EMIT sendOutSpo2ParamData(mySpo2Param);
            }
            else
            {
                showStatusMessage("CheckSum error : code "+QString::number(code),MSGERROR);
                //remove invalid data from buffer
                SmmPacket.clear();
            }
            break;
        default:
            //remove invalid data from graphic buffer
            SmmPacket.clear();
            break;
        }

    }




}

RepSpO2Result SMM::deCodeSpo2Signal(
    quint8 w1,
    quint8 w2,
    bool beat)
{
    Q_UNUSED(w2);

    QVector<quint8> PlethData;

    quint8 u1 = 0;
    quint8 SigData = 0;

    u1 = 127 - static_cast<qint8>(w1);

    if (u1 > 253)
    {
        u1 = 253;
    }
    else if (u1 < 1)
    {
        u1 = 1;
    }

    switch (PLETHSignalAverage++)
    {
    case 0:
        SigData = (((SPO2SignalBack * 5) + (u1 * 3)) >> 3);

        if (SigData > 253)
        {
            SigData = 253;
        }
        else if (SigData < 1)
        {
            SigData = 1;
        }

        PlethData.append(SigData);
        PlethData.append(u1);
        break;

    case 1:
        SigData = (((SPO2SignalBack * 3) + (u1 * 5)) >> 3);

        if (SigData > 253)
        {
            SigData = 253;
        }
        else if (SigData < 1)
        {
            SigData = 1;
        }

        PlethData.append(SigData);
        break;

    case 2:
        SigData = (((SPO2SignalBack * 6) + (u1 * 2)) >> 3);

        if (SigData > 253)
        {
            SigData = 253;
        }
        else if (SigData < 1)
        {
            SigData = 1;
        }

        PlethData.append(SigData);

        SigData = ((SPO2SignalBack + (u1 * 7)) >> 3);

        if (SigData > 253)
        {
            SigData = 253;
        }
        else if (SigData < 1)
        {
            SigData = 1;
        }

        PlethData.append(SigData);
        break;

    case 3:
        SigData = ((SPO2SignalBack + u1) >> 1);

        if (SigData > 253)
        {
            SigData = 253;
        }
        else if (SigData < 1)
        {
            SigData = 1;
        }

        PlethData.append(SigData);
        break;

    case 4:
        SigData = (((SPO2SignalBack * 7) + u1) >> 3);

        if (SigData > 253)
        {
            SigData = 253;
        }
        else if (SigData < 1)
        {
            SigData = 1;
        }

        PlethData.append(SigData);

        SigData = (((SPO2SignalBack * 2) + (u1 * 6)) >> 3);

        if (SigData > 253)
        {
            SigData = 253;
        }
        else if (SigData < 1)
        {
            SigData = 1;
        }

        PlethData.append(SigData);

        PLETHSignalAverage = 0;
        break;

    default:
        PLETHSignalAverage = 0;
        break;
    }

    SPO2SignalBack = u1;

    if (timestampCounter >= 1000)
    {
        timestampCounter = 0;
    }

    RepSpO2Result mySpO2Signal;

    mySpO2Signal.setSignalData(PlethData);
    mySpO2Signal.setTimestamp(
        nextSpo2Timestamp(PlethData.size()));
    mySpO2Signal.setCounter(timestampCounter);
    mySpO2Signal.setBeat(beat);

    return mySpO2Signal;
}

quint8 SMM::checkSUM(uint8_t len,SMM_CODE code)
{
    quint8 sum=len+code;
    quint8 temp;
    SmmPacket.clear();
    for(int i=0;i<len-1;++i)
    {
        temp=Qdata.dequeue();
        sum+=temp;
        SmmPacket.enqueue(temp);
    }

    return sum;
}
quint8 SMM::checkSUM_Rainbow(qint16 seq)
{
    quint8 sum=seq;
    quint8 temp;
    SmmRainbowPacket.clear();
    for(int i=0;i<10;++i)
    {
        temp=RainbowPacket.dequeue();
        sum+=temp;
        SmmRainbowPacket.enqueue(temp);
    }

    return sum;
}

void SMM::StartSequencer()
{

    switch (Startstep)
    {
    case 0:
        SmmStartCmd = QByteArray::fromHex(SmmStartChar1.toLatin1());
        writeData(SmmStartCmd);
        ++Startstep;
        QTimer::singleShot(10, this, SLOT(StartSequencer()));
        break;
    case 1:
        SmmStartCmd = QByteArray::fromHex(SmmStartChar2.toLatin1());
        writeData(SmmStartCmd);
        ++Startstep;
        QTimer::singleShot(10, this, SLOT(StartSequencer()));
        break;
    case 2:
        SmmStartCmd = QByteArray::fromHex(SmmStartChar3.toLatin1());
        writeData(SmmStartCmd);

        Startstep=0;
        // QTimer::singleShot(10, this, SLOT(CmdSendSequencer()));
        QTimer::singleShot(10, this, [this]() {
            //treu-> ارسال دوره‌ای هر 500ms
            //false-> ارسال فقط زمانی که تنظیمات تغییر کنه
            setSendPeriodically(false);
        });

        break;
    default:
        break;
    }
    return;

}

void SMM::writetoFile(const QVector<quint16> &data){
    QFile file("/root/Spo2Demo.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                  QFile::Text))
    {
        showStatusMessage("Could not open file for writing",MSGINFO);
        return;
    }else {
        showStatusMessage("writetoFile",MSGINFO);
    }

    // To write text, we use operator<<(),
    // which is overloaded to take
    // a QTextStream on the left
    // and data types (including QString) on the right

    QTextStream out(&file);
    for(int i=0;i<data.size ();++i)
        out << data[i]<<"\n";
    file.flush();
    file.close();


    //tofile
    //      contfile++;
    //      if(contfile==2000){
    //           qDebug() << " *********************************************************";
    //          writetoFile(file);
    //          exit(0);
    //      }


}

quint16 SMM::Byte2Word(quint8 byte1, quint8 byte2)
{
    //    Word2Byte w2b;
    //    w2b.Byte.B0 = byte1;
    //    w2b.Byte.B1 = byte2;
    //    return w2b.Word;

}



QString SMM::generateVersion()
{
    QString version =  QString("📢 Version %1.%2.%3 (Build %4)")
            .arg(APP_MAJOR)
            .arg(APP_MINOR)
            .arg(APP_BUILD)
            .arg(BUILD_TIME);

    qDebug() << version;
    return version;
}

void SMM::applyECG_RESP_Settings()
{

    if (!_ecgRespChanged) return;
    _ecgRespChanged = false;

    showStatusMessage("Queueing ECG & RESP settings...", MSGINFO);

    if (!commandQueue.contains("ECG_RESP")) {
        commandQueue.enqueue("ECG_RESP");
    }

    processNextCommand();

}

void SMM::applySPO2_Settings()
{

    if (!_spo2Changed) return;
    _spo2Changed = false;

    showStatusMessage("Queueing SPO2 settings...", MSGINFO);

    if (!commandQueue.contains("SPO2")) {
        commandQueue.enqueue("SPO2");
    }

    processNextCommand();

}

void SMM::processNextCommand()
{

    if (isCommandRunning || commandQueue.isEmpty()) return;

    isCommandRunning = true;
    QString command = commandQueue.dequeue();

    if (command == "ECG_RESP") {
        showStatusMessage("Executing ECG & RESP settings...", MSGINFO);
        connect(this, &SMM::commandFinished, this, &SMM::processNextCommand);
        QTimer::singleShot(200, this, [this]() {
            CmdSendSequencer();
            // qDebug()<<"CmdSendSequencer";
        });
    }
    else if (command == "SPO2") {
        showStatusMessage("Executing SPO2 settings...", MSGINFO);
        connect(this, &SMM::commandFinished, this, &SMM::processNextCommand);

        QTimer::singleShot(200, this, [this]() {
            CmdSendSPO2Sequencer();
            qDebug()<<"CmdSendSPO2Sequencer";
        });
    }

}
void SMM::setSendPeriodically(bool enable)
{
    sendPeriodically = enable;
    if (sendPeriodically)
        _periodicSendTimer.start();
    else
        _periodicSendTimer.stop();
}
void SMM::onPeriodicSend()
{
    if (!isCommandRunning) {
        isCommandRunning = true; // جلوگیری از اجرای هم‌زمان
        CmdSendSequencer();
    }
}

void SMM::getSimulatorECGData(RepEcgResult value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutEcgData(value);
}

void SMM::getSimulatorECGChosenData(RepEcgRawChosen value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutRawECGIIData(value);
}

void SMM::getSimulatorECGRowData(RepEcgRaw value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutRawECG(value);
}

void SMM::getSimulatorECGFlag(RepEcgFlag value)
{
    value.setIsWire10 (true);
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendEcgFlag(value);
}

void SMM::getSimulatorIBPData(RepIbp value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutIBP1Data(value);
}

void SMM::getSimulatorRESPData(RepRespResult value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutRESPData(value);
}

void SMM::getSimulatorRESPParamData(RepRespParamResult value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutRESPParamData(value);
}

void SMM::getSimulatorSPO2ParamData(RepRainbow value)
{
    paramSpo2.spo2 = value.spo2();
    paramSpo2.pr   = value.pr();
    paramSpo2.pi   = value.pi();
    paramSpo2.pvi  = value.pvi();
    myRainbow = value;

    processRainbowData(false);
}

void SMM::getSimulatorSPO2WaveData(RepSpO2Result value)
{
    value.setTimestamp (nextSpo2Timestamp(value.signalData ().size ()));
    Q_EMIT sendOutSpo2SignalData(value);
}


void SMM::getSimulatorTempData(RepTempResult value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutTempData (value);
}

void SMM::startRecordingRawRainbow()
{
    m_rawRainbowFile.setFileName("/root/demo_rainbowRawData_param.txt");
    if (m_rawRainbowFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        m_isRecordingRawRainbow = true;
        // اختیاری: پاک کردن محتوای قبلی
        m_rawRainbowFile.resize(0);
        qDebug() << "Raw rainbow file opened successfully";
    } else {
        qDebug() << "FAILED to open raw rainbow file:" << m_rawRainbowFile.errorString();
    }
}


void SMM::stopRecordingRawRainbow()
{
    if (m_isRecordingRawRainbow) {
        m_rawRainbowFile.close();
        m_isRecordingRawRainbow = false;
    }
}

void SMM::writeRawRainbow(const RepRainbow &data)
{
    if (!m_isRecordingRawRainbow) {
        //  qDebug() << "writeRawRainbow skipped, not recording";
        return;
    }    QTextStream out(&m_rawRainbowFile);
    out << data << "\n";   // از operator<< که داری استفاده کن


    //    qDebug() << "writeRawRainbow called, isRecording:"
    //             << RecorderCoordinator::instance()->isRecording();
    //    if (!m_isRecordingRawRainbow) {
    //            // شاید سیگنال شروع ضبط را از دست داده‌ایم؛ بررسی دوباره
    //            if (RecorderCoordinator::instance()->isRecording()) {
    //                startRecordingRawRainbow();  // فایل را باز کن
    //                qDebug() << "Attempting to open, isRecording:" ;
    //            }
    //            if (!m_isRecordingRawRainbow) {
    //                qDebug() << "writeRawRainbow skipped, not recording";
    //                return;
    //            }
    //        }

    //        QTextStream out(&m_rawRainbowFile);
    //        out << data << "\n";

}

void SMM::processRainbowData(bool emitWaveform)
{
    static int lastWaveformMode = -1;
    static int lastWaveform01 = -1;
    static int lastWaveform23 = -1;
    static int lastWaveform45 = -1;

    static bool lastBeatLevel = false;
    static qint64 lastBeatTimestamp = 0;

    const int waveformMode = myRainbow.waveformMode();
    const int waveform01 = myRainbow.waveform01();
    const int waveform23 = myRainbow.waveform23();
    const int waveform45 = myRainbow.waveform45();

    if (waveformMode != lastWaveformMode ||
        waveform01 != lastWaveform01 ||
        waveform23 != lastWaveform23 ||
        waveform45 != lastWaveform45)
    {
//        qInfo().noquote()
//            << "[MASIMO][WAVEFORM_CONFIG]"
//            << "mode=0x" +
//                   QString::number(waveformMode, 16)
//                       .rightJustified(2, '0')
//                       .toUpper()
//            << "waveform01=0x" +
//                   QString::number(waveform01, 16)
//                       .rightJustified(4, '0')
//                       .toUpper()
//            << "waveform23=0x" +
//                   QString::number(waveform23, 16)
//                       .rightJustified(4, '0')
//                       .toUpper()
//            << "waveform45=0x" +
//                   QString::number(waveform45, 16)
//                       .rightJustified(4, '0')
//                       .toUpper();

        lastWaveformMode = waveformMode;
        lastWaveform01 = waveform01;
        lastWaveform23 = waveform23;
        lastWaveform45 = waveform45;
    }

//    if (!_masimoWaveformConfigRequested &&
//        waveform01 == 0x1830 &&
//        (waveform23 == 0x4000 ||
//         waveform23 == 0x4006))
//    {
//        _masimoWaveformConfigRequested = true;

//        if (waveform23 != 0x4006)
//        {
//            enqueueMasimoCommand(
//                HOSTTOMASIMO_COMMAND_DIGITAL_WAWEFORM_CONFIGURATION,
//                std::array<quint8, 6>{{
//                    0x18,
//                    0x30,
//                    0x40,
//                    0x06,
//                    0x00,
//                    0x00
//                }});
//        }
//    }
    if (!_masimoWaveformConfigRequested &&
        waveform01 == 0x1830) {

        _masimoWaveformConfigRequested = true;

        if (waveform23 != 0x0000 ||
            waveform45 != 0x0000) {

            enqueueMasimoCommand(
                HOSTTOMASIMO_COMMAND_DIGITAL_WAWEFORM_CONFIGURATION,
                std::array<quint8, 6>{{
                    0x18, // RawIR, 8-bit, Continuous Autoscaled
                    0x30, // Normal Beep
                    0x00,
                    0x00,
                    0x00,
                    0x00
                }});
        }
    }

    Q_EMIT sendOutRAINBOWData(myRainbow);

    const QVector<quint8> signalData =
        myRainbow.signalData();

//    if (emitWaveform && signalData.size() >= 2)
//    {
//        bool beatRisingEdge = false;

//        if (signalData.size() >= 3)
//        {
//            const quint8 beatRaw =
//                signalData.at(2);

//            const bool beatLevel =
//                beatRaw != 0x00;

//            beatRisingEdge =
//                beatLevel && !lastBeatLevel;

//            if (beatRisingEdge)
//            {
//                const qint64 now =
//                    QDateTime::currentMSecsSinceEpoch();

//                const qint64 interval =
//                    lastBeatTimestamp > 0
//                        ? now - lastBeatTimestamp
//                        : 0;

//                QByteArray rawSignal;
//                rawSignal.reserve(signalData.size());

//                for (quint8 value : signalData)
//                {
//                    rawSignal.append(
//                        static_cast<char>(value));
//                }

//                qInfo().noquote()
//                    << "[MASIMO][BEAT_RISE]"
//                    << "value=0x" +
//                           QString::number(beatRaw, 16)
//                               .rightJustified(2, '0')
//                               .toUpper()
//                    << "intervalMs=" << interval
//                    << "signal=" +
//                           rawSignal.toHex(' ').toUpper();

//                lastBeatTimestamp = now;
//            }

//            lastBeatLevel = beatLevel;
//        }
//        else
//        {
//            lastBeatLevel = false;
//        }

//        Q_EMIT sendOutSpo2SignalData(
//            deCodeSpo2Signal(
//                signalData.at(0),
//                signalData.at(1),
//                beatRisingEdge));
//    }
//    else
//    {
//        lastBeatLevel = false;
//    }

    if (emitWaveform &&
        myRainbow.signalData().size() >= 2) {

        // WC0 = 0x18:
        // signalData[0] = 8-bit RawIR
        //
        // WC1 = 0x30:
        // signalData[1] = normal Beep
        const quint8 beepRaw =
            myRainbow.signalData().at(1);

        // According to the Masimo document:
        // negative = no tone
        // positive = generate tone
        // zero     = reserved
        const qint8 beepValue =
            static_cast<qint8>(beepRaw);

        const bool beatLevel =
            beepValue > 0;

        const bool beatRisingEdge =
            beatLevel && !lastBeatLevel;

        RepSpO2Result spo2Signal =
            deCodeSpo2Signal(
                myRainbow.signalData().at(0),
                myRainbow.signalData().at(1));

        spo2Signal.setBeat(beatRisingEdge);

        if (beatRisingEdge) {
            const qint64 now =
                QDateTime::currentMSecsSinceEpoch();

            const qint64 interval =
                lastBeatTimestamp > 0
                    ? now - lastBeatTimestamp
                    : 0;

            QByteArray rawSignal;
            rawSignal.reserve(
                myRainbow.signalData().size());

            for (quint8 value :
                 myRainbow.signalData()) {

                rawSignal.append(
                    static_cast<char>(value));
            }

//            qInfo().noquote()
//                << "[MASIMO][BEAT_RISE]"
//                << "beepRaw=0x" +
//                       QString::number(beepRaw, 16)
//                           .rightJustified(2, '0')
//                           .toUpper()
//                << "beepValue=" << beepValue
//                << "intervalMs=" << interval
//                << "signal=" +
//                       rawSignal.toHex(' ').toUpper()
//                << "pr=" << myRainbow.pr()
//                << "spo2=" << myRainbow.spo2();

            lastBeatTimestamp = now;
        }

        lastBeatLevel = beatLevel;

        Q_EMIT sendOutSpo2SignalData(spo2Signal);

    } else {
        lastBeatLevel = false;
    }




    myRainbow.setSpo2(
        masimoRound_10(
            paramSpo2.spo2,
            100,
            10,
            1));

    myRainbow.setPr(
        masimoRound_10(
            paramSpo2.pr,
            240,
            1,
            0));

    myRainbow.setPi(
        masimoRound_10(
            paramSpo2.pi,
            20,
            1000,
            3));

    myRainbow.setPvi(
        masimoRound_10(
            paramSpo2.pvi,
            100,
            10,
            1));

    RepSpO2ParamResult mySpo2Param;

    mySpo2Param.setSpo2(
        myRainbow.spo2());

    mySpo2Param.setPr(
        myRainbow.pr());

    mySpo2Param.setPi(
        myRainbow.pi());

    mySpo2Param.setPvi(
        myRainbow.pvi());

    mySpo2Param.setSensorType(
        myRainbow.sensorType());

    mySpo2Param.setSensorFailure(
        myRainbow.sensorFailure());

    Q_EMIT sendOutSpo2ParamData(
        mySpo2Param);
}

void SMM::enqueueMasimoCommand(
    quint8 command,
    const std::array<quint8, 6> &data)
{
    MasimoTxCommand item;
    item.command = command;
    item.data = data;

    _masimoCommandQueue.enqueue(item);
    startNextMasimoCommand();
}

void SMM::startNextMasimoCommand()
{
    if (_masimoCommandInProgress ||
        _masimoCommandQueue.isEmpty()) {
        return;
    }

    const MasimoTxCommand item =
        _masimoCommandQueue.dequeue();

    HostToMasimo_Command = item.command;
    HostToMasimo_Data = item.data;

    Code2_step = 0;
    HostToMasimo_CheckSum = 0;
    HostToSmmMasimo_CheckSum = 0;

    _masimoCommandInProgress = true;
    _spo2Changed = true;

    QByteArray dataLog;
    for (quint8 value : HostToMasimo_Data) {
        dataLog.append(static_cast<char>(value));
    }

//    qInfo().noquote()
//        << "[MASIMO][TX]"
//        << "command=0x" +
//               QString::number(
//                   HostToMasimo_Command, 16)
//                   .rightJustified(2, '0')
//                   .toUpper()
//        << "data=" +
//               dataLog.toHex(' ').toUpper();

    if (!_spo2Timer.isActive()) {
        _spo2Timer.start(50);
    }
}
