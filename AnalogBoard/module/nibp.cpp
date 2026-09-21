#include "nibp.h"
#include "module/taskscheduler.h"


NIBP::NIBP(QObject *parent) :  QObject(parent)
{
    serial = new QSerialPort(this);

    connect(serial, SIGNAL(readyRead()), this, SLOT(readData()));
    connect(serial, SIGNAL(error(QSerialPort::SerialPortError)), this,
            SLOT(handleError(QSerialPort::SerialPortError)));

}

NIBP::~NIBP()
{
    //delete Port;
}

void NIBP::openSerialPort()
{

    serial->setBaudRate(QSerialPort::Baud4800);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    serial->setPortName("/dev/ttyAMA1");

    if(serial->open(QIODevice::ReadWrite))
    {
        showStatusMessage("NIBPport open");
    }
    else
    {
        showStatusMessage("NIBPport not open");
    }
}
void NIBP::closeSerialPort()
{
    if(serial->isOpen()){
        serial->close();
    }
    showStatusMessage(tr("Disconnected"));
}
void NIBP::writeData(const QByteArray &data)
{
    serial->write(data);
    if(!serial->waitForBytesWritten())
        showStatusMessage("Failed to write on serial port!");
}

void NIBP::handleError(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::ResourceError) {
        showStatusMessage(serial->errorString());
        // "Resource temporarily unavailable"
        // closeSerialPort();
        setCommand(NIBP_COMMAND_RESET);
    }
}
void NIBP::showStatusMessage(const QString &message)
{
    qDebug() <<"NIBP: "<< message;
}
void NIBP::Run()
{
    openSerialPort();

}
void NIBP::Stop()
{
    closeSerialPort();
}

void NIBP::initConnections()
{
    nibpconfig.setInterval(NIBP_INTERVL_MANUAL);
    nibpconfig.setIntervalAutoTime (0);
    nibpconfig.setInitialPressure (NIBP_INITIALPRESSURE_ADULT_160);
}

void NIBP::DeviceStatus(RepDeviceSetting value)
{
    if(value.demo()){
        Stop();
        nibpresult.MODULSTATUS = NIBP_MODULE_STATUS_NO_ERROR_NOT_AUTOSTART;
        nibpresult.MSGERROR = NIBP_ERROR_MESSAGE_N0_ERROR;
        nibpresult.SYS = 122;
        nibpresult.DIA = 83;
        nibpresult.MAP = 95;
        nibpresult.PR = 74;
        // nibpconfig.PATIENTMODE = ;
        //  nibpconfig.INITIALPRESSURE = ;
        // nibpresult.NEXTTIME = ;
        // nibpresult.MSGERROR = ;
        sendResult();
    } else {
        if(!serial->isOpen()){
            nibpresult.MODULSTATUS = NIBP_MODULE_STATUS_ERROR;
            sendResult();
            Run();
        }
    }
}

