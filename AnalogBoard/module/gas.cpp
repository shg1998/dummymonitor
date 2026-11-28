#include "gas.h"
#include "SharedClock.h"

GAS::GAS(QObject *parent) : QObject(parent)
{
    serial = new QSerialPort(this);
        connect(serial, SIGNAL(readyRead()), this, SLOT(readData()));
        connect(serial, &QSerialPort::errorOccurred, this, &GAS::handleError);

        connect(&_GasSimulator, &GasSimulator::SimulatorGasData , this, &GAS::getSimulatorGASData);
        connect(&_GasSimulator, &GasSimulator::SimulatorGasParamData , this, &GAS::getSimulatorGASParamData);

        _simulatorGas = new QTimer(this);
        connect(_simulatorGas, SIGNAL(timeout()),this, SLOT(simulatorGAS()));
        _simulatorGas->stop();

        _defaultDataTimer = new QTimer(this);
        connect(_defaultDataTimer, SIGNAL(timeout()), this, SLOT(sendDefaultGASData()));

        _watchdogTimer = new QTimer(this);
        _watchdogTimer->setSingleShot(true);
        connect(_watchdogTimer, &QTimer::timeout, this, &GAS::onSensorTimeout);
}
void GAS::openSerialPort()
{
    serial->setBaudRate(QSerialPort::Baud9600);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    serial->setPortName("/dev/ttyAMA2");

    if(serial->open(QIODevice::ReadWrite))
    {
        showStatusMessage("GASport open");
        _watchdogTimer->start(150);
    }
    else
    {
        showStatusMessage("GASport not open");
               _watchdogTimer->stop();
               if(!_defaultDataTimer->isActive())
                   _defaultDataTimer->start(50);

               sendDisconnectedParam();
    }

}

void GAS::closeSerialPort()
{
    if(serial->isOpen()){
        serial->close();
    }
    showStatusMessage(tr("Disconnected"));

    _watchdogTimer->stop();
        if(!_defaultDataTimer->isActive())
            _defaultDataTimer->start(50);

    sendDisconnectedParam();

}

// سنسور IRMA/ISA در حالت عادی ۲۰ فریم در ثانیه می‌فرستد (داک §2.2)؛ نیامدن فریم یعنی ماژول/کابل
// جدا شده. isConnected=false به WaveEngine می‌گوید سیگنال CO2 را خط‌چین کند.
void GAS::sendDisconnectedParam()
{
    myGasParamData.setIsConnected(false);

    RepGasParamResult defaultParam;
    defaultParam.setIsConnected(false);
    defaultParam.setTimestamp(SharedClockNowMs());
    emit sendOutGASParamData(defaultParam);
}

void GAS::sendDefaultGASData()
{
    RepGas defaultGasData;

        QVector<float> Co2(1, 0.0f);
        QVector<float> N2o(1, 0.0f);
        QVector<float> Aa1(1, 0.0f);
        QVector<float> Aa2(1, 0.0f);
        QVector<float> O2(1, 0.0f);

        defaultGasData.setCo2Data(Co2);
        defaultGasData.setN2oData(N2o);
        defaultGasData.setAa1Data(Aa1);
        defaultGasData.setAa2Data(Aa2);
        defaultGasData.setO2Data(O2);

        defaultGasData.setTimestamp(SharedClockNowMs());
        emit sendOutGASData(defaultGasData);
}

void GAS::onSensorTimeout()
{
    showStatusMessage("No data from sensor - sending flat line");

        if(!_defaultDataTimer->isActive())
        {
            _defaultDataTimer->start(50); // دقیقاً هم‌نرخ با سنسور واقعی

            sendDisconnectedParam(); // فقط یک‌بار
        }
}

void GAS::writeData(const QByteArray &data)
{
    serial->write(data);
    if(!serial->waitForBytesWritten())
        showStatusMessage("Failed to write on serial port!");
}

void GAS::handleError(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::ResourceError) {
        showStatusMessage(serial->errorString());
        closeSerialPort();  // این خودش _defaultDataTimer رو استارت می‌کنه
    }

}

void GAS::showStatusMessage(const QString &message)
{
    qDebug() <<"GAS: "<<message;
}
void GAS::Run()
{
    openSerialPort();

}

void GAS::Stop()
{
    closeSerialPort();
}

void GAS::DeviceStatus(RepDeviceSetting value)
{
    if(value.demo()){
        Stop();
        _defaultDataTimer->stop();
        _simulatorGas->start(50);


    }else {
        if(!serial->isOpen()){
            _simulatorGas->stop();
            Run();
        }
    }
}

