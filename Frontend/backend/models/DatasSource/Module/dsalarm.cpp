#include "dsalarm.h"

using namespace EnumALARM;
auto IS_REP_VALID = [](const auto &instance, const std::function<void()> &process) {
    if (instance.timestamp() > 0) {
        process();
    }
};


void DSAlarm::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == timerId) {
        m_isReady=!m_isReady;
        emit triggered (m_isReady);
    }
}

DSAlarm::DSAlarm(QObject *parent)
    : QObject(parent)
{
    m_isReady=false;
    m_alarmEcgSetting.setEnable(Helper::initQMap<bool>(ALARM_ECG_ITEM_SETTING_NUM_SIZE, false));
    m_alarmSpo2Setting.setEnable(Helper::initQMap<bool>(ALARM_SPO2_ITEM_SETTING_NUM_SIZE, false));
    m_alarmRespSetting.setEnable(Helper::initQMap<bool>(ALARM_RESP_ITEM_SETTING_NUM_SIZE, false));
    m_alarmIbp1Setting.setEnable(Helper::initQMap<bool>(ALARM_IBP_ITEM_SETTING_NUM_SIZE, false));
    m_alarmNibpSetting.setEnable(Helper::initQMap<bool>(ALARM_NIBP_ITEM_SETTING_NUM_SIZE, false));
    m_alarmTempSetting.setEnable(Helper::initQMap<bool>(ALARM_TEMP_ITEM_SETTING_NUM_SIZE, false));

    m_alarmEcgSetting.setLevel (Helper::initQMap<int>(ALARM_ECG_ITEM_SETTING_NUM_SIZE, 1));
    m_alarmSpo2Setting.setLevel(Helper::initQMap<int>(ALARM_SPO2_ITEM_SETTING_NUM_SIZE, 1));
    m_alarmRespSetting.setLevel(Helper::initQMap<int>(ALARM_RESP_ITEM_SETTING_NUM_SIZE, 1));
    m_alarmIbp1Setting.setLevel(Helper::initQMap<int>(ALARM_IBP_ITEM_SETTING_NUM_SIZE, 1));
    m_alarmNibpSetting.setLevel(Helper::initQMap<int>(ALARM_NIBP_ITEM_SETTING_NUM_SIZE, 1));
    m_alarmTempSetting.setLevel(Helper::initQMap<int>(ALARM_TEMP_ITEM_SETTING_NUM_SIZE, 1));

    timerId = startTimer(1010);

     m_initialActiveAlarmEmitted = false;
}

DSAlarm::~DSAlarm() {}

void DSAlarm::getAlarmResult(RepAlarmResult value)
{
    m_listActive.clear();
    setIsAlarmPause (value.isPauseButton ());

    QList<QVariant> loop, box1, box2, box3, box4, technicals, physiologicals;
    QMap<int, QMap<int, QVariant>> activeMap;

    if (!value.activeAlarm().isEmpty()) {
        const QList<QMap<int, QVariant>> alarmBox = value.boxItem();
        const QList<QMap<int, QVariant>> alarms = value.activeAlarm();
        for (const QMap<int, QVariant> &alarm : alarms) {
            int condition_index = alarm.value(ALARM_PARAM_CONDITION_INDEX).toInt();
            activeMap.insert(condition_index, alarm);


            QVariantMap alarmItem;
            alarmItem["condition"] = condition_index;
            alarmItem["text"] = alarm.value(ALARM_PARAM_TEXT).toString ();
            alarmItem["level"] = alarm.value(ALARM_PARAM_LEVEL);
            alarmItem["color"] = alarm.value(ALARM_PARAM_COLOR);
            alarmItem["time"] = alarm.value(ALARM_PARAM_END_TIME);
            alarmItem["ack"] = alarm.value(ALARM_PARAM_ACKNOWLEDGED);

            if (condition_index >= ALARM_CONDITIONS_TECH_START && condition_index < ALARM_CONDITIONS_TECH_END)
            {
                technicals.append(alarmItem);
            }
            else if (condition_index >= ALARM_CONDITIONS_PHYS_START && condition_index < ALARM_CONDITIONS_PHYS_END)
            {
                physiologicals.append(alarmItem);
            }
        }
        loop = alarmBox.value(ALARM_BOX_LOOP).values();
        box1 = alarmBox.value(ALARM_BOX_1).values();
        box2 = alarmBox.value(ALARM_BOX_2).values();
        box3 = alarmBox.value(ALARM_BOX_3).values();
        box4 = alarmBox.value(ALARM_BOX_4).values();



    }
    std::sort(technicals.begin(), technicals.end(), [](const QVariant &a, const QVariant &b) {
        return a.toMap().value("text").toString() < b.toMap().value("text").toString();
    });
    std::sort(physiologicals.begin(), physiologicals.end(), [](const QVariant &a, const QVariant &b) {
        return a.toMap().value("text").toString() < b.toMap().value("text").toString();
    });


    if (m_listActive != activeMap)
    {
        m_listActive = std::move(activeMap);
        m_initialActiveAlarmEmitted = false;
        emit activeAlarmChanged();
    }else if (!m_initialActiveAlarmEmitted) {
        m_initialActiveAlarmEmitted = true;
        emit activeAlarmChanged();
    }

    m_boxLoop = loop;
    setBox1(box1);
    setBox2(box2);
    setBox3(box3);
    setBox4(box4);

    if (m_listTechnicals != technicals) {
        m_listTechnicals = technicals;
        emit technicalsChanged();
    }

    if (m_listPhysiologicals != physiologicals) {
        m_listPhysiologicals = physiologicals;
        emit physiologicalsChanged();
    }

    if(_pauseIcon !=  value.pauseIcon ()){
        _pauseIcon = value.pauseIcon ();
        emit pauseIconChanged(_pauseIcon);
    }

}