void NIBP::NibpSetting(RepNibpSetting value)
{
    qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";

    qDebug()<<"timestamp:"<<value.timestamp ();
    qDebug()<<NIBP_INTERVL(value.interval ());
    qDebug()<<NIBP_INTERVAL_AUTO_TIME(value.intervalAutoTime ());
    qDebug()<<NIBP_INITIALPRESSURE_ADULT(value.initialPressure ());



    nibpconfig.setInterval(value.interval());
    nibpconfig.setIntervalAutoTime(value.intervalAutoTime());

    if(nibpconfig.initialPressure() != value.initialPressure()){
        nibpconfig.setInitialPressure(value.initialPressure());
        setPressure();
        //Reset
        //setCommand(NIBP_COMMAND_RESET);
       // QTimer::singleShot(4500, this, SLOT(setPressure()));


    }
    nibpconfig.setStartMode((NIBP_STARTMODE)value.startMode());


    nibpconfig.setState (value.state());

    if(serial->isOpen()){

        switch (value.state()) {
        case NIBP_STATE_NO_ACTION:
            qDebug()<<"No Action";
            break;
        case NIBP_STATE_START:
            qDebug()<<"Start";
            stopScheduler();
            QTimer::singleShot(100, this, &NIBP::StartNibp);

            break;
        case NIBP_STATE_STOP:
            qDebug()<<"Stop";
            stopScheduler();
            nibpresult.MSGERROR = NIBP_ERROR_MESSAGE_USER_STOP;
            QTimer::singleShot(100, this, [this]() { setCommand(NIBP_COMMAND_STOP); });

            break;
        case NIBP_STATE_RESET:
            qDebug()<<"Reset";
            //  setCtrueommand(NIBP_COMMAND_RESET);//Reset

            break;
        case NIBP_STATE_STOPALL:
            qDebug()<<"StopAll";
            setCommand(NIBP_COMMAND_STOP);//Stop

            break;
        case NIBP_STATE_STAT:
            qDebug()<<"STAT";
            stopScheduler();
            QTimer::singleShot(100, this, [this]() { setCommand(NIBP_COMMAND_STAT); });

            break;
        case NIBP_STATE_VENIPUNCTURE:
            qDebug()<<"VENIPUNCTURE";

            setCommand(NIBP_COMMAND_ENTER_MANUAL);


            switch (value.venipuncture()) {
            case NIBP_VENIPUNCTURE_100:
                setCommand(NIBP_COMMAND_VENIPUNCTURE_100);
                break;
            case NIBP_VENIPUNCTURE_200:
                setCommand(NIBP_COMMAND_VENIPUNCTURE_200);
                break;
            case NIBP_VENIPUNCTURE_250:
                setCommand(NIBP_COMMAND_VENIPUNCTURE_250);
                break;
            }
            break;
        case NIBP_STATE_VENIPUNCTURE_STOP:
            setCommand(NIBP_COMMAND_EXIT_MANUAL);
            setCommand(NIBP_COMMAND_STOP);//Stop
            break;

        }



    }else {
        qDebug()<<"DEMO MODE";
    }

}

void NIBP::PatientSetting(RepPatientSetting value)
{
    qDebug()<<"Patient category: "<<value.category();
    if(value.patientNo ()== "0"){
        setCommand(NIBP_COMMAND_RESET);
        QTimer::singleShot(4500, this, SLOT(setPressure()));
    }else {

        switch (value.category()) {
        case PATIENT_MODE_ADULT:
            if(nibpPatient.category() != PATIENT_MODE_ADULT){
                nibpPatient.setCategory(PATIENT_MODE_ADULT);
                setCommand(NIBP_COMMAND_ENTER_ADULT_150);
            }
            break;
        case PATIENT_MODE_PEDIATRIC:
        case PATIENT_MODE_NEONATE:
            if(nibpPatient.category() != PATIENT_MODE_PEDIATRIC){
                nibpPatient.setCategory(PATIENT_MODE_PEDIATRIC);
                setCommand(NIBP_COMMAND_ENTER_NEO_80);
            }

            break;

        }

    }

}
void NIBP::readData(){

    QByteArray data = serial->readAll();

    Qdata.append (data);

    // qDebug()<<"data: " <<Qdata;
    //  qDebug()<<"data last: "<<Qdata.length();

    if((quint8)Qdata[Qdata.length()-1] == 13){
        //   qDebug()<<"data ok: " <<(quint8)Qdata[Qdata.length()-1];

        dataAnalyst(Qdata);
        Qdata.clear();
    }

}
bool NIBP::checkSUM(QByteArray Packet, QString len)
{
    quint8 sum = 0;
    for(int i=1;i<Packet.length()-4;i++){
        sum  += Packet.data()[i];
    }
    bool ok;
    quint8 parsedValue = len.toUInt(&ok, 16);
    if (!ok) {
        qDebug()<<"Error => nibp::checkSUM";
        return false;
    }

    return sum == parsedValue?true:false;
}

