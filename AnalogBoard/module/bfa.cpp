#include "bfa.h"
#include "SharedClock.h"

BFA::BFA(QObject *parent) : QObject(parent)
{

    serial = new QSerialPort(this);
    connect(serial, SIGNAL(readyRead()), this, SLOT(readData()));
    connect(serial, SIGNAL(errorOccurred(QSerialPort::SerialPortError)),
            this, SLOT(handleError(QSerialPort::SerialPortError)));

    connect(&_BFASimulator, &BFASimulator::SimulatorBFAData , this, &BFA::getSimulatorBfaData);

    _simulatorBFA = new QTimer(this);
    connect(_simulatorBFA, SIGNAL(timeout()),this, SLOT(simulatorBFA()));
    _simulatorBFA->stop();
    // Timer برای ارسال پکت‌های heartbeat
    _heartbeatTimer = new QTimer(this);
    connect(_heartbeatTimer, SIGNAL(timeout()), this, SLOT(sendHeartbeatPacket()));
    // Timer برای بررسی وضعیت اتصال
    _connectionCheckTimer = new QTimer(this);
    connect(_connectionCheckTimer, SIGNAL(timeout()), this, SLOT(checkConnection()));
    _isConnected = false;
    _heartbeatInterval = 1000; // 1 ثانیه
    _lastDataReceived = QDateTime::currentMSecsSinceEpoch();
    _connectionTimeout = 5000; // 5 ثانیه timeout
}

void BFA::openSerialPort()
{

    serial->setBaudRate(QSerialPort::Baud115200);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    serial->setPortName("/dev/ttyAMA3");

    if(serial->open(QIODevice::ReadWrite))
    {
        showStatusMessage("BFAport open");
        _isConnected = true;
        _lastDataReceived = QDateTime::currentMSecsSinceEpoch();
        _connectionCheckTimer->start(1000); // هر ثانیه چک کن
    }
    else
    {
        showStatusMessage("BFAport not open");
        _isConnected = false;
    }

}

void BFA::closeSerialPort()
{

    if(serial->isOpen()){
        serial->close();
    }
    _isConnected = false;
    _connectionCheckTimer->stop();
    showStatusMessage(tr("Disconnected"));
}

void BFA::writeData(const QByteArray &data)
{
    if(_isConnected && serial->isOpen())
    {
    serial->write(data);
    if(!serial->waitForBytesWritten())
        showStatusMessage("Failed to write on serial port!");
    }
}

void BFA::handleError(QSerialPort::SerialPortError error)
{

    if (error == QSerialPort::ResourceError ||
        error == QSerialPort::DeviceNotFoundError ||
        error == QSerialPort::TimeoutError)
    {
        showStatusMessage("Serial connection lost: " + serial->errorString());
        _isConnected = false;
        // شروع ارسال پکت‌های خالی
        if(!_heartbeatTimer->isActive()) {
            _heartbeatTimer->start(_heartbeatInterval);
        }
    }
}

void BFA::showStatusMessage(const QString &message)
{
    qDebug() <<"BFA: "<<message;
}
void BFA::Run()
{
    openSerialPort();
    // شروع heartbeat timer حتی اگر اتصال برقرار نباشد
    if(!_heartbeatTimer->isActive()) {
        _heartbeatTimer->start(_heartbeatInterval);
    }
}

void BFA::Stop()
{
    closeSerialPort();
    _heartbeatTimer->stop();
}

void BFA::DeviceStatus(RepDeviceSetting value)
{
    if(value.demo()){

        Stop();

        _simulatorBFA->start(10000);

    }else {
        _simulatorBFA->stop ();

        if(!serial->isOpen()){
            Run();
        }
    }
}


void BFA::readData()
{
    QByteArray data = serial->readAll();
    _lastDataReceived = QDateTime::currentMSecsSinceEpoch();

    for (qint16 i=0;i<data.length();++i)
    {
        Qdata.enqueue(data[i]);
    }

    while(Qdata.length() > 255)
    {
        //for finding header------------------------------------
        for (qint16 i=0;i<200;++i)
        {
            if (Qdata.length() < 131) {
                break;
            }
            //SOM
            if(Qdata.dequeue() == 0xFF)
            {
                //CommandType
                if(Qdata.dequeue() == 0x01)
                {
                    dataAnalyst();
                }
            }
        }
    }
}