void DSAlarm::getEcgAlarmSetting(RepAlarmEcgSetting value)
{
   // qDebug()<<"RepAlarmEcgSetting";
   // qDebug()<<value.level ();
    m_alarmEcgSetting = value;
    emit_alarmEcgSetting ();
}


//QVariantMap DSAlarm::getAlarmObject(const int key) const
//{
//    QVariantMap alarm;
//    alarm.insert("ALARM_PARAM_ENABLED", false);
//    alarm.insert("ALARM_PARAM_LEVEL", -1);
//    alarm.insert("ALARM_PARAM_ACKNOWLEDGED", ACKNOWLEDGED_NONE);
//    alarm.insert("ALARM_PARAM_BLINK", false);


//    if(!m_listActive.isEmpty ()){

//        if (m_listActive.contains(key)) {
//            QMap<int, QVariant> active_alarm = m_listActive.value(key);
//            alarm.insert("ALARM_PARAM_ENABLED",
//                         true);
//            alarm.insert("ALARM_PARAM_LEVEL", active_alarm.value(ALARM_PARAM_LEVEL).toInt ());
//            alarm.insert("ALARM_PARAM_ACKNOWLEDGED", active_alarm.value(ALARM_PARAM_ACKNOWLEDGED)/*.toBool ()*/);
//            alarm.insert("ALARM_PARAM_BLINK", active_alarm.value(ALARM_PARAM_BLINK).toBool ());
//        }
//    }
//    return alarm;
//}
bool DSAlarm::alarmEnabled(int key) const
{
    return m_listActive.contains(key);
}

bool DSAlarm::alarmBlink(int key) const
{
    auto it = m_listActive.find(key);

    if (it == m_listActive.end())
        return false;

    return it.value().value(ALARM_PARAM_BLINK).toBool();
}

int DSAlarm::alarmLevel(int key) const
{
    auto it = m_listActive.find(key);

    if (it == m_listActive.end())
        return -1;

    return it.value().value(ALARM_PARAM_LEVEL).toInt();
}
//int DSAlarm::alarmAcknowledged(int key) const
//{
//    auto it = m_listActive.find(key);

//    if (it == m_listActive.end())
//        return ACKNOWLEDGED_NONE;

//    return it.value().value(ALARM_PARAM_ACKNOWLEDGED).toInt();
//}



void DSAlarm::setTempEnable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmTempSetting.enable();
    lastValue[key] = value;
    m_alarmTempSetting.setEnable(lastValue);
    emit tempEnableChanged(lastValue);
}

bool DSAlarm::getTempEnable(int key)
{
    QMap<int, bool> lastValue = m_alarmTempSetting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setEcgEnable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmEcgSetting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmEcgSetting.setEnable(lastValue);
        emit ecgEnableChanged(lastValue);
    }
}

bool DSAlarm::getEcgEnable(int key)
{
    QMap<int, bool> lastValue = m_alarmEcgSetting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setSpo2Enable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmSpo2Setting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmSpo2Setting.setEnable(lastValue);
        emit spo2EnableChanged(lastValue);
    }
}

bool DSAlarm::getSpo2Enable(int key)
{
    QMap<int, bool> lastValue = m_alarmSpo2Setting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setIbp1Enable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmIbp1Setting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmIbp1Setting.setEnable(lastValue);
        emit ibp1EnableChanged(lastValue);
    }
}

bool DSAlarm::getIbp1Enable(int key)
{
    QMap<int, bool> lastValue = m_alarmIbp1Setting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setIbp2Enable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmIbp2Setting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmIbp2Setting.setEnable(lastValue);
        emit ibp2EnableChanged(lastValue);
    }
}

bool DSAlarm::getIbp2Enable(int key)
{
    QMap<int, bool> lastValue = m_alarmIbp2Setting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setGasEnable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmGasSetting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmGasSetting.setEnable(lastValue);
        emit gasEnableChanged(lastValue);
    }
}

bool DSAlarm::getGasEnable(int key)
{
    QMap<int, bool> lastValue = m_alarmGasSetting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setBfaEnable(int key, bool value)
{

    QMap<int, bool> lastValue = m_alarmBfaSetting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmBfaSetting.setEnable(lastValue);
        emit bfaEnableChanged(lastValue);
    }

}