void GAS::getGasSettingData(RepGasSetting value)
{
    if(value.timestamp() <= 0) return;

    if(myGasSetting.workMode() != value.workMode()){
        sendCommand(GAS_COMMAND_SetMode, value.workMode());
    }

    // doc §4.6 SetApne: Param valid range is 20-60 sec, so compare on the
    // clamped value actually put on the wire, not the raw UI selection
    // (otherwise e.g. 10->20 and 20->10 look like no-op changes and get skipped).
    quint8 apneaTimeout = qBound(20, value.apneaDelay(), 60);
    if(qBound(20, myGasSetting.apneaDelay(), 60) != apneaTimeout){
        sendCommand(GAS_COMMAND_SetApne, apneaTimeout);
    }

    if(myGasSetting.compensate() != value.compensate()){
        switch(value.compensate()){
        case GAS_O2_COMPENSATE_30:  sendCommand(GAS_COMMAND_SetO2, 30);  break;
        case GAS_O2_COMPENSATE_40:  sendCommand(GAS_COMMAND_SetO2, 40);  break;
        case GAS_O2_COMPENSATE_50:  sendCommand(GAS_COMMAND_SetO2, 50);  break;
        case GAS_O2_COMPENSATE_60:  sendCommand(GAS_COMMAND_SetO2, 60);  break;
        case GAS_O2_COMPENSATE_70:  sendCommand(GAS_COMMAND_SetO2, 70);  break;
        case GAS_O2_COMPENSATE_80:  sendCommand(GAS_COMMAND_SetO2, 80);  break;
        case GAS_O2_COMPENSATE_90:  sendCommand(GAS_COMMAND_SetO2, 90);  break;
        case GAS_O2_COMPENSATE_100: sendCommand(GAS_COMMAND_SetO2, 100); break;
        case GAS_O2_COMPENSATE_Off: sendCommand(GAS_COMMAND_SetO2, 21); break; // No supplemental O2: room air default (doc §4.6 SetO2 default)
        }
    }

    // لبه‌ی false->true یعنی کاربر دکمه‌ی Zero را زده؛ طبق داک §4.6 ZeroCal با پارامتر
    // 255 = Normal zeroing. اگر سنسور Zeroing را در حال حاضر مجاز نداند (ZERO_DISAB یا
    // ZERO_IN_PROGRESS در سرویس‌استتوس‌رجیستر)، خودِ سنسور طبق داک این فرمان را نادیده می‌گیرد.
    if(value.zero() && !myGasSetting.zero()){
        sendCommand(GAS_COMMAND_ZeroCal, 255);
    }

    myGasSetting = value;
}

void GAS::sendCommand(quint8 id, quint8 param)
{
    QByteArray frame;
    frame.append(char(0xAA)); // FLAG1
    frame.append(char(0x55)); // FLAG2
    frame.append(char(id));
    frame.append(char(param));
    frame.append(char(quint8(~(id + param) + 1))); // CHK = -(id+param)

    writeData(frame);
}

void GAS::getSimulatorGASData(RepGas value)
{

    value.setTimestamp (SharedClockNowMs());
    emit sendOutGASData(value);
}

void GAS::getSimulatorGASParamData(RepGasParamResult value)
{
    // سنسور شبیه‌سازی‌شده همیشه وصل و در حالت Measurement است (وگرنه WaveEngine خط‌چین نشانش می‌دهد)
    value.setIsConnected(true);
    value.setSensormoderegister(EnumGAS::Measurement);
    value.setTimestamp (SharedClockNowMs());
    emit sendOutGASParamData(value);
}
void GAS::readData()
{
    QByteArray data = serial->readAll();

    if(!data.isEmpty())
    {
        _watchdogTimer->start(150); // سنسور زنده‌ست، واچ‌داگ رو دوباره ست کن
    }


    for (char byte : data)
        Qdata.enqueue(byte);

    while (Qdata.length() >= 21)
    {
        if (Qdata.at(0) == char(0xAA) && Qdata.at(1) == char(0x55)) {
            Qdata.dequeue(); // 0xAA
            Qdata.dequeue(); // 0x55

            if (Qdata.length() >= 19)
                dataAnalyst();
            else
                break;
        } else {
            Qdata.dequeue();
        }
    }


}