void NIBP::dataAnalyst(QByteArray NibpData)
{




    if((quint8)NibpData[NibpData.length()-3] == 57 && (quint8)NibpData[NibpData.length()-4] == 57 && (quint8)NibpData[NibpData.length()-5] == 57){

        qDebug()<<"Finish";
        setCommand(NIBP_COMMAND_REQUESTDATA);

    }else {//Rtcp

        QVector<QString> regex = RegEx(NibpData);

        if(regex[0] == NIBP_TYPE_RTCP){
            //   ()<<"Rtcp: " <<regex[0]<<regex[1]<<regex[2]<<regex[3];
            RepNibpRtcpResult valueRtcp;
            valueRtcp.setPressure(regex[1].toInt());
            valueRtcp.setCufError((NIBP_ERROR_MESSAGE)regex[2].toInt());
            valueRtcp.setStatus((NIBP_MODULE_STATUS)regex[3].toInt());

            valueRtcp.setTimestamp(QDateTime::currentMSecsSinceEpoch());
            Q_EMIT sendOutNIBPRtcpData(valueRtcp);


        }
        if(regex[0] == NIBP_TYPE_STATUSREPORT){
            // qDebug()<<"Status: " <<regex[0]<<regex[1]<<regex[2]<<regex[3]<<regex[4]<<regex[5]<<regex[6]<<regex[7]<<regex[8];
            if(checkSUM(NibpData,regex[regex.length()-1])){
                // qDebug()<<"checkSUM OK";


                nibpresult.MODULSTATUS = ((NIBP_MODULE_STATUS)regex[1].midRef(1,1).toInt());
                nibpPatient.setCategory((PATIENT_MODE)regex[2].midRef(1,1).toInt());
                //CycleMode=>regex[3].mid(1,2)
                if(regex[4].midRef(1,2).toInt() != NIBP_ERROR_MESSAGE_N0_ERROR){
                    nibpresult.MSGERROR = ((NIBP_ERROR_MESSAGE)regex[4].midRef(1,2).toInt());
                }
                // nibpresult.MSGERROR = ((NIBP_ERROR_MESSAGE)regex[4].midRef(1,2).toInt());
                nibpresult.SYS = (regex[5].midRef(1,3).toInt());
                nibpresult.DIA = (regex[5].midRef(4,3).toInt());
                nibpresult.MAP = (regex[5].midRef(7,3).toInt());
                nibpresult.PR =  (regex[6].midRef(1,3).toInt());
                //Time=>regex[7].mid(1,4)
                // nibpresult.NEXTTIME = "COMING SOON";


                sendResult();
            }
        }
    }
}

void NIBP::StartNibp()
{

    switch (nibpconfig.interval ()) {
    case NIBP_INTERVL_MANUAL:
        setCommand(NIBP_COMMAND_START);
        break;
    case NIBP_INTERVL_AUTO:
        if (!workerThread) {
            workerThread = new QThread();
            //  scheduler = new TaskScheduler(1, NIBP_STARTMODE_INTERVAL, nullptr);
            QList<int> min {5, 10, 15, 20, 30, 45, 60, 90, 120, 240, 480, 720, 960, 1200, 1440};
            scheduler = new TaskScheduler(min[nibpconfig.intervalAutoTime()], nibpconfig.startMode(), nullptr);
            scheduler->moveToThread(workerThread);

            connect(workerThread, &QThread::started, scheduler, &TaskScheduler::start);
            connect(workerThread, &QThread::finished, scheduler, &QObject::deleteLater);


            connect(scheduler, &TaskScheduler::execute, this, [=]() {
                qDebug() << "Executing command: setCommand(NIBP_COMMAND_START) in thread:" << QDateTime::currentDateTime();
                setCommand(NIBP_COMMAND_START);
            });

            connect(scheduler, &TaskScheduler::nextScheduled, this, [=](QDateTime dt) {
                qDebug() << "Next NIBP execution scheduled at:" << dt.toString("yyyy-MM-dd HH:mm:ss.zzz");

                nibpresult.NEXTTIME = dt;

                sendResult();


            });


            workerThread->start();
        }
        break;
    case NIBP_INTERVL_STAT:
        qDebug()<<"STAT";
        setCommand(NIBP_COMMAND_STAT);
        break;
    }

}

QVector<QString> NIBP::RegEx(QByteArray value)
{
    QString pattern = "\\w(\\d+)|\\w+";
    QRegularExpression re(pattern);
    QRegularExpressionMatchIterator i = re.globalMatch(value);
    QVector<QString> words;
    words.append((QString)NIBP_TYPE_NO_ACTION);
    while (i.hasNext()) {
        QRegularExpressionMatch match = i.next();
        QString word = match.captured(0);
        words.append(word);
    }

    if(words.length() == 4){
        words[0] = NIBP_TYPE_RTCP;
    }
    if(words.length() == 9){
        words[0] = NIBP_TYPE_STATUSREPORT;
    }
    // qDebug()<<"RegularExperation: "<<words;
    return words;

}