bool DSAlarm::getBfaEnable(int key)
{

    QMap<int, bool> lastValue = m_alarmBfaSetting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setNibpEnable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmNibpSetting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmNibpSetting.setEnable(lastValue);
        emit nibpEnableChanged(lastValue);
    }
}

bool DSAlarm::getNibpEnable(int key)
{
    QMap<int, bool> lastValue = m_alarmNibpSetting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}

void DSAlarm::setRespEnable(int key, bool value)
{
    QMap<int, bool> lastValue = m_alarmRespSetting.enable();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmRespSetting.setEnable(lastValue);
        emit respEnableChanged(lastValue);
    }
}

bool DSAlarm::getRespEnable(int key)
{
    QMap<int, bool> lastValue = m_alarmRespSetting.enable();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return false;
    }
}



void DSAlarm::setRespLevel(int key, int value)
{
    QMap<int, int> lastValue = m_alarmRespSetting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmRespSetting.setLevel(lastValue);
        // emit respLevelChanged(lastValue);
    }
}


void DSAlarm::setTempLevel(int key, int value)
{
    QMap<int, int> lastValue = m_alarmTempSetting.level();
    lastValue[key] = value;
    m_alarmTempSetting.setLevel(lastValue);
    // emit tempLevelChanged(lastValue);
}

void DSAlarm::setEcgLevel(int key, int value)
{
    QMap<int, int> lastValue = m_alarmEcgSetting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmEcgSetting.setLevel(lastValue);
        //  emit ecgLevelChanged(lastValue);
    }
}
int DSAlarm::getEcgLevel(int key)
{
    QMap<int, int> lastValue = m_alarmEcgSetting.level();
    if (lastValue.contains(key)) {
        return lastValue[key];
    } else {
        return 0;
    }
}

void DSAlarm::setEcgStLimit(int key, float high, float low)
{
    QMap<int, float> lastHigh = m_alarmEcgSetting.stLimitHigh();
    QMap<int, float> lastLow  = m_alarmEcgSetting.stLimitLow();
    lastHigh[key] = high;
    lastLow[key]  = low;
    m_alarmEcgSetting.setStLimitHigh(lastHigh);
    m_alarmEcgSetting.setStLimitLow(lastLow);
}

void DSAlarm::setSpo2Level(int key, int value)
{
    QMap<int, int> lastValue = m_alarmSpo2Setting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmSpo2Setting.setLevel(lastValue);
        //  emit spo2LevelChanged(lastValue);
    }
}


void DSAlarm::setIbp1Level(int key, int value)
{
    QMap<int, int> lastValue = m_alarmIbp1Setting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmIbp1Setting.setLevel(lastValue);
        //  emit ibp1LevelChanged(lastValue);
    }
}

void DSAlarm::setIbp2Level(int key, int value)
{
    QMap<int, int> lastValue = m_alarmIbp2Setting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmIbp2Setting.setLevel(lastValue);
        //  emit ibp1LevelChanged(lastValue);
    }
}

void DSAlarm::setGasLevel(int key, int value)
{
    QMap<int, int> lastValue = m_alarmGasSetting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmGasSetting.setLevel(lastValue);
        //  emit ibp1LevelChanged(lastValue);
    }
}

void DSAlarm::setBfaLevel(int key, int value)
{

    QMap<int, int> lastValue = m_alarmBfaSetting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmBfaSetting.setLevel(lastValue);
        //  emit ibp1LevelChanged(lastValue);
    }
}

void DSAlarm::setNibpLevel(int key, int value)
{
    QMap<int, int> lastValue = m_alarmNibpSetting.level();
    if (value != lastValue[key]) {
        lastValue[key] = value;
        m_alarmNibpSetting.setLevel(lastValue);
        //  emit ibp1LevelChanged(lastValue);
    }
}
























QList<QVariant> DSAlarm::box1() const
{
    return m_box1;
}

void DSAlarm::setBox1(const QList<QVariant> &newBox1)
{
    if (m_box1 == newBox1)
        return;
    m_box1 = newBox1;
    emit box1Changed();
}

QList<QVariant> DSAlarm::box2() const
{
    return m_box2;
}

void DSAlarm::setBox2(const QList<QVariant> &newBox2)
{
    if (m_box2 == newBox2)
        return;
    m_box2 = newBox2;
    emit box2Changed();
}

QList<QVariant> DSAlarm::box3() const
{
    return m_box3;
}

void DSAlarm::setBox3(const QList<QVariant> &newBox3)
{
    if (m_box3 == newBox3)
        return;
    m_box3 = newBox3;
    emit box3Changed();
}

QList<QVariant> DSAlarm::box4() const
{
    return m_box4;
}

void DSAlarm::setBox4(const QList<QVariant> &newBox4)
{
    if (m_box4 == newBox4)
        return;
    m_box4 = newBox4;
    emit box4Changed();
}

QList<QVariant> DSAlarm::boxLoop() const
{
    return m_boxLoop;
}

void DSAlarm::iconUpdate()
{
    emit pauseIconChanged(-1);
}
