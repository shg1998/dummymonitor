#include "smn.h"

SMN::SMN(QObject *parent) :
    QObject(parent)
{
    _working =false;
    _abort = false;

    seq = (char)0xb0;

    _CObject->ecg.Signal.resize (12);
}

SMN::~SMN()
{

}

void SMN::requestWork()
{
    mutex.lock();
    _working = true;
    _abort = false;
    qDebug()<<"Request worker start in Thread "<<thread()->currentThreadId();
    mutex.unlock();

    removeAll ();
    emit workRequested();
}

void SMN::abort()
{
    mutex.lock();
    if (_working) {
        _abort = true;
        qDebug()<<"Request worker aborting in Thread "<<thread()->currentThreadId();
    }
    mutex.unlock();
}

void SMN::getSMN_ECG(const CentralObject_ECG& value)
{
    mutex.lock();
    for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
        if(_CObject->ecg.Signal[i].size () < 4000){//overflow
            if(!value.Signal[i].isEmpty ())
                _CObject->ecg.Signal[i].append(value.Signal[i]);
        }
    }
    _CObject->ecg.heartRate = value.heartRate;
    _CObject->ecg.pvc = value.pvc;
    // _CObject->ecg.stValue.append (value.stValue);
    _CObject->ecg.gain = value.gain;
    _CObject->ecg.lead = value.lead;
    _CObject->ecg.filter = value.filter;
    _CObject->ecg.wire = value.wire;

    mutex.unlock();
}

void SMN::getSMN_SPO2(const CentralObject_SPO2& value)
{
    mutex.lock();
    if(_CObject->spo2.Signal.size () < 1000)//overflow
        _CObject->spo2.Signal.append (value.Signal);
    _CObject->spo2.spo2 = value.spo2;
    _CObject->spo2.pi = value.pi;
    _CObject->spo2.pr = value.pr;
    _CObject->spo2.pvi = value.pvi;
    mutex.unlock();
}

void SMN::getSMN_NIBP(const CentralObject_NIBP& value)
{
    mutex.lock();
    _CObject->nibp.dia = value.dia;
    _CObject->nibp.map = value.map;
    _CObject->nibp.sys = value.sys;
    mutex.unlock();

}

void SMN::getSMN_Resp(const CentralObject_RESP& value)
{
    mutex.lock();
    _CObject->resp.respRate = value.respRate;
    _CObject->resp.apnea = value.apnea;
    mutex.unlock();
}

void SMN::getSMN_TEMP(const CentralObject_TEMP& value)
{
    mutex.lock();
    _CObject->temp.t1 = value.t1;
    _CObject->temp.t2 = value.t2;
    mutex.unlock();
}

void SMN::getSMN_IBP(const CentralObject_IBP& value,int chanel)
{
    switch (chanel) {
    case 1:
        mutex.lock();
        _CObject->ibp1.dia = value.dia;
        _CObject->ibp1.map = value.map;
        _CObject->ibp1.sys = value.sys;
        mutex.unlock();
        break;
    case 2:
        mutex.lock();
        _CObject->ibp2.dia = value.dia;
        _CObject->ibp2.map = 9999;//value.map;
        _CObject->ibp2.sys = value.sys;
        mutex.unlock();
        break;
    case 3:
        mutex.lock();
        _CObject->ibp3.dia = value.dia;
        _CObject->ibp3.map = value.map;
        _CObject->ibp3.sys = value.sys;
        mutex.unlock();
        break;
    case 4:
        mutex.lock();
        _CObject->ibp4.dia = value.dia;
        _CObject->ibp4.map = value.map;
        _CObject->ibp4.sys = value.sys;
        mutex.unlock();
        break;
    }

}

