#include "cu.h"
#include "SettingsManager.h"
#include "enumeration/eibp.h"
#include "enumeration/eresp.h"
#include <QDebug>
#include <stdarg.h>




Cu::Cu() : RemoteConnection("127.0.0.1", 65212, 65213)
{
    generateVersion();

    //  RemoteConnection.initInSecure();
    RemoteConnection.initSecure();
    RemoteConnection.setRemoteObj(&srcIpcDB);
    RemoteConnection.setRemoteObj(&srcIpcAnalogBoard);
    RemoteConnection.setRemoteObj(&srcIpcUi);
    RemoteConnection.setRemoteObj(&srcIpcUiS);
    RemoteConnection.setRemoteObj(&srcIpcSigProc);
    RemoteConnection.setRemoteObj(&srcIpcAlarm);
    RemoteConnection.setRemoteObj(&srcIpcNetwork);
    RemoteConnection.setRemoteObj(&srcIpcRecorder);
    RemoteConnection.setRemoteObj(&srcIpcPrph);


    //    // DEMO
    //    auto* coord = RecorderCoordinator::instance();

    //    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_ch0, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
    //    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_ch0, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

    //    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_ch1, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
    //    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_ch1, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

    //    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_ch2, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
    //    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_ch2, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

    //    connect(coord, &RecorderCoordinator::recordingStarted,&respBuffer, &TimedChannelBuffer<RESP_DATA_TYPE>::startRecording);
    //    connect(coord, &RecorderCoordinator::recordingStopped,&respBuffer, &TimedChannelBuffer<RESP_DATA_TYPE>::stopAndSave);

    //    connect(coord, &RecorderCoordinator::recordingStarted,&ibpBuffer, &TimedChannelBuffer<RESP_DATA_TYPE>::startRecording);
    //    connect(coord, &RecorderCoordinator::recordingStopped,&ibpBuffer, &TimedChannelBuffer<RESP_DATA_TYPE>::stopAndSave);

    //    connect(coord, &RecorderCoordinator::recordingStarted,&spo2Buffer, &TimedChannelBuffer<SPO2_DATA_TYPE>::startRecording);
    //    connect(coord, &RecorderCoordinator::recordingStopped,&spo2Buffer, &TimedChannelBuffer<SPO2_DATA_TYPE>::stopAndSave);

    //    coord->setStartTime(QDateTime::currentDateTime().addSecs(30));
    //    coord->setEndTime(QDateTime::currentDateTime().addSecs(70));
    //    //coord->startMonitoring(); qDebug () << "javad's recording activated...";
    initialize();

}