void BFA::checkConnection()
{
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    // اگر اتصال برقرار است ولی داده نمی‌آید
    if(serial->isOpen() && (currentTime - _lastDataReceived) > _connectionTimeout)
    {
       // showStatusMessage("No data received - device may not be sending data");
        // حتی اگر اتصال فیزیکی برقرار باشد، شروع به ارسال heartbeat کن
        if(!_heartbeatTimer->isActive()) {
            _heartbeatTimer->start(_heartbeatInterval);
        }
        // سعی در ارسال یک پکت تست به دستگاه
        sendTestPacket();
    }
    // اگر داده دریافت می‌شود، heartbeat را متوقف کن
    else if(serial->isOpen() && (currentTime - _lastDataReceived) <= _connectionTimeout)
    {
        if(_heartbeatTimer->isActive()) {
            showStatusMessage("Data flow resumed - stopping heartbeat");
            _heartbeatTimer->stop();
        }
    }
    // اگر اتصال قطع است
    else if(!serial->isOpen())
    {
        showStatusMessage("Serial port disconnected");
        if(!_heartbeatTimer->isActive()) {
            _heartbeatTimer->start(_heartbeatInterval);
        }
    }
}
void BFA::sendHeartbeatPacket()
{
    // ایجاد یک پکت خالی یا پیش‌فرض
    RepBfa emptyBFAData;
    // تنظیم مقادیر پیش‌فرض
    emptyBFAData.setCsmSerialNo(0);
    emptyBFAData.setProtocolVersion(0);
    emptyBFAData.setCsiVersion(0);
    emptyBFAData.setDeviceTime(0);
    emptyBFAData.setBlockStatus(0x10);
    emptyBFAData.setEventNumber(0);
    emptyBFAData.setEventType(0);
    emptyBFAData.setCsi(0);
    emptyBFAData.setBs(0);
    emptyBFAData.setSqi(0);
    emptyBFAData.setBlackImp(0);
    emptyBFAData.setWhiteImp(0);
    emptyBFAData.setEmg(0);
    emptyBFAData.setBatteryVoltage(0);
    emptyBFAData.setAlarmHigh(0);
    emptyBFAData.setAlarmLow(0);
    // ایجاد آرایه EEG خالی
    QVector<quint8> emptyEeg(100, 0);
    emptyBFAData.setEeg(emptyEeg);
    emptyBFAData.setTimestamp(SharedClockNowMs());
    // تشخیص علت ارسال heartbeat
    if(serial->isOpen()) {
      //  showStatusMessage(QString("Sending heartbeat packet - No data for %1 ms").arg(currentTime - _lastDataReceived));
    } else {
       // showStatusMessage("Sending heartbeat packet - Serial port disconnected");
    }
    Q_EMIT sendOutBFAData(emptyBFAData);
}
void BFA::dataAnalyst()
{
    uint8_t len= Qdata.dequeue();//Len =>0x7D
    if(checkSUM(len))
    {
        RepBfa myBFAData;

        uint8_t  d1_CSM = BFAPacket.dequeue();// CSM serial No
        uint8_t  d2_CSM = BFAPacket.dequeue();// CSM serial No
        uint8_t  d3_CSM = BFAPacket.dequeue();// CSM serial No
        uint8_t  d4_CSM = BFAPacket.dequeue();// CSM serial No
        uint32_t DataValueCSM = d1_CSM;
        DataValueCSM += d2_CSM<<8;
        DataValueCSM += d3_CSM<<16;
        DataValueCSM += d4_CSM<<24;
        myBFAData.setCsmSerialNo(DataValueCSM);


        myBFAData.setProtocolVersion(BFAPacket.dequeue());
        myBFAData.setCsiVersion(BFAPacket.dequeue());


        uint8_t  d1_DT = BFAPacket.dequeue();// Device Time
        uint8_t  d2_DT = BFAPacket.dequeue();// Device Time
        uint16_t DataValueDT = d1_DT;
        DataValueDT += d2_DT<<8;
        myBFAData.setDeviceTime(DataValueDT);

        myBFAData.setBlockStatus(BFAPacket.dequeue());
        myBFAData.setEventNumber(BFAPacket.dequeue());
        myBFAData.setEventType(BFAPacket.dequeue());
        myBFAData.setCsi(BFAPacket.dequeue());
        myBFAData.setBs(BFAPacket.dequeue());
        myBFAData.setSqi(BFAPacket.dequeue());
        myBFAData.setBlackImp(BFAPacket.dequeue());
        myBFAData.setWhiteImp(BFAPacket.dequeue());
        myBFAData.setEmg(BFAPacket.dequeue());
        myBFAData.setBatteryVoltage(BFAPacket.dequeue());
        BFAPacket.dequeue();//Reserved
        myBFAData.setAlarmHigh(BFAPacket.dequeue());
        myBFAData.setAlarmLow(BFAPacket.dequeue());
        BFAPacket.dequeue();//Reserved
        BFAPacket.dequeue();//Reserved
        BFAPacket.dequeue();//Reserved
        BFAPacket.dequeue();//Reserved

        QVector<quint8> eeg;
        for (int i=0;i<100;++i)
        {
            eeg.append(BFAPacket.dequeue());
        }
        myBFAData.setEeg(eeg);

        //  qDebug() <<"BFA: "<<BFAPacket.size ();

        myBFAData.setTimestamp(SharedClockNowMs());
        Q_EMIT sendOutBFAData(myBFAData);



    }else {
        showStatusMessage("CheckSum error");
        BFAPacket.clear();

    }



}