void SMN::getSMN_ALARM(const CentralObject_Alarm& value)
{
    mutex.lock();
    _CObject->alarm.list = value.list;
    mutex.unlock();

}
QByteArray SMN::SMNPacket()
{
    //  mutex.lock();

    //  if(_CObject->ecg.Signal[_CObject->ecg.lead].length ()>= 800)
    {
        //  if(_CObject->spo2.Signal.length ()>= 200)
        {

            QByteArray datagram;

//            qDebug() << "ecg.Signal: "<<_CObject->spo2.Signal.length ()<<" : "<<_CObject->ecg.Signal[_CObject->ecg.lead].length ();

            HostToSmn_CheckSum=0;

//*** General

            //109
            QString  SubSystem = codeSMN(SMN_GENERAL_NUMBER_SUBSYSTEM,4)+"000102";
            datagram.append (QByteArray::fromHex(SubSystem.toUtf8()));

            //111
            QString  Sequence = codeSMN(SMN_GENERAL_COUNTER_TCP,4)+"000200";
            datagram.append (QByteArray::fromHex(Sequence.toUtf8()));
            datagram.append(seq);

            //102
            QString  ChannelNumber = codeSMN(SMN_GENERAL_CHANNEL_NUMBER,4)+"000101";
            datagram.append (QByteArray::fromHex(ChannelNumber.toUtf8()));


//*** Setting

            //214
            QString  SystemMode = codeSMN(SMN_SETTING_SYSTEM_MODE,4)+"000102";
            datagram.append (QByteArray::fromHex(SystemMode.toUtf8()));

            //202
            QString  DeviceModel = codeSMN(SMN_SETTING_DEVICE_MODEL,4)+"000129";
            datagram.append (QByteArray::fromHex(DeviceModel.toUtf8()));


            //213
            QString  Alarm = codeSMN(SMN_SETTING_ALARM_ONOFF,4)+"0003012C01";
            datagram.append (QByteArray::fromHex(Alarm.toUtf8()));

            //217
           // QString  AlarmCode = codeSMN(SMN_SETTING_ADJUSTED_ALARM,4)+"0003"+codeSMN(1,4)+codeSMN(3,2);
           // datagram.append (QByteArray::fromHex(AlarmCode.toUtf8()));



            if(!_CObject->alarm.list.isEmpty()){
                for (int i = 0; i < _CObject->alarm.list.count (); ++i) {

                    //217
                    QString  AlarmCode = codeSMN(SMN_SETTING_ADJUSTED_ALARM,4)+"0003"+codeSMN(_CObject->alarm.list[i][0],4)+codeSMN(_CObject->alarm.list[i][1],2);
                    datagram.append (QByteArray::fromHex(AlarmCode.toUtf8()));

                }
            }




            //223
            QString HRSource  = codeSMN(SMN_SETTING_HR_SOURCE,4)+"00020101";
            datagram.append (QByteArray::fromHex(HRSource.toUtf8()));


//*** Parameters

            //300 //0002270F
            QString  HR = codeSMN(SMN_PARAMETER_HR,4)+"0002"+codeSMN(_CObject->ecg.heartRate,4);
            datagram.append (QByteArray::fromHex(HR.toUtf8()));

            //326
            QString  PVC = codeSMN(SMN_PARAMETER_PVC,4)+"0001"+codeSMN(_CObject->ecg.pvc,2);
            datagram.append (QByteArray::fromHex(PVC.toUtf8()));

            //327
            QString  ST = codeSMN(SMN_PARAMETER_ST,4)+"0003320000";
            datagram.append (QByteArray::fromHex(ST.toUtf8()));

            //303
            QString  SPO2 = codeSMN(SMN_PARAMETER_SPO2,4)+"0001"+codeSMN(_CObject->spo2.spo2,2);
            datagram.append (QByteArray::fromHex(SPO2.toUtf8()));

            //301
            QString  PR = codeSMN(SMN_PARAMETER_PR,4)+"0002"+codeSMN(_CObject->spo2.pr,4);
            datagram.append (QByteArray::fromHex(PR.toUtf8()));

            //328
            QString PI  = codeSMN(SMN_PARAMETER_PI,4)+"0002"+codeSMN(_CObject->spo2.pi,4);
            datagram.append (QByteArray::fromHex(PI.toUtf8()));

            // qDebug() << "myPacket..."<<codeSMN(_SPO2->pvi);
            //329
            QString PVI  = codeSMN(SMN_PARAMETER_PVI,4)+"0001"+codeSMN(_CObject->spo2.pvi,2);
            datagram.append (QByteArray::fromHex(PVI.toUtf8()));


            //302
            QString  RR = codeSMN(SMN_PARAMETER_RR,4)+"0001"+codeSMN(_CObject->resp.respRate, 2);
            datagram.append (QByteArray::fromHex(RR.toUtf8()));


            //304
            QString  Temperature = codeSMN(SMN_PARAMETER_TEMPERATURE,4)+"0001"+codeSMN(_CObject->temp.t1,2);
            datagram.append (QByteArray::fromHex(Temperature.toUtf8()));

            //102
            ChannelNumber  = codeSMN(SMN_GENERAL_CHANNEL_NUMBER,4)+"000102";
            datagram.append (QByteArray::fromHex(ChannelNumber.toUtf8()));

            //304
            Temperature  = codeSMN(SMN_PARAMETER_TEMPERATURE,4)+"0001"+codeSMN(_CObject->temp.t2,2);
            datagram.append (QByteArray::fromHex(Temperature.toUtf8()));

            //1400
            QString IBP  = codeSMN(SMN_IBP_MODULE,4)+"0000";
            datagram.append (QByteArray::fromHex(IBP.toUtf8()));

            //102
            ChannelNumber  = codeSMN(SMN_GENERAL_CHANNEL_NUMBER,4)+"000101";
            datagram.append (QByteArray::fromHex(ChannelNumber.toUtf8()));

            //309
            QString IBPSys  = codeSMN(SMN_PARAMETER_IBP_SYS,4)+"0002"+codeSMN(_CObject->ibp1.sys,4);
            datagram.append (QByteArray::fromHex(IBPSys.toUtf8()));
            //qDebug() << "myPacket..."<<codeSMN(_CObject->ibp2.sys);
            //  qDebug() << "myPacket..."<<codeSMN(_CObject->ibp2.dia);
            //qDebug() << "myPacket..."<<codeSMN(_CObject->ibp2.map);
            //310
            QString IBPDia  = codeSMN(SMN_PARAMETER_IBP_DIA,4)+"0002"+codeSMN(_CObject->ibp1.dia,4);
            datagram.append (QByteArray::fromHex(IBPDia.toUtf8()));

            //311
            QString IBPMap  = codeSMN(SMN_PARAMETER_IBP_MAP,4)+"0002"+codeSMN(_CObject->ibp1.map,4);
            datagram.append (QByteArray::fromHex(IBPMap.toUtf8()));



            //102
            ChannelNumber   = codeSMN(SMN_GENERAL_CHANNEL_NUMBER,4)+"000102";
            datagram.append (QByteArray::fromHex(ChannelNumber.toUtf8()));

            //309
            IBPSys   = codeSMN(SMN_PARAMETER_IBP_SYS,4)+"0002"+codeSMN(_CObject->ibp2.sys,4);
            datagram.append (QByteArray::fromHex(IBPSys.toUtf8()));

            //310
            IBPDia   = codeSMN(SMN_PARAMETER_IBP_DIA,4)+"0002"+codeSMN(_CObject->ibp2.dia,4);
            datagram.append (QByteArray::fromHex(IBPDia.toUtf8()));

            //311
            IBPMap   = codeSMN(SMN_PARAMETER_IBP_MAP,4)+"0002"+codeSMN(_CObject->ibp2.map,4);
            datagram.append (QByteArray::fromHex(IBPMap.toUtf8()));


            //313
            QString EtCo2  = codeSMN(SMN_PARAMETER_ETCO2,4)+"0002FF00";
            datagram.append (QByteArray::fromHex(EtCo2.toUtf8()));

            //312
            QString  AWRR = codeSMN(SMN_PARAMETER_AWRR,4)+"0001FF";
            datagram.append (QByteArray::fromHex(AWRR.toUtf8()));

            //314
            QString  FiCo2 = codeSMN(SMN_PARAMETER_FICO2,4)+"0002FF00";
            datagram.append (QByteArray::fromHex(FiCo2.toUtf8()));



//*** Signals

            //401
            QString  SampleRate = codeSMN(SMN_SIGNAL_SAMPLE_RATE,4)+"000400C80000";
            datagram.append (QByteArray::fromHex(SampleRate.toUtf8()));

            //405
            QString  ULOSignal = codeSMN(SMN_SIGNAL_UPPER_LIMIT,4)+"000200FF";
            datagram.append (QByteArray::fromHex(ULOSignal.toUtf8()));

            //406
            QString LLOSignal  = codeSMN(SMN_SIGNAL_LOWER_LIMIT,4)+"00020000";
            datagram.append (QByteArray::fromHex(LLOSignal.toUtf8()));

            //407
            QString  NumberByteSignal = codeSMN(SMN_SIGNAL_SPECIFIES_NUMBER_BYTES,4)+"000101";
            datagram.append (QByteArray::fromHex(NumberByteSignal.toUtf8()));

            //408
         //    QString  ECGSignal = codeSMN(SMN_SIGNAL_ECG,4)+"00C87F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F";
            QString  ECGSignal = codeSMN(SMN_SIGNAL_ECG,4)+"00C8"+findBest(_CObject->ecg.Signal[_CObject->ecg.lead],100,4);
            datagram.append (QByteArray::fromHex(ECGSignal.toUtf8()));



            //401
            SampleRate   = codeSMN(SMN_SIGNAL_SAMPLE_RATE,4)+"000400320000";
            datagram.append (QByteArray::fromHex(SampleRate.toUtf8()));

            //405
            ULOSignal   = codeSMN(SMN_SIGNAL_UPPER_LIMIT,4)+"000200FF";
            datagram.append (QByteArray::fromHex(ULOSignal.toUtf8()));

            //406
            LLOSignal   = codeSMN(SMN_SIGNAL_LOWER_LIMIT,4)+"00020000";
            datagram.append (QByteArray::fromHex(LLOSignal.toUtf8()));

            //407
            NumberByteSignal   = codeSMN(SMN_SIGNAL_SPECIFIES_NUMBER_BYTES,4)+"000101";
            datagram.append (QByteArray::fromHex(NumberByteSignal.toUtf8()));

            //409
            QString RespSignal  = codeSMN(SMN_SIGNAL_RESP,4)+"00327F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F7F";
            datagram.append (QByteArray::fromHex(RespSignal.toUtf8()));



            //401
            SampleRate   = codeSMN(SMN_SIGNAL_SAMPLE_RATE,4)+"000400640000";
            datagram.append (QByteArray::fromHex(SampleRate.toUtf8()));

            //405
            ULOSignal   = codeSMN(SMN_SIGNAL_UPPER_LIMIT,4)+"000200FF";
            datagram.append (QByteArray::fromHex(ULOSignal.toUtf8()));

            //406
            LLOSignal   = codeSMN(SMN_SIGNAL_LOWER_LIMIT,4)+"00020000";
            datagram.append (QByteArray::fromHex(LLOSignal.toUtf8()));
            //407
            NumberByteSignal   = codeSMN(SMN_SIGNAL_SPECIFIES_NUMBER_BYTES,4)+"000101";
            datagram.append (QByteArray::fromHex(NumberByteSignal.toUtf8()));
            //410
            QString Spo2Signal  = codeSMN(SMN_SIGNAL_SPO2,4)+"0064"+findBest(_CObject->spo2.Signal,50,2);
            datagram.append (QByteArray::fromHex(Spo2Signal.toUtf8()));

            //332
            QString Spmet  = codeSMN(SMN_PARAMETER_SPMET,4)+"0002FF00";
            datagram.append (QByteArray::fromHex(Spmet.toUtf8()));

            //331
            QString Spco  = codeSMN(SMN_PARAMETER_SPCO,4)+"0002FF00";
            datagram.append (QByteArray::fromHex(Spco.toUtf8()));

            //330
            QString  Spoc = codeSMN(SMN_PARAMETER_SPOC,4)+"0002FF00";
            datagram.append (QByteArray::fromHex(Spoc.toUtf8()));

            //333
            QString Sphb  = codeSMN(SMN_PARAMETER_SPHB,4)+"0002FF00";
            datagram.append (QByteArray::fromHex(Sphb.toUtf8()));



            //102
            ChannelNumber   = codeSMN(SMN_GENERAL_CHANNEL_NUMBER,4)+"000101";
            datagram.append (QByteArray::fromHex(ChannelNumber.toUtf8()));



            //401
            SampleRate   = codeSMN(SMN_SIGNAL_SAMPLE_RATE,4)+"000400640000";
            datagram.append (QByteArray::fromHex(SampleRate.toUtf8()));

            //405
            ULOSignal   = codeSMN(SMN_SIGNAL_UPPER_LIMIT,4)+"000200FA";
            datagram.append (QByteArray::fromHex(ULOSignal.toUtf8()));

            //406
            LLOSignal   = codeSMN(SMN_SIGNAL_LOWER_LIMIT,4)+"0002FFE2";
            datagram.append (QByteArray::fromHex(LLOSignal.toUtf8()));

            //407
            NumberByteSignal  = codeSMN(SMN_SIGNAL_SPECIFIES_NUMBER_BYTES,4)+"000102";
            datagram.append (QByteArray::fromHex(NumberByteSignal.toUtf8()));



            //411
            QString IBpSignal  = codeSMN(SMN_SIGNAL_IBP,4)+"00C8FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF";
            datagram.append (QByteArray::fromHex(IBpSignal.toUtf8()));





            //411
            IBpSignal   = codeSMN(SMN_SIGNAL_IBP,4)+"00C8FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF";
            datagram.append (QByteArray::fromHex(IBpSignal.toUtf8()));



            //401
            SampleRate   = codeSMN(SMN_SIGNAL_SAMPLE_RATE,4)+"000400320000";
            datagram.append (QByteArray::fromHex(SampleRate.toUtf8()));

            //405
            ULOSignal   = codeSMN(SMN_SIGNAL_UPPER_LIMIT,4)+"000200FF";
            datagram.append (QByteArray::fromHex(ULOSignal.toUtf8()));

            //406
            LLOSignal   = codeSMN(SMN_SIGNAL_LOWER_LIMIT,4)+"00020000";
            datagram.append (QByteArray::fromHex(LLOSignal.toUtf8()));

            //407
            NumberByteSignal   = codeSMN(SMN_SIGNAL_SPECIFIES_NUMBER_BYTES,4)+"000101";
            datagram.append (QByteArray::fromHex(NumberByteSignal.toUtf8()));

            //412
            QString  Co2Signal = codeSMN(SMN_SIGNAL_CO2,4)+"00320000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
            datagram.append (QByteArray::fromHex(Co2Signal.toUtf8()));







//*** Alarms (500-525)

            //500
            QString  HRAlarm = codeSMN(SMN_ALARM_HR,4)+"00029632";
            datagram.append (QByteArray::fromHex(HRAlarm.toUtf8()));

//*** Units (600-620)

//*** ECG Module (1000-1036)

            //1000
            QString ECG  = codeSMN(SMN_ECG_MODULE,4)+"0000";
            datagram.append (QByteArray::fromHex(ECG.toUtf8()));

            //1001
            QString  EcgLead = codeSMN(SMN_ECG_LEAD,4)+"0001"+codeSMN(_CObject->ecg.lead+1,2);
            datagram.append (QByteArray::fromHex(EcgLead.toUtf8()));

            //1002
            QString EcgFilter  = codeSMN(SMN_ECG_FILTER,4)+"0001"+codeSMN(_CObject->ecg.filter,2);
            datagram.append (QByteArray::fromHex(EcgFilter.toUtf8()));

            //1003
            QString ECgGain  = codeSMN(SMN_ECG_GAIN,4)+"0001"+codeSMN(_CObject->ecg.gain,2);
            datagram.append (QByteArray::fromHex(ECgGain.toUtf8()));

            //1007
            QString EcgGainAuto  = codeSMN(SMN_ECG_GAIN_AUTO,4)+"0001"+codeSMN(_CObject->ecg.gain,2);
            datagram.append (QByteArray::fromHex(EcgGainAuto.toUtf8()));

            //1036
            QString EcgLeadType  = codeSMN(SMN_ECG_LEADTYPE,4)+"0001"+codeSMN(_CObject->ecg.wire,2);
            datagram.append (QByteArray::fromHex(EcgLeadType.toUtf8()));

//*** Spo2 Module (1100-1113)

            //1100
            QString Spo2Module  = codeSMN(SMN_SPO2_MODULE,4)+"0000";
            datagram.append (QByteArray::fromHex(Spo2Module.toUtf8()));

//*** Resp Module (1200-1204)

            //1200
            QString RespModule  = codeSMN(SMN_RESP_MODULE,4)+"0000";
            datagram.append (QByteArray::fromHex(RespModule.toUtf8()));

//*** Temp Module (1300-1300)

            //1300
            QString  Temp = codeSMN(SMN_TEMP_MODULE,4)+"0000";
            datagram.append (QByteArray::fromHex(Temp.toUtf8()));

//*** IBP Module (1400-1408)

            //1400
            QString IBPModule  = codeSMN(SMN_IBP_MODULE,4)+"0000";
            datagram.append (QByteArray::fromHex(IBPModule.toUtf8()));

            //1401
            QString IBPZero  = codeSMN(SMN_IBP_ZERO,4)+"00027FFF";
            datagram.append (QByteArray::fromHex(IBPZero.toUtf8()));

            //1402
            QString IBPCof  = codeSMN(SMN_IBP_COF,4)+"000164";
            datagram.append (QByteArray::fromHex(IBPCof.toUtf8()));

            //1403
            QString IBPLabel  = codeSMN(SMN_IBP_LABEL,4)+"000100";
            datagram.append (QByteArray::fromHex(IBPLabel.toUtf8()));

            //1401
          //  IBPZero   = codeSMN(SMN_IBP_ZERO,4)+"00027FFF";
          //  datagram.append (QByteArray::fromHex(IBPZero.toUtf8()));

            //1402
          //  IBPCof   = codeSMN(SMN_IBP_COF,4)+"000164";
           // datagram.append (QByteArray::fromHex(IBPCof.toUtf8()));

            //1404
            QString  IBPScale = codeSMN(SMN_IBP_SCALE,4)+"0005FFEC00C800";
            datagram.append (QByteArray::fromHex(IBPScale.toUtf8()));

            //1404
           // IBPScale   = codeSMN(SMN_IBP_SCALE,4)+"0005FFEC00C800";
           // datagram.append (QByteArray::fromHex(IBPScale.toUtf8()));



//*** Co2 Module (1500-1513)

            //1500
            QString  CoModule = codeSMN(SMN_CO2_MODULE,4)+"0000";
            datagram.append (QByteArray::fromHex(CoModule.toUtf8()));

            //1501
            QString  Co2Scale = codeSMN(SMN_CO2_SCALE,4)+"00020000";
            datagram.append (QByteArray::fromHex(Co2Scale.toUtf8()));

//*** ST Module (1550-1551)

//*** Arrhythmia Module (1600-1619)

//*** ST Module (1700-1705)

//*** NIBP Module (1800-1802)

//*** Recorder Module (1900-1903)

//*** BFI Module (2000-2002)

//*** Bed to Bed (2000-2002)

            //3000
            QString BedtoBed  = codeSMN(SMN_BEDTOBED_LEN,4)+"0001FF";
            datagram.append (QByteArray::fromHex(BedtoBed.toUtf8()));


            //END
            QString  END = "FFFF0000";
            datagram.append (QByteArray::fromHex(END.toUtf8()));

            // qDebug()<<datagram.length ();


            //Header *******************
            QString  Header = "55AA0099";
            //110 => len
            QString  LenTcp = codeSMN(SMN_GENERAL_LENGTH_TCP,4)+"0002"+codeSMN(datagram.length()+10,4);//+10 => Header(4)+LenTcp(6)

            datagram.push_front (QByteArray::fromHex(Header.toUtf8()) + QByteArray::fromHex(LenTcp.toUtf8()));


            seq +=0x01;



            //mutex.unlock();

            //  emit valueChanged(datagram);
            //  remove();

            return datagram;
        }
    }

    //  return 0;
}