void Cu::initConnections(void)
{
    /* receive from CU to CU. */
    connect(&RemoteConnection, &RemoteConnections::sendDeviceData, this, &Cu::handleDeviceData);

    /* receive from AnalogBoard to CU. */
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendDeviceSettingCu , this, &Cu::getDeviceData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendNibpRtcpDataCu , this, &Cu::getAnalogBoardNibpRtcpData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendNibpDataCu     , this, &Cu::getAnalogBoardNibpData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendNibpSettingCu  , this, &Cu::getAnalogBoardNibpSetting);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendEcgFlagCu      , this, &Cu::getAnalogBoardEcgFlag);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendRawEcgIIDataCu , this, &Cu::getAnalogBoardRawEcgIIData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendRawEcgDataCu   , this, &Cu::getAnalogBoardRawEcgData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendEcgDataCu      , this, &Cu::getAnalogBoardEcgData,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendRespDataCu     , this, &Cu::getAnalogBoardRespData,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendRespParamDataCu, this, &Cu::getAnalogBoardRespParamData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendRespFlagCu     , this, &Cu::getAnalogBoardRespFlag);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendTempDataCu     , this, &Cu::getAnalogBoardTempData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendIBP1DataCu     , this, &Cu::getAnalogBoardIBP1Data,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendIBP2DataCu     , this, &Cu::getAnalogBoardIBP2Data,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendIBP3DataCu     , this, &Cu::getAnalogBoardIBP3Data,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendIBP4DataCu     , this, &Cu::getAnalogBoardIBP4Data,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendCODataCu       , this, &Cu::getAnalogBoardCOData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendRainbowDataCu  , this, &Cu::getAnalogBoardRainbowData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendSpo2SignalDataCu, this, &Cu::getSigProcSpo2SignalData,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendSpO2ParamDataCu , this, &Cu::getSigProcSpO2ParamData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendGasDataCu      , this, &Cu::getAnalogBoardGasData,Qt::QueuedConnection);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendGasParamDataCu , this, &Cu::getAnalogBoardGasParamData);
    QObject::connect(&srcIpcAnalogBoard, &IpcAnalogBoards::sendBFADataCu      , this, &Cu::getAnalogBoardBFAData);

    /* receive from SignalProcessing to CU. */
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendDeviceSettingCu    , this, &Cu::getDeviceData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendNibpDataCu         , this, &Cu::getSigProcNibpData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendEcgParamDataCu     , this, &Cu::getSigProcEcgParamData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendRespDataCu         , this, &Cu::getSigProcRespData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendTempDataCu         , this, &Cu::getSigProcTempData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP1SignalDataCu   , this, &Cu::getSigProcIBP1SignalData,Qt::QueuedConnection);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP2SignalDataCu   , this, &Cu::getSigProcIBP2SignalData,Qt::QueuedConnection);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP3SignalDataCu   , this, &Cu::getSigProcIBP3SignalData,Qt::QueuedConnection);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP4SignalDataCu   , this, &Cu::getSigProcIBP4SignalData,Qt::QueuedConnection);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP1ParamDataCu   , this, &Cu::getSigProcIBP1ParamData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP2ParamDataCu   , this, &Cu::getSigProcIBP2ParamData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP3ParamDataCu   , this, &Cu::getSigProcIBP3ParamData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendIBP4ParamDataCu   , this, &Cu::getSigProcIBP4ParamData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendCODataCu           , this, &Cu::getSigProcCOData);
    //  QObject::connect(&srcIpcSigProc, &IpcSigProc::sendSpo2SignalDataCu   , this, &Cu::getSigProcSpo2SignalData);
    //  QObject::connect(&srcIpcSigProc, &IpcSigProc::sendSpO2ParamDataCu    , this, &Cu::getSigProcSpO2ParamData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendGasDataCu          , this, &Cu::getSigProcGasData,Qt::QueuedConnection);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendGasParamDataCu     , this, &Cu::getSigProcGasParamData);
    QObject::connect(&srcIpcSigProc, &IpcSigProc::sendBFADataCu          , this, &Cu::getSigProcBFAData);

    /* receive from Ui to CU. */
    QObject::connect(&srcIpcUi, &IpcUi::initializedCU,            this, &Cu::initialized);
    QObject::connect(&srcIpcUi, &IpcUi::sendDBComCu,              this, &Cu::getUIDBComData,Qt::DirectConnection);
    QObject::connect(&srcIpcUi, &IpcUi::sendNotifierCu,           this, &Cu::getUINotifierData,Qt::DirectConnection);
    QObject::connect(&srcIpcUi, &IpcUi::sendDeviceSettingCu,      this, &Cu::getDeviceData);
    QObject::connect(&srcIpcUi, &IpcUi::sendDeviceSettingCu,      this, &Cu::getDemo);
    QObject::connect(&srcIpcUi, &IpcUi::sendDeviceSettingCu,      this, &Cu::getStandby);
    QObject::connect(&srcIpcUi, &IpcUi::sendNetworkSettingCu,     this, &Cu::getUINetworkData);
    QObject::connect(&srcIpcUi, &IpcUi::sendPatientSettingCu,     this, &Cu::getUIPatientData);
    QObject::connect(&srcIpcUi, &IpcUi::sendNibpSettingCu,        this, &Cu::getUINibpSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendIbp1SettingCu,        this, &Cu::getUIIBP1Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendIbp2SettingCu,        this, &Cu::getUIIBP2Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendIbp3SettingCu,        this, &Cu::getUIIBP3Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendIbp4SettingCu,        this, &Cu::getUIIBP4Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendEcgSettingCu,         this, &Cu::getUIECGSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendSpo2SettingCu,        this, &Cu::getUISPO2Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendRespSettingCu,        this, &Cu::getUIRESPSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendTempSettingCu,        this, &Cu::getUITEMPSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendGasSettingCu,         this, &Cu::getUIGASSetting);
     QObject::connect(&srcIpcUi, &IpcUi::sendBfaSettingCu,        this, &Cu::getUIBFASetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmEcgSettingCu,    this, &Cu::getUIAlarmEcgSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmNibpSettingCu,   this, &Cu::getUIAlarmNibpSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmSpo2SettingCu,   this, &Cu::getUIAlarmSpo2Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmIBP1SettingCu,   this, &Cu::getUIAlarmIBP1Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmIBP2SettingCu,   this, &Cu::getUIAlarmIBP2Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmIBP3SettingCu,   this, &Cu::getUIAlarmIBP3Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmIBP4SettingCu,   this, &Cu::getUIAlarmIBP4Setting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmTempSettingCu,   this, &Cu::getUIAlarmTempSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmRespSettingCu,   this, &Cu::getUIAlarmRespSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmGasSettingCu,    this, &Cu::getUIAlarmGasSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmBfaSettingCu,    this, &Cu::getUIAlarmBfaSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendAlarmSettingCu,       this, &Cu::getUIAlarmSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendRecorderSettingCu,    this, &Cu::getUIRecorderSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendNIBPListSettingCu,    this, &Cu::getUINIBPListSetting);
    QObject::connect(&srcIpcUi, &IpcUi::sendLayoutCu,             this, &Cu::getUILayout);
    QObject::connect(&srcIpcUi, &IpcUi::sendVolumeCu,             this, &Cu::getUIVolume);
    QObject::connect(&srcIpcUi, &IpcUi::sendBrightnessCu,         this, &Cu::getUIBrightness);
    QObject::connect(&srcIpcUi, &IpcUi::sendFirewallCu,           this, &Cu::getUIFirewall);
    QObject::connect(&srcIpcUi, &IpcUi::sendWifiCu,               this, &Cu::getUIWifi);

    /* receive from Alarm to CU. */
    QObject::connect(&srcIpcAlarm, &IpcAlarm::sendDeviceSettingCu,this, &Cu::getDeviceData);
    QObject::connect(&srcIpcAlarm, &IpcAlarm::sendAlarmDataCu,    this, &Cu::getAlarmData);
    QObject::connect(&srcIpcAlarm, &IpcAlarm::sendAlarmSignalsDataCu,    this, &Cu::getAlarmSignalData);

    /* receive from DB to CU. */
    QObject::connect(&srcIpcDB, &IpcDB::sendDBComCu,             this, &Cu::getDBDBCom     ,Qt::DirectConnection );
    QObject::connect(&srcIpcDB, &IpcDB::sendDeviceSettingCu,     this, &Cu::getDBDeviceSetting  ,Qt::DirectConnection );
    QObject::connect(&srcIpcDB, &IpcDB::sendPatientSettingCu,    this, &Cu::getDBPatientSetting ,Qt::DirectConnection );
    QObject::connect(&srcIpcDB, &IpcDB::sendPatientListCu,       this, &Cu::getDBPatientList ,Qt::DirectConnection );




    /* receive from Network to CU. */
    QObject::connect(&srcIpcNetwork, &ipcDTSMN::sendDeviceSettingCu,  this, &Cu::getDeviceData);
    QObject::connect(&srcIpcNetwork, &ipcDTSMN::sendNetworkDataCu,    this, &Cu::getNetworkData);
    QObject::connect(&srcIpcNetwork, &ipcDTSMN::sendRemoteCommandCu,  this, &Cu::getNetworkRemoteCommand);

    /* receive from Prph to CU. */
    QObject::connect(&srcIpcPrph, &IpcPrph::sendDeviceSettingCu, this, &Cu::getDeviceData);
    QObject::connect(&srcIpcPrph, &IpcPrph::sendPrphCu,          this, &Cu::getPrph);

    /* receive from Recorder to CU. */
    QObject::connect(&srcIpcRecorder, &IpcRecorder::sendDeviceSettingCu    , this, &Cu::getDeviceData);
    QObject::connect(&srcIpcRecorder, &IpcRecorder::sendRecorderSettingCu    , this, &Cu::getRECSetting);
    QObject::connect(&srcIpcRecorder, &IpcRecorder::sendNIBPListSettingCu    , this, &Cu::getNIBPLSetting);

}
void Cu::handleDeviceData(QStringList clients)
{
    RepStatusService value = srcIpcUi.StatusService();
    QMap<QString, QString> clientMap = value.serviceIDs(); // دریافت مقادیر قبلی

    // حذف کلاینت‌هایی که دیگر در `clients` نیستند
    for (auto it = clientMap.begin(); it != clientMap.end();)
    {
        if (!clients.contains(it.key()))
        {
            it = clientMap.erase(it); // حذف کلاینت قطع‌شده
        }
        else
        {
            ++it;
        }
    }

    // اضافه کردن کلاینت‌های جدید
    for (const QString &client : clients)
    {
        if (!clientMap.contains(client))
        {
            clientMap[client] = QDateTime::currentDateTime().toString(); // مقدار جدید
        }
    }

    qDebug() << "📢 Updated Services " << clientMap;

    value.setServiceIDs(clientMap);
    value.setTimestamp(QDateTime::currentMSecsSinceEpoch());

    srcIpcUi.setStatusService(value);

}