void NIBP::setPressure()
{
    qDebug()<<"INITIALPRESSURE: "<<nibpconfig.initialPressure();
    if(nibpPatient.category () == PATIENT_MODE_ADULT){
        switch (nibpconfig.initialPressure()) {

        case NIBP_INITIALPRESSURE_ADULT_80:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_80);
            break;
        case NIBP_INITIALPRESSURE_ADULT_100:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_100);
            break;
        case NIBP_INITIALPRESSURE_ADULT_120:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_120);
            break;
        case NIBP_INITIALPRESSURE_ADULT_140:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_140);
            break;
        case NIBP_INITIALPRESSURE_ADULT_160:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_160_);
            break;
        case NIBP_INITIALPRESSURE_ADULT_180:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_180_);
            break;
        case NIBP_INITIALPRESSURE_ADULT_200:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_200);
            break;
        case NIBP_INITIALPRESSURE_ADULT_220:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_220);
            break;
        case NIBP_INITIALPRESSURE_ADULT_240:
            setCommand(NIBP_COMMAND_ADULT_INFLATION_240);
            break;
        }

    }else {
        switch (nibpconfig.initialPressure()) {
        case NIBP_INITIALPRESSURE_NEO_60:
            setCommand(NIBP_COMMAND_NEO_INFLATION_60);
            break;
        case NIBP_INITIALPRESSURE_NEO_80:
            setCommand(NIBP_COMMAND_NEO_INFLATION_80);
            break;
        case NIBP_INITIALPRESSURE_NEO_100:
            setCommand(NIBP_COMMAND_NEO_INFLATION_100_);
            break;
        case NIBP_INITIALPRESSURE_NEO_120:
            setCommand(NIBP_COMMAND_NEO_INFLATION_120_);
            break;
        }
    }


}

void NIBP::stopScheduler()
{
    if (workerThread) {
        qDebug() << "Stopping scheduler...";
        scheduler->stop();  // توقف تایمر
        workerThread->quit();
        workerThread->wait();
        workerThread->deleteLater();
        workerThread = nullptr;
        scheduler = nullptr;
    }
}