void SMN::doWork()
{

    qDebug()<<"Starting worker process in Thread "<<thread()->currentThreadId();

    for (;;) {

        // Checks if the process should be aborted
        mutex.lock();
        bool abort = _abort;
        mutex.unlock();

        if (abort) {
            qDebug()<<"Aborting worker process in Thread "<<thread()->currentThreadId();
            break;
        }

        // This will stupidly wait 1 sec doing nothing...
        QEventLoop loop;
        QTimer::singleShot(20, &loop, SLOT(quit()));
        loop.exec();

        // Once we're done waiting, value is updated
        // qDebug() << "Task done"<<_ECG.heartRate;
        if(_CObject->ecg.Signal[_CObject->ecg.lead].length ()>= 800){
          //  if(_CObject->spo2.Signal.length ()>= 200){

                // QByteArray value = SMNPacket();
                emit valueChanged(SMNPacket());

                remove();
          //  }
        }


    }
    mutex.lock();
    _working = false;
    mutex.unlock();
    qDebug()<<"Worker process finished in Thread "<<thread()->currentThreadId();
    emit finished();


}


QString SMN::codeSMN(int Dec,int count)
{
    QString hex = QString::number( Dec, 16 );
    if(hex.size()<count)
        hex = QString(count-hex.size(), '0')+hex;
    return hex;
}
void SMN::writetoFile(const QString &data){
    QFile file("/root/Spo2Central.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                   QFile::Text))
    {
        //  showStatusMessage("Could not open file for writing",0);
        qDebug()<<  "Could not open file for writing";
        return;
    }else {
        // showStatusMessage("writetoFile",MSGINFO);
        qDebug() << "writetoFile";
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

QString SMN::hex(int Dec)
{
    if(Dec == 0)
        return "FF";

    QString hex = QString::number( Dec, 16 );
    if(hex.size()<2)
        hex = QString(2-hex.size(), '0')+hex;
    return hex;
}

void SMN::remove()
{
    //  mutex.lock();
    //qDebug() <<"remove ECG";
    for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
        if(_CObject->ecg.Signal[i].size () >= 400){
            _CObject->ecg.Signal[i].remove(0,400);
        }else {
            qDebug() <<"remove ECG Error";
        }
    }
    // qDebug()<<"remove spo2: ";
    if(_CObject->spo2.Signal.size () >= 100)
        _CObject->spo2.Signal.remove (0,100);

    //  mutex.unlock();

}

void SMN::removeAll()
{
    mutex.lock();
    //qDebug() <<"remove ECG";
    for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
        _CObject->ecg.Signal[i].clear();
    }
    _CObject->spo2.Signal.clear();

    mutex.unlock();
}