void Cu::getDeviceData(RepDeviceSetting value)
{
    auto updateMap = [](QMap<QString, QString>& target, const QMap<QString, QString>& source) {
            for (auto it = source.begin(); it != source.end(); ++it) {
                if (!it.value().isEmpty ()) {
                    target[it.key()] = it.value();
                }
            }
        };

        bool changed = false;

        QMap<QString, QString> infoAlarm = _RepDeviceSetting.infoAlarm();
        QMap<QString, QString> infoAlarmOld = infoAlarm;
        updateMap(infoAlarm, value.infoAlarm());
        if (infoAlarm != infoAlarmOld) { _RepDeviceSetting.setInfoAlarm(infoAlarm); changed = true; }

        QMap<QString, QString> infoAnalogBoards = _RepDeviceSetting.infoAnalogBoards();
        QMap<QString, QString> infoAnalogBoardsOld = infoAnalogBoards;
        updateMap(infoAnalogBoards, value.infoAnalogBoards());
        if (infoAnalogBoards != infoAnalogBoardsOld) { _RepDeviceSetting.setInfoAnalogBoards(infoAnalogBoards); changed = true; }

        QMap<QString, QString> infoNetwork = _RepDeviceSetting.infoNetwork();
        QMap<QString, QString> infoNetworkOld = infoNetwork;
        updateMap(infoNetwork, value.infoNetwork());
        if (infoNetwork != infoNetworkOld) { _RepDeviceSetting.setInfoNetwork(infoNetwork); changed = true; }

        QMap<QString, QString> infoDB = _RepDeviceSetting.infoDB();
        QMap<QString, QString> infoDBOld = infoDB;
        updateMap(infoDB, value.infoDB());
        if (infoDB != infoDBOld) { _RepDeviceSetting.setInfoDB(infoDB); changed = true; }

        QMap<QString, QString> infoSignalProc = _RepDeviceSetting.infoSignalProc();
        QMap<QString, QString> infoSignalProcOld = infoSignalProc;
        updateMap(infoSignalProc, value.infoSignalProc());
        if (infoSignalProc != infoSignalProcOld) { _RepDeviceSetting.setInfoSignalProc(infoSignalProc); changed = true; }

        QMap<QString, QString> infoUI = _RepDeviceSetting.infoUI();
        QMap<QString, QString> infoUIOld = infoUI;
        updateMap(infoUI, value.infoUI());
        if (infoUI != infoUIOld) { _RepDeviceSetting.setInfoUI(infoUI); changed = true; }

        QMap<QString, QString> infoRec = _RepDeviceSetting.infoRec();
        QMap<QString, QString> infoRecOld = infoRec;
        updateMap(infoRec, value.infoRec());
        if (infoRec != infoRecOld) { _RepDeviceSetting.setInfoRec(infoRec); changed = true; }

        QMap<QString, QString> info = _RepDeviceSetting.info();
        QMap<QString, QString> infoOld = info;
        updateMap(info, value.info());
        if (info != infoOld) { _RepDeviceSetting.setInfo(info); changed = true; }

        // فقط اگه واقعاً چیزی تغییر کرد، broadcast کن
        if (!changed)
            return;

        srcIpcAnalogBoard.setDeviceSetting(_RepDeviceSetting);
        srcIpcSigProc.setDeviceSetting(_RepDeviceSetting);
        srcIpcDB.setDeviceSetting(_RepDeviceSetting);
        srcIpcUi.setDeviceSetting(_RepDeviceSetting);
        srcIpcAlarm.setDeviceSetting(_RepDeviceSetting);
        srcIpcNetwork.setDeviceSetting(_RepDeviceSetting);
        srcIpcRecorder.setDeviceSetting(_RepDeviceSetting);
}

void Cu::getDemo(RepDeviceSetting value)
{
    _RepDeviceSetting.setDemo (value.demo ());

    srcIpcAnalogBoard.setDeviceSetting(_RepDeviceSetting);
    srcIpcSigProc.setDeviceSetting(_RepDeviceSetting);
    srcIpcAlarm.setDeviceSetting(_RepDeviceSetting);
}

// Standby (UI quick key): all services except UI pause until Resume Monitor
// SigProc: no processing, DB: no storing, Alarm: no alarms, Recorder: no recording
void Cu::getStandby(RepDeviceSetting value)
{
    if (_RepDeviceSetting.standby() == value.standby())
        return;

    _RepDeviceSetting.setStandby(value.standby());
    qInfo() << (value.standby() ? "Standby" : "Resume monitor");

    srcIpcSigProc.setDeviceSetting(_RepDeviceSetting);
    srcIpcDB.setDeviceSetting(_RepDeviceSetting);
    srcIpcAlarm.setDeviceSetting(_RepDeviceSetting);
    srcIpcRecorder.setDeviceSetting(_RepDeviceSetting);
}