bool BFA::checkSUM(quint8 len)
{
    CRC_temp=0;
    quint8 temp;
    calc_crc(0x1);//CommandType
    calc_crc(len);// Len
    for(int i=0;i<125;++i)//DATA
    {
        temp = Qdata.dequeue();
        calc_crc(temp);
        BFAPacket.enqueue(temp);
    }

    qint16 CRC_Recv = (qint16)Qdata.dequeue();//CRC
    CRC_Recv |= (qint16)Qdata.dequeue()<<8;//CRC

    if(CRC_temp == CRC_Recv ){//EOM
        if(Qdata.dequeue() == 0xFE)
            return true;
        return false;
    }
    return false;
}

void BFA::calc_crc(quint8 Data)
{

    qint16 C = Data  , Inp=0;
    quint8 I_ctr;
    for (I_ctr = 0; I_ctr < 8; I_ctr++)
    {
        if ((((C & 0x0080) != 0) && ((CRC_temp & 0x8000) == 0)) ||
                (((C & 0x0080) == 0) && ((CRC_temp & 0x8000) != 0)))
        {
            Inp = 0x1021;
        }
        else
        {
            Inp = 0;
        }
        CRC_temp <<= 1;
        CRC_temp ^= Inp;
        C <<= 1;
    }

}

void BFA::simulatorBFA()
{
_BFASimulator.start ();
}
void BFA::getSimulatorBfaData(RepBfa value)
{
    value.setTimestamp(SharedClockNowMs());
    Q_EMIT sendOutBFAData(value);
}

// تنظیم فاصله زمانی heartbeat
void BFA::setHeartbeatInterval(int milliseconds)
{
    _heartbeatInterval = milliseconds;
    if(_heartbeatTimer->isActive()) {
        _heartbeatTimer->stop();
        _heartbeatTimer->start(_heartbeatInterval);
    }
}
// ارسال پکت تست به دستگاه
void BFA::sendTestPacket()
{
//    if(serial->isOpen()) {
//        // ارسال یک کامند ساده برای تست (بسته به پروتکل دستگاه شما)
//        QByteArray testCommand;
//        testCommand.append(0xFF); // SOM
//        testCommand.append(0x02); // Test command type
//        testCommand.append(0x00); // Length
//        testCommand.append(0xFE); // EOM
//        writeData(testCommand);
//        showStatusMessage("Sent test packet to device");
//    }
}
// بازنشانی وضعیت اتصال
void BFA::resetConnectionState()
{
    _lastDataReceived = QDateTime::currentMSecsSinceEpoch();
    showStatusMessage("Connection state reset");
}
// دریافت وضعیت جریان داده
bool BFA::isDataFlowing()
{
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    return (currentTime - _lastDataReceived) <= _connectionTimeout;
}