void GAS::dataAnalyst()
{



    uint8_t len= 21 - 2;//2=> 0xAA & 0x55
    if(checkSUM(len))
    {
        _defaultDataTimer->stop(); // دیتای واقعی معتبره، دیگه نیازی به فلت‌لاین نیست

        myGasParamData.setIsConnected(true); // فریم سالم از سنسور رسید => ماژول وصل است

        RepGas myGasData;

        QVector<float> Co2,N2o,Aa1,Aa2,O2;

        //Frame ID (2)
        int id = GasPacket.dequeue();

        //Status summary (3)
        myGasParamData.setStatus(GasPacket.dequeue());

        //Waveform gas data
        uint16_t  d1_co2 = GasPacket.dequeue();// Co2  High (4)
        uint16_t d2_co2 = GasPacket.dequeue();// Co2  lOW (5)

        uint16_t DataValue = (d1_co2 << 8) | d2_co2;

        Co2.append ((float)DataValue/100);
        myGasData.setCo2Data(Co2);

        //tofile
        //        file.append(Co2[0]);
        //              contfile++;
        //              if(contfile==1000){
        //                   qDebug() << "END writetoFile *********************************************************";
        //                  writetoFile(file);
        //                  exit(0);
        //              }

        uint8_t  d1_n2o = GasPacket.dequeue();// N2O  High (6)
        uint8_t d2_n2o = GasPacket.dequeue();// N2O  lOW (7)
        DataValue= d1_n2o << 8 | d2_n2o;

        N2o.append ((float)DataValue/100);
        myGasData.setN2oData(N2o);

        uint8_t  d1_ax1 = GasPacket.dequeue();// AX1  High (8)
        uint8_t d2_ax1 = GasPacket.dequeue();// AX1  lOW (9)
        DataValue=d1_ax1<<8 | d2_ax1;

        Aa1.append ((float)DataValue/100);
        myGasData.setAa1Data(Aa1);

        uint8_t  d1_ax2 = GasPacket.dequeue();// AX2  High (10)
        uint8_t d2_ax2 = GasPacket.dequeue();// AX2  lOW (11)
        DataValue=d1_ax2<<8 | d2_ax2;

        Aa2.append ((float)DataValue/100);
        myGasData.setAa2Data(Aa2);

        uint8_t  d1_o2 = GasPacket.dequeue();// O2   High (12)
        uint8_t d2_o2 = GasPacket.dequeue();// O2   lOW (13)
        DataValue=d1_o2<<8 | d2_o2;

        O2.append ((float)DataValue/100);
        myGasData.setO2Data(O2);

        myGasData.setTimestamp (SharedClockNowMs());
        emit sendOutGASData(myGasData);

        //Slow data
        uint8_t  d1,d2;
        switch (id) {

        case GAS_INSPVALS:

            float co2_INSPVALS,aa1_INSPVALS,aa2_INSPVALS;

            co2_INSPVALS = (float)GasPacket.dequeue();
            myGasParamData.setInspvals_co2(co2_INSPVALS==255?co2_INSPVALS:co2_INSPVALS/10);
            myGasParamData.setInspvals_n2O(GasPacket.dequeue());
            aa1_INSPVALS = (float)GasPacket.dequeue();
            myGasParamData.setInspvals_aa1(aa1_INSPVALS==255?aa1_INSPVALS:aa1_INSPVALS/10);
            aa2_INSPVALS = (float)GasPacket.dequeue();
            myGasParamData.setInspvals_aa1(aa2_INSPVALS==255?aa2_INSPVALS:aa2_INSPVALS/10);
            myGasParamData.setInspvals_o2 (GasPacket.dequeue());
            GasPacket.dequeue();

//            qDebug () << "insp n2o " << myGasParamData.inspvals_n2O ();
//            qDebug () << "insp ax " << myGasParamData.inspvals_aa1 ();
//            qDebug () << "insp ax2 " << myGasParamData.inspvals_aa2 ();
//            qDebug () << "insp o2 " << myGasParamData.inspvals_o2 () << "\n\n";
            emit sendOutGASParamData(myGasParamData);

            break;
        case GAS_EXPVALS:

            float co2_EXPVALS,aa1_EXPVALS,aa2_EXPVALS;

            co2_EXPVALS = (float)GasPacket.dequeue();
            myGasParamData.setExpvals_co2(co2_EXPVALS==255?co2_EXPVALS:co2_EXPVALS/10);
            myGasParamData.setExpvals_n2O(GasPacket.dequeue());
            aa1_EXPVALS = (float)GasPacket.dequeue();
            myGasParamData.setExpvals_aa1(aa1_EXPVALS==255?aa1_EXPVALS:aa1_EXPVALS/10);
            aa2_EXPVALS = (float)GasPacket.dequeue();
            myGasParamData.setExpvals_aa1(aa2_EXPVALS==255?aa2_EXPVALS:aa2_EXPVALS/10);
            myGasParamData.setExpvals_o2 (GasPacket.dequeue());
            GasPacket.dequeue();

//            qDebug () << "exp n2o " << myGasParamData.expvals_n2O ();
//            qDebug () << "exp ax " << myGasParamData.expvals_aa1 ();
//            qDebug () << "exp ax2 " << myGasParamData.expvals_aa2 ();
//            qDebug () << "exp o2 " << myGasParamData.expvals_o2 () << "\n\n";
            emit sendOutGASParamData(myGasParamData);

            break;
        case GAS_MOMVALS:

            myGasParamData.setMomVals_co2((float)GasPacket.dequeue()/10);
            myGasParamData.setMomVals_n2O(GasPacket.dequeue());
            myGasParamData.setMomVals_aa1((float)GasPacket.dequeue()/10);
            myGasParamData.setMomVals_aa2((float)GasPacket.dequeue()/10);
            myGasParamData.setMomVals_o2 (GasPacket.dequeue());
            GasPacket.dequeue();

            emit sendOutGASParamData(myGasParamData);

            break;
        case GAS_GENVALS:

            myGasParamData.setRespiratoryrate (GasPacket.dequeue());
            myGasParamData.setTimesincelastbreath (GasPacket.dequeue());
            myGasParamData.setPrimaryagentID (GasPacket.dequeue());
            myGasParamData.setSecondaryagentID (GasPacket.dequeue());
            d1 = GasPacket.dequeue();// High
            d2 = GasPacket.dequeue();// lOW
            DataValue= d1<<8;
            DataValue += d2;
            myGasParamData.setAtmpressure ((float)DataValue/10);

            emit sendOutGASParamData(myGasParamData);
//            qDebug () << "time since last breath: " << myGasParamData.timesincelastbreath ();

            break;
        case GAS_SENSORREGS:

            myGasParamData.setSensormoderegister (GasPacket.dequeue());
            myGasParamData.setO2compensationconc (GasPacket.dequeue());
            myGasParamData.setSensorerrorregister (GasPacket.dequeue());
            myGasParamData.setAdapterstatusregister (GasPacket.dequeue());
            myGasParamData.setDatavalidregister (GasPacket.dequeue());
            myGasParamData.setNobreathstimeoutvalue (GasPacket.dequeue());


            emit sendOutGASParamData(myGasParamData);
//            qDebug () << "no-breath timeout (apnea time): " << myGasParamData.nobreathstimeoutvalue  ();


            break;
        case GAS_CONFIGDATA:

            myGasParamData.setSensorconfigregister0 (GasPacket.dequeue());
            myGasParamData.setSensorhwrev (GasPacket.dequeue());
            d1 = GasPacket.dequeue();// High
            d2 = GasPacket.dequeue();// lOW
            DataValue= d1<<8;
            DataValue += d2;
            myGasParamData.setSensorswrev (DataValue);
            myGasParamData.setSensorconfigregister1 (GasPacket.dequeue());
            myGasParamData.setCommprotocolrev (GasPacket.dequeue());

            myGasParamData.setIsSidestream (myGasParamData.sensorconfigregister1 () & 0x80);
            emit sendOutGASParamData(myGasParamData);

            break;
        case GAS_SERVICEDATA:

            GasPacket.dequeue(); // sensor S/N mid
            GasPacket.dequeue(); // sensor S/N low
            myGasParamData.setServicestatusregister (GasPacket.dequeue());
            GasPacket.dequeue(); // N2O compensation conc.
            GasPacket.dequeue(); // S/N high
            GasPacket.dequeue(); // Pressure diff


            emit sendOutGASParamData(myGasParamData);

            break;
        default:
            GasPacket.clear ();
        }




        //  qDebug()<<GasPacket.size ();


    }else {
        showStatusMessage("CheckSum error");
        GasPacket.clear ();
        //        for (int i=0;i<len - 1;++i)
        //        {
        //            GasPacket.dequeue();
        //        }
    }
}

bool GAS::checkSUM(quint8 len)
{
    quint8 sum=0;
    quint8 temp;
    for(int i=0;i<len-1;++i)
    {
        temp=Qdata.dequeue();
        sum+=temp;
        GasPacket.enqueue(temp);
    }

    /* sum + checksum = 0 if OK */
    sum+=Qdata.dequeue();

    return sum == 0?true:false;

}
void GAS::writetoFile(const QVector<float> &data){
    QFile file("/root/GasDemo.txt");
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


    //tofile
    //      contfile++;
    //      if(contfile==2000){
    //           qDebug() << " *********************************************************";
    //          writetoFile(file);
    //          exit(0);
    //      }


}

void GAS::simulatorGAS()
{
    _GasSimulator.start();
}