QString Cu::generateVersion()
{
    QString version =  QString("📢 Version %1.%2.%3 (Build %4)")
            .arg(APP_MAJOR)
            .arg(APP_MINOR)
            .arg(APP_BUILD)
            .arg(BUILD_TIME);

    qDebug() << version;
    return version;
}

void Cu::writetoFileEcg(const QVector<QVector<quint8> > &data)
{
    //    QFile file("/root/ecgDemo.txt");
    //    // Trying to open in WriteOnly and Text mode
    //    if(!file.open(QFile::WriteOnly |
    //                  QFile::Text))
    //    {
    //        qDebug()<<"Could not open file for writing";
    //        return;
    //    }else {
    //        qDebug()<<"writetoFile";
    //    }

    //    // To write text, we use operator<<(),
    //    // which is overloaded to take
    //    // a QTextStream on the left
    //    // and data types (including QString) on the right

    //    QTextStream out(&file);
    //    for(int i=0;i<data.size ();++i)
    //        out << &data[i]<<"\n";
    //    file.flush();
    //    file.close();



    if (data.isEmpty())
        return;

    for (int ch = 0; ch < data.size(); ++ch) {
        QString fileName = QString("/root/ecgDemo_channel%1.txt").arg(ch);
        QFile file(fileName);

        if (!file.open(QFile::WriteOnly | QFile::Text)) {
            qDebug() << "Could not open file" << fileName << "for writing";
            continue;
        }

        QTextStream out(&file);
        const QVector<quint8> &channelData = data[ch];
        for (quint8 sample : channelData) {
            out << sample << "\n";
        }

        file.close();
    }
}