void NIBP::sendResult()
{
    RepNibpResult valueReport;
    valueReport.setModuleStatus(nibpresult.MODULSTATUS);
    valueReport.setMsgError(nibpresult.MSGERROR);
    valueReport.setSys(nibpresult.SYS);
    valueReport.setDia(nibpresult.DIA);
    valueReport.setMap(nibpresult.MAP);
    valueReport.setPulseRate(nibpresult.PR);
    valueReport.setPatientMode(nibpPatient.category());
    valueReport.setInitialPressure(nibpconfig.initialPressure());
    valueReport.setNextTime(nibpresult.NEXTTIME);
    valueReport.setTimestamp(QDateTime::currentMSecsSinceEpoch());
    Q_EMIT sendOutNIBPData(valueReport);
    nibpresult.MSGERROR = NIBP_ERROR_MESSAGE_N0_ERROR;//-1

    //
   // Q_EMIT sendOutNIBPSetting(nibpconfig);

}
void NIBP::setCommand(qint8 id)
{
    // dataFROMNIBP.clear();
    QByteArray Datahex;
    Datahex.clear();

    switch (id) {
    case NIBP_COMMAND_STOP:
        Datahex = QByteArray::fromRawData((char*)Command_0,1);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_START:
        Datahex = QByteArray::fromRawData((char*)Command_1,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);


        break;
    case NIBP_COMMAND_VERSION:

        qDebug()<<"SetCommand: Version";
        Datahex = QByteArray::fromRawData((char*)Command_2,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_MANUAL:
        Datahex = QByteArray::fromRawData((char*)Command_3,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_1:
        Datahex = QByteArray::fromRawData((char*)Command_4,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_2:
        Datahex = QByteArray::fromRawData((char*)Command_5,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_3:
        Datahex = QByteArray::fromRawData((char*)Command_6,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_4:
        Datahex = QByteArray::fromRawData((char*)Command_7,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_5:
        Datahex = QByteArray::fromRawData((char*)Command_8,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_10:
        Datahex = QByteArray::fromRawData((char*)Command_9,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_15:
        Datahex = QByteArray::fromRawData((char*)Command_10,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_30:
        Datahex = QByteArray::fromRawData((char*)Command_11,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_60:
        Datahex = QByteArray::fromRawData((char*)Command_12,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_CYCLE_AUTO_90:
        Datahex = QByteArray::fromRawData((char*)Command_13,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_MANOMETER:
        Datahex = QByteArray::fromRawData((char*)Command_14,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_WATCHDOG:
        Datahex = QByteArray::fromRawData((char*)Command_15,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_RESET:
        Datahex = QByteArray::fromRawData((char*)Command_16,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);
        //  _GetDataTimer.start(4500);


        break;
    case NIBP_COMMAND_LEAKTEST:
        Datahex = QByteArray::fromRawData((char*)Command_17,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_REQUESTDATA:

        Datahex = QByteArray::fromRawData((char*)Command_18,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);
        //_GetDataTimer.start(0);

        break;
    case NIBP_COMMAND_NEO_INFLATION_100:
        Datahex = QByteArray::fromRawData((char*)Command_19,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_NEO_INFLATION_120:
        Datahex = QByteArray::fromRawData((char*)Command_20,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ENTER_ADULT_140:
        Datahex = QByteArray::fromRawData((char*)Command_21,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_160:
        Datahex = QByteArray::fromRawData((char*)Command_22,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_180:
        Datahex = QByteArray::fromRawData((char*)Command_23,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ENTER_ADULT_150:
        Datahex = QByteArray::fromRawData((char*)Command_24,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ENTER_NEO_80:
        Datahex = QByteArray::fromRawData((char*)Command_25,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_RESERVE2:

        qDebug()<<"SetCommand: RESERVE";

        break;
    case NIBP_COMMAND_STAT:
        Datahex = QByteArray::fromRawData((char*)Command_27,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_80:
        Datahex = QByteArray::fromRawData((char*)Command_28,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_100:
        Datahex = QByteArray::fromRawData((char*)Command_29,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_120:
        Datahex = QByteArray::fromRawData((char*)Command_30,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_140:
        Datahex = QByteArray::fromRawData((char*)Command_31,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_160_:
        Datahex = QByteArray::fromRawData((char*)Command_32,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_180_:
        Datahex = QByteArray::fromRawData((char*)Command_33,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_200:
        Datahex = QByteArray::fromRawData((char*)Command_34,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_220:
        Datahex = QByteArray::fromRawData((char*)Command_35,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ADULT_INFLATION_240:
        Datahex = QByteArray::fromRawData((char*)Command_36,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_NEO_INFLATION_60:
        Datahex = QByteArray::fromRawData((char*)Command_37,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_NEO_INFLATION_80:
        Datahex = QByteArray::fromRawData((char*)Command_38,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_NEO_INFLATION_100_:
        Datahex = QByteArray::fromRawData((char*)Command_39,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_NEO_INFLATION_120_:
        Datahex = QByteArray::fromRawData((char*)Command_40,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_ENTER_MANUAL:
        Datahex = QByteArray::fromRawData((char*)Command_41,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);
        break;
    case NIBP_COMMAND_EXIT_MANUAL:
        Datahex = QByteArray::fromRawData((char*)Command_42,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);
        break;
    case NIBP_COMMAND_SLEEPMODE:
        Datahex = QByteArray::fromRawData((char*)Command_45,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;
    case NIBP_COMMAND_VENIPUNCTURE_100:
        Datahex = QByteArray::fromRawData((char*)Command_46,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);
        break;
    case NIBP_COMMAND_VENIPUNCTURE_200:
        Datahex = QByteArray::fromRawData((char*)Command_47,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);
        break;
    case NIBP_COMMAND_VENIPUNCTURE_250:
        Datahex = QByteArray::fromRawData((char*)Command_48,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);
        break;
    case NIBP_COMMAND_SOFTWAREDOWNLOADREQUEST:
        Datahex = QByteArray::fromRawData((char*)Command_53,8);

        qDebug()<<"SetCommand: "<< Datahex;

        writeData(Datahex);

        break;



    }

}