void Cu::writetoFileResp(const QVector<quint8> &data)
{
    QFile file("/root/respDemo.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                  QFile::Text))
    {
        qDebug()<<"Could not open file for writing";
        return;
    }else {
        qDebug()<<"writetoFile";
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
}

void Cu::writetoFileSpo2(const QVector<quint8> &data)
{
    QFile file("/root/Spo2Demo.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                  QFile::Text))
    {
        qDebug()<<"Could not open file for writing";
        return;
    }else {
        qDebug()<<"writetoFile";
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
}

void Cu::writetoFileIbp(const QVector<quint16> &data)
{
    QFile file("/root/ibpDemo.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                  QFile::Text))
    {
        qDebug()<<"Could not open file for writing";
        return;
    }else {
        qDebug()<<"writetoFile";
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
}
void Cu::initialize()
{

    SettingsManager* sm = SettingsManager::instance();

    // --- Patient ---
    RepPatientSetting patientSetting;
    // The keys are the ones the UI saves (Patient.qml : "patient/..."). With other keys the backend always started
    // with the default bed 1, and the UI then "corrected" it to the saved bed : the TCP port and the IP follow the
    // bed number, so every start changed the port/IP twice and the Central link was connected, dropped, connected.
    patientSetting.setFirstName (sm->getValue("patient/firstName",  "",    QSETTING_TYPE_STRING, "Patient").toString());
    patientSetting.setLastName  (sm->getValue("patient/lastName",   "",    QSETTING_TYPE_STRING, "Patient").toString());
    patientSetting.setPatientNo (sm->getValue("patient/patientId",  "",    QSETTING_TYPE_STRING, "Patient").toString());
    patientSetting.setBedNo     (sm->getValue("patient/bedNo",      1,     QSETTING_TYPE_INT,    "Patient").toInt());
    patientSetting.setCategory  (sm->getValue("patient/category",   0,     QSETTING_TYPE_INT,    "Patient").toInt());
    patientSetting.setGender    (sm->getValue("patient/gender",     0,     QSETTING_TYPE_INT,    "Patient").toInt());
    patientSetting.setWeight    (sm->getValue("patient/weight",     0,     QSETTING_TYPE_INT,    "Patient").toInt());
    patientSetting.setHeight    (sm->getValue("patient/height",     0,     QSETTING_TYPE_INT,    "Patient").toInt());


    // --- ECG ---
    RepEcgSetting ecgSetting;
    RepAlarmEcgSetting ecgAlarmSetting;
    ecgSetting.setIsModuleActive   (sm->getValue("ecg/isModuleActive",true, QSETTING_TYPE_BOOL,"Ecg").toBool());
    ecgSetting.setLead         (sm->getValue("ecg/lead",        ECG_LEAD_II,      QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setGain         (sm->getValue("ecg/gain",        ECG_GAIN_1,       QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setSweep        (sm->getValue("ecg/sweep",       ECG_SWEEP_25,     QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setSource       (sm->getValue("ecg/source",      ECG_SOURCE_AUTO,  QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setFilter       (sm->getValue("ecg/filter",      ECG_FILTER_NORMAL,QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setWire         (sm->getValue("ecg/wire",        ECG_WIRE_3,       QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setPaceDetect   (sm->getValue("ecg/paceDetect",  false,            QSETTING_TYPE_BOOL,   "Ecg").toBool());
    ecgSetting.setNoiseDetect  (sm->getValue("ecg/noiseDetect", false,            QSETTING_TYPE_BOOL,   "Ecg").toBool());
    ecgSetting.setSmartLead    (sm->getValue("ecg/smartLead",   false,            QSETTING_TYPE_BOOL,   "Ecg").toBool());
    ecgSetting.setAnalysisMode (sm->getValue("ecg/analysisMode",ECG_ANALYSIS_MDOE_SINGLE_LEAD,       QSETTING_TYPE_INT,    "Ecg").toInt());
    //SD
    ecgSetting.setIsoShift     (sm->getValue("ecg/st/isoShift", -80,              QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setStAnalyze    (sm->getValue("ecg/st/stAnalyze",false,            QSETTING_TYPE_BOOL,   "Ecg").toBool());
    ecgSetting.setJShift       (sm->getValue("ecg/st/jShift",   50,               QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setStOffset     (sm->getValue("ecg/st/stOffset", ECG_ST_POINT_J_60,QSETTING_TYPE_INT,    "Ecg").toInt());
    ecgSetting.setStAdjust     (sm->getValue("ecg/st/stAdjust", false,            QSETTING_TYPE_BOOL,   "Ecg").toBool());
    //ArrThreshold
    ecgAlarmSetting.setAsystoleDelay   (sm->getValue("ecg/arrthreshold/asystoleDelay",   6,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setMultiformWindow (sm->getValue("ecg/arrthreshold/multiformWindow",15,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setPvcPerMinCount  (sm->getValue("ecg/arrthreshold/pvcPerMinCount", 10,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setPausePerMinCount(sm->getValue("ecg/arrthreshold/pausePerMinCount",8,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setPauseThreshold  (sm->getValue("ecg/arrthreshold/pauseThreshold",2.0,QSETTING_TYPE_FLOAT,"Ecg").toFloat ());
    ecgAlarmSetting.setAFibIrrEndTime  (sm->getValue("ecg/arrthreshold/aFibIrrEndTime",  0,QSETTING_TYPE_INT,"Ecg").toInt());

    ecgAlarmSetting.setExtremeBradyRate(sm->getValue("ecg/alarm/extremeBradyRate",35, QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setBradyRate       (sm->getValue("ecg/alarm/bradyRate",       50, QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setTachyRate       (sm->getValue("ecg/alarm/tachyRate",       120,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setExtremeTachyRate(sm->getValue("ecg/alarm/extremeTachyRate",160,QSETTING_TYPE_INT,"Ecg").toInt());

    ecgAlarmSetting.setVBradyPvcs(sm->getValue("ecg/arrhythmia/arrhythmia/vBradyPvcs",  5,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setVBradyRate(sm->getValue("ecg/arrhythmia/arrhythmia/vBradyRate", 40,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setVTachPvcs (sm->getValue("ecg/arrhythmia/arrhythmia/vTachPvcs",   6,QSETTING_TYPE_INT,"Ecg").toInt());
    ecgAlarmSetting.setVTachRate (sm->getValue("ecg/arrhythmia/arrhythmia/vTachRate", 130,QSETTING_TYPE_INT,"Ecg").toInt());
    //Alarm
    //enabled
    QMap<int, bool> enableValue = ecgAlarmSetting.enable();
    enableValue[ALARM_ECG_ITEM_SETTING_HR_PR] = sm->getValue("ecg/alarm/enabled_hr_pr",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY] = sm->getValue("ecg/alarm/enabled_extreme_tachy",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY] = sm->getValue("ecg/alarm/enabled_extreme_brady",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();

    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE] = sm->getValue("ecg/arralarm/systole_enabled",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH] = sm->getValue("ecg/arralarm/vfib_vtach_enabled",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH] = sm->getValue("ecg/arralarm/vtach_enabled",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY] = sm->getValue("ecg/arralarm/vent_brady_enabled",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    //enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY] = sm->getValue("",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    //enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY] = sm->getValue("",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT] = sm->getValue("ecg/arralarm/ront_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs] = sm->getValue("ecg/arralarm/run_pvcs_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet] = sm->getValue("ecg/arralarm/couplet_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC] = sm->getValue("ecg/arralarm/multiform_pvc_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC] = sm->getValue("ecg/arralarm/pvc_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy] = sm->getValue("ecg/arralarm/bigeminy_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy] = sm->getValue("ecg/arralarm/trigeminy_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy] = sm->getValue("ecg/arralarm/tachy_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady] = sm->getValue("ecg/arralarm/brady_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture] = sm->getValue("ecg/arralarm/pacer_not_capture_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing] = sm->getValue("ecg/arralarm/pacer_not_pacing_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat] = sm->getValue("ecg/arralarm/missed_beat_enabled",true,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach] = sm->getValue("ecg/arralarm/nonsusVtach_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm] = sm->getValue("ecg/arralarm/ventRhythm_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause] = sm->getValue("ecg/arralarm/pause_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm] = sm->getValue("ecg/arralarm/irrRhythm_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib] = sm->getValue("ecg/arralarm/afib_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin] = sm->getValue("ecg/arralarm/pvcsPerMin_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();
    enableValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin] = sm->getValue("ecg/arralarm/pausesPerMin_enabled",false,QSETTING_TYPE_BOOL,"Ecg").toBool ();

    ecgAlarmSetting.setEnable (enableValue);

    //Level
    QMap<int, int> levelValue = ecgAlarmSetting.level();
    levelValue[ALARM_ECG_ITEM_SETTING_HR_PR] = sm->getValue("ecg/alarm/level_hr_pr",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY] = sm->getValue("ecg/alarm/level_extreme_tachy",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY] = sm->getValue("ecg/alarm/level_extreme_brady",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();

    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE] = sm->getValue("ecg/arralarm/systole_level",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH] = sm->getValue("ecg/arralarm/vfib_vtach_level",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH] = sm->getValue("ecg/arralarm/vtach_level",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY] = sm->getValue("ecg/arralarm/vent_brady_level",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT] = sm->getValue("ecg/arralarm/ront_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    //levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY] = sm->getValue("ecg/alarm/level_extreme_tachy",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();
    //levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY] = sm->getValue("ecg/alarm/level_extreme_brady",ALARM_LEVEL_1,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs] = sm->getValue("ecg/arralarm/run_pvcs_level",ALARM_LEVEL_3,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet] = sm->getValue("ecg/arralarm/couplet_level",ALARM_LEVEL_4,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC] = sm->getValue("ecg/arralarm/multiform_pvc_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC] = sm->getValue("ecg/arralarm/pvc_level",ALARM_LEVEL_4,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy] = sm->getValue("ecg/arralarm/bigeminy_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy] = sm->getValue("ecg/arralarm/trigeminy_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy] = sm->getValue("ecg/arralarm/tachy_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady] = sm->getValue("ecg/arralarm/brady_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture] = sm->getValue("ecg/arralarm/pacer_not_capture_level",ALARM_LEVEL_4,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing] = sm->getValue("ecg/arralarm/pacer_not_pacing_level",ALARM_LEVEL_4,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat] = sm->getValue("ecg/arralarm/missed_beat_level",ALARM_LEVEL_4,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach] = sm->getValue("ecg/arralarm/nonsusVtach_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm] = sm->getValue("ecg/arralarm/ventRhythm_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause] = sm->getValue("ecg/arralarm/pause_level",ALARM_LEVEL_3,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm] = sm->getValue("ecg/arralarm/irrRhythm_level",ALARM_LEVEL_4,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib] = sm->getValue("ecg/arralarm/afib_level",ALARM_LEVEL_4,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin] = sm->getValue("ecg/arralarm/pvcsPerMin_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();
    levelValue[ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin] = sm->getValue("ecg/arralarm/pausesPerMin_level",ALARM_LEVEL_2,QSETTING_TYPE_INT,"Ecg").toInt ();

    ecgAlarmSetting.setLevel (levelValue);



    // --- NIBP ---
    RepNibpSetting nibpSetting;
    nibpSetting.setIsModuleActive   (sm->getValue("nibp/isModuleActive",true, QSETTING_TYPE_BOOL,"Nibp").toBool());
    nibpSetting.setUnit             (sm->getValue("nibp/unit",             0, QSETTING_TYPE_INT, "Nibp").toInt());
    nibpSetting.setInitialPressure  (sm->getValue("nibp/initialPressure",  NIBP_INITIALPRESSURE_ADULT_140, QSETTING_TYPE_INT, "Nibp").toInt());
    nibpSetting.setInterval         (sm->getValue("nibp/interval",         0, QSETTING_TYPE_INT, "Nibp").toInt());
    nibpSetting.setStartMode        (sm->getValue("nibp/startMode",        0, QSETTING_TYPE_INT, "Nibp").toInt());
    nibpSetting.setShowPr           (sm->getValue("nibp/showPr",       false, QSETTING_TYPE_BOOL,"Nibp").toBool());
    nibpSetting.setIntervalAutoTime (sm->getValue("nibp/intervalAutoTime",NIBP_INTERVAL_AUTO_TIME_5_MIN,QSETTING_TYPE_INT,"Nibp").toInt());
    nibpSetting.setTimeout          (sm->getValue("maintenance/other/nibpTimeout",NIBP_INTERVAL_AUTO_TIME_5_MIN,QSETTING_TYPE_INT,"Maintenance").toInt());

    // --- SpO2 ---
    RepSpo2Setting spo2Setting;
    spo2Setting.setIsModuleActive   (sm->getValue("spo2/isModuleActive",true, QSETTING_TYPE_BOOL,"Spo2").toBool());
    spo2Setting.setAverageTime   (sm->getValue("spo2/averageTime",   SPO2_AVERAGETIME_2_4, QSETTING_TYPE_INT,       "Spo2").toInt());
    spo2Setting.setPlethSweep    (sm->getValue("spo2/plethSweep",    SPO2_SWEEP_25, QSETTING_TYPE_INT,              "Spo2").toInt());
    spo2Setting.setSensivityMode (sm->getValue("spo2/sensivityMode", SPO2_SENSIVITYMODE_MAXIMUM, QSETTING_TYPE_INT, "Spo2").toInt());
    spo2Setting.setFastMode      (sm->getValue("spo2/fastMode",      SPO2_ALGORITHM_FAST_ON, QSETTING_TYPE_INT,     "Spo2").toInt());


    // --- RESP ---
    RepRespSetting respSetting;
    respSetting.setIsModuleActive   (sm->getValue("resp/isModuleActive",true, QSETTING_TYPE_BOOL,"Resp").toBool());
    respSetting.setGain  (sm->getValue("resp/gain",  RESP_GAIN_1, QSETTING_TYPE_INT, "Resp").toInt());
    respSetting.setLead  (sm->getValue("resp/lead",  RESP_LEAD_RA_LA, QSETTING_TYPE_INT, "Resp").toInt());
    respSetting.setSweep (sm->getValue("resp/sweep", RESP_SWEEP_6, QSETTING_TYPE_INT, "Resp").toInt());

    // --- TEMP ---
    RepTempSetting tempSetting;
    tempSetting.setIsModuleActive   (sm->getValue("temp/isModuleActive",true, QSETTING_TYPE_BOOL,"Temp").toBool());
    tempSetting.setUnit    (sm->getValue("temp/unit",    TEMP_UNIT_C, QSETTING_TYPE_INT, "Temp").toInt());
    tempSetting.setT1Label (sm->getValue("temp/t1Label", TEMP_T1_LABEL_T1, QSETTING_TYPE_INT, "Temp").toInt());
    tempSetting.setT2Label (sm->getValue("temp/t2Label", TEMP_T2_LABEL_T2, QSETTING_TYPE_INT, "Temp").toInt());

    // --- IBP1 ---
    RepIbpSetting ibpSetting1;
    ibpSetting1.setIsModuleActive   (sm->getValue("ibp1/isModuleActive",true, QSETTING_TYPE_BOOL,"IBP").toBool());
    ibpSetting1.setLabel               (sm->getValue("ibp1/label",               IBP_LABEL_IBP, QSETTING_TYPE_INT,  "IBP").toInt());
    ibpSetting1.setFilter              (sm->getValue("ibp1/filter",              IBP_FILTER_22, QSETTING_TYPE_INT,  "IBP").toInt());
    ibpSetting1.setSweep               (sm->getValue("ibp1/sweep",               IBP_SWEEP_12_5,QSETTING_TYPE_INT,  "IBP").toInt());
    ibpSetting1.setUnit(qBound(int(IBP_UNIT_mmHg), sm->getValue("ibp1/unit", IBP_UNIT_mmHg, QSETTING_TYPE_INT, "IBP").toInt(), int(IBP_UNIT_cmH2O)));
    ibpSetting1.setHighScale           (sm->getValue("ibp1/highScale",           200,           QSETTING_TYPE_INT,  "IBP").toInt());    // mmHg (default of the IBP label : 200)
    ibpSetting1.setLowScale            (sm->getValue("ibp1/lowScale",            -20,           QSETTING_TYPE_INT,  "IBP").toInt());    // mmHg
    ibpSetting1.setGrid                (sm->getValue("ibp1/grid",                false,         QSETTING_TYPE_BOOL, "IBP").toBool());
    ibpSetting1.setAlwaysAutoScale     (sm->getValue("ibp1/alwaysAutoScale",     false,         QSETTING_TYPE_BOOL, "IBP").toBool());
    ibpSetting1.setArtCathDisconnectALM(sm->getValue("ibp1/artCathDisconnectALM",false,         QSETTING_TYPE_BOOL, "IBP").toBool());
    ibpSetting1.setPpvMeasurement      (sm->getValue("ibp1/ppvMeasurement",      false,         QSETTING_TYPE_BOOL, "IBP").toBool());

    // --- IBP2 ---
    RepIbpSetting ibpSetting2;
    ibpSetting2.setIsModuleActive   (sm->getValue("ibp2/isModuleActive",true, QSETTING_TYPE_BOOL,"IBP").toBool());
    ibpSetting2.setLabel               (sm->getValue("ibp2/label",               IBP_LABEL_IBP, QSETTING_TYPE_INT,  "IBP").toInt());
    ibpSetting2.setFilter              (sm->getValue("ibp2/filter",              IBP_FILTER_22, QSETTING_TYPE_INT,  "IBP").toInt());
    ibpSetting2.setSweep               (sm->getValue("ibp2/sweep",               IBP_SWEEP_12_5,QSETTING_TYPE_INT,  "IBP").toInt());
    ibpSetting2.setUnit(qBound(int(IBP_UNIT_mmHg), sm->getValue("ibp2/unit", IBP_UNIT_mmHg, QSETTING_TYPE_INT, "IBP").toInt(), int(IBP_UNIT_cmH2O)));
    ibpSetting2.setHighScale           (sm->getValue("ibp2/highScale",           200,           QSETTING_TYPE_INT,  "IBP").toInt());    // mmHg (default of the IBP label : 200)
    ibpSetting2.setLowScale            (sm->getValue("ibp2/lowScale",            -20,           QSETTING_TYPE_INT,  "IBP").toInt());    // mmHg
    ibpSetting2.setGrid                (sm->getValue("ibp2/grid",                false,         QSETTING_TYPE_BOOL, "IBP").toBool());
    ibpSetting2.setAlwaysAutoScale     (sm->getValue("ibp2/alwaysAutoScale",     false,         QSETTING_TYPE_BOOL, "IBP").toBool());
    ibpSetting2.setArtCathDisconnectALM(sm->getValue("ibp2/artCathDisconnectALM",false,         QSETTING_TYPE_BOOL, "IBP").toBool());
    ibpSetting2.setPpvMeasurement      (sm->getValue("ibp2/ppvMeasurement",      false,         QSETTING_TYPE_BOOL, "IBP").toBool());

    // --- GAS ---
    RepGasSetting gasSetting;
    gasSetting.setIsModuleActive   (sm->getValue("gas/isModuleActive",false, QSETTING_TYPE_BOOL,"GAS").toBool());
    // same key and default as the UI (GAS_CO2_UNIT_V = 0), so the other processes do not start with a wrong unit
    gasSetting.setCo2Unit          (sm->getValue("gas/co2Unit",0, QSETTING_TYPE_INT,"GAS").toInt());

    // --- Bfa ---
    RepBfaSetting bfaSetting;
    bfaSetting.setIsModuleActive   (sm->getValue("bfa/isModuleActive",false, QSETTING_TYPE_BOOL,"BFA").toBool());


    // -- Network ---
    RepNetworkSetting networkSetting;
    networkSetting.setPortUDP (sm->getValue("Network/portUDP",40,QSETTING_TYPE_INT,"NETWORK").toInt());

    networkSetting.setPortTCP (sm->getValue("Network/portTCP",51,QSETTING_TYPE_INT,"NETWORK").toInt());
    networkSetting.setIp (sm->getValue("Network/ip","192.168.1.102",QSETTING_TYPE_STRING,"NETWORK").toString());
    networkSetting.setIpCentral (sm->getValue("Network/ipCentral","192.168.1.200",QSETTING_TYPE_STRING,"NETWORK").toString());
   // networkSetting. (sm->getValue("Network/vendor","Central",QSETTING_TYPE_STRING,"NETWORK").toString());
    networkSetting.setIpMethod (sm->getValue("Network/ipMethod","static",QSETTING_TYPE_STRING,"NETWORK").toString() == "dhcp" ? 1 : 0);
    // the Central connection is always on (there is no switch any more)
    networkSetting.setIsCentral (true);



    // ---Alarm ---
    RepAlarmSetting alarmSetting;
    alarmSetting.setAlarmPause (true);
    alarmSetting.setAcknowledge (false);
    alarmSetting.setReminderStatus (REMINDER_STATE_REALARM);
    alarmSetting.setReminderInterval (REMINDER_INTERVAL_2MIN);
    alarmSetting.setPauseState (PAUSE_STATE_AUDIO);
    alarmSetting.setPauseInterval (PAUSE_INTERVAL_2MIN);

    // --- Layout ---
    RepLayout layout;
    layout.setSignalStart (1);
    layout.setSignalStop (0);
    layout.setSignalReset (0);
    layout.setSignalFreeze (0);
    layout.setChartWidth   (sm->getValue("chartWidth",    1409, QSETTING_TYPE_FLOAT, "Layout").toFloat ());
    layout.setCellWidth    (sm->getValue("cellWidth",     1409, QSETTING_TYPE_FLOAT, "Layout").toFloat());
    layout.setChartHeight  (sm->getValue("chartHeight",   994, QSETTING_TYPE_FLOAT, "Layout").toFloat());
    layout.setCurrentPage  (sm->getValue("currentPage",   0,   QSETTING_TYPE_INT, "Layout").toInt());
    layout.setCountSignal  (sm->getValue("countSignal",   4,   QSETTING_TYPE_INT, "Layout").toInt());
    layout.setBoxHeightSpo2(sm->getValue("boxHeightSpo2", 213, QSETTING_TYPE_FLOAT, "Layout").toFloat());
    layout.setBoxHeightResp(sm->getValue("boxHeightResp", 203, QSETTING_TYPE_FLOAT, "Layout").toFloat());
    layout.setBoxHeightGas (sm->getValue("boxHeightGas",  0, QSETTING_TYPE_FLOAT, "Layout").toFloat());
    layout.setBoxHeightIBP1(sm->getValue("boxHeightIBP1", 242, QSETTING_TYPE_FLOAT, "Layout").toFloat());
    layout.setBoxHeightIBP2(sm->getValue("boxHeightIBP2", 0, QSETTING_TYPE_FLOAT, "Layout").toFloat());





    const qint64 startupTimestamp = QDateTime::currentMSecsSinceEpoch();

    patientSetting.setTimestamp(startupTimestamp);
    ecgSetting.setTimestamp(startupTimestamp);
    ecgAlarmSetting.setTimestamp(startupTimestamp);
    nibpSetting.setTimestamp(startupTimestamp);
    spo2Setting.setTimestamp(startupTimestamp);
    respSetting.setTimestamp(startupTimestamp);
    tempSetting.setTimestamp(startupTimestamp);
    ibpSetting1.setTimestamp(startupTimestamp);
    ibpSetting2.setTimestamp(startupTimestamp);
    gasSetting.setTimestamp(startupTimestamp);
    bfaSetting.setTimestamp(startupTimestamp);
    networkSetting.setTimestamp(startupTimestamp);
    alarmSetting.setTimestamp(startupTimestamp);



    // --- Broadcast to all subsystems ---
    //AnalogBoard
    srcIpcAnalogBoard.setPatientSetting (patientSetting);
    srcIpcAnalogBoard.setEcgSetting     (ecgSetting);
    srcIpcAnalogBoard.setNibpSetting    (nibpSetting);
    srcIpcAnalogBoard.setRespSetting    (respSetting);
    srcIpcAnalogBoard.setSpo2Setting    (spo2Setting);
    srcIpcAnalogBoard.setGasSetting     (gasSetting);
    srcIpcAnalogBoard.setInitialized    (true);
    //UiS
    srcIpcUiS.setEcgSetting (ecgSetting);
    srcIpcUiS.setSpo2Setting (spo2Setting);
    srcIpcUiS.setRespSetting (respSetting);
    srcIpcUiS.setIbp1Setting (ibpSetting1);
    srcIpcUiS.setIbp2Setting (ibpSetting2);
    srcIpcUiS.setGasSetting  (gasSetting);
  //  srcIpcUiS.setIbp3Setting (ibpSetting1);
   // srcIpcUiS.setIbp4Setting (ibpSetting1);
    srcIpcUiS.setInitialized (true);
    srcIpcUiS.setLayout (layout);
    //SigProc
    srcIpcSigProc.setPatientSetting  (patientSetting);
    srcIpcSigProc.setEcgSetting      (ecgSetting);
    srcIpcSigProc.setIbp1Setting     (ibpSetting1);
    srcIpcSigProc.setIbp2Setting     (ibpSetting2);
    srcIpcSigProc.setGasSetting      (gasSetting);
   // srcIpcSigProc.setIbp3Setting     (ibpSetting1);
   // srcIpcSigProc.setIbp4Setting     (ibpSetting1);
    srcIpcSigProc.setAlarmEcgSetting (ecgAlarmSetting);
    srcIpcSigProc.setInitialized (true);
    //Alarm
    srcIpcAlarm.setEcgSetting(ecgSetting);
    srcIpcAlarm.setAlarmSetting   (alarmSetting);
    srcIpcAlarm.setAlarmEcgSetting(ecgAlarmSetting);
    srcIpcNetwork.setAlarmEcgSetting(ecgAlarmSetting);   // limits for the Central
    srcIpcAlarm.setNibpSetting    (nibpSetting);
    srcIpcAlarm.setIbp1Setting    (ibpSetting1);
    srcIpcAlarm.setIbp2Setting    (ibpSetting2);
    srcIpcAlarm.setTempSetting    (tempSetting);
    srcIpcAlarm.setGasSetting     (gasSetting);
    srcIpcAlarm.setInitialized (true);
    //Prph
    srcIpcPrph.setEcgSetting(ecgSetting);
    srcIpcPrph.setInitialized (true);
    //Ui
    srcIpcUi.setEcgSetting(ecgSetting);
    srcIpcUi.setSpo2Setting (spo2Setting);
    srcIpcUi.setRespSetting (respSetting);
    srcIpcUi.setIbp1Setting (ibpSetting1);
    srcIpcUi.setIbp2Setting (ibpSetting2);
    srcIpcUi.setTempSetting (tempSetting);
    srcIpcUi.setNibpSetting (nibpSetting);
    srcIpcUi.setAlarmEcgSetting (ecgAlarmSetting);
    srcIpcUi.setInitialized (true);


    //net : the settings the Central needs (before this only the UI sent them, so until a setting page was opened the
    //Network had the empty defaults : wrong gas unit, wrong IBP scale / label)
    srcIpcNetwork.setIbp1Setting    (ibpSetting1);
    srcIpcNetwork.setIbp2Setting    (ibpSetting2);
    srcIpcNetwork.setTempSetting    (tempSetting);
    srcIpcNetwork.setGasSetting     (gasSetting);
    srcIpcNetwork.setNetworkSetting (networkSetting);
    srcIpcNetwork.setInitialized (true);

    qDebug() << "✅ Cu::initialize() — all subsystems loaded from settings.";

}
