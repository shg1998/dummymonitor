#ifndef DSALARM_H
#define DSALARM_H

#include <QDateTime>
#include <QMetaEnum>

#include <QQmlPropertyMap>
#include <QSharedPointer>
#include <QStringList>
#include <QtConcurrent>
#include <QtCore/QObject>
#include "enumeration/ealarm.h"
#include "enumeration/eecg.h"
#include "extra/propertyhelper.h"
#include "rep_ipcGlobal_merged.h"
#include "types.h"
#include <functional>
#include <qjsonobject.h>
#include "extra/qconst.h"

using namespace std::chrono;
using namespace EnumALARM;


class Helper : public QObject
{
    Q_OBJECT


public:
    static QStringList filter(const QString &searchText)
    {
        QStringList matches;
        const QMetaObject &mo = Helper::staticMetaObject;
        QMetaEnum metaEnum = QMetaEnum::fromType<EnumALARM::ALARM_CONDITIONS>();
        for (int i = 0; i < metaEnum.keyCount(); ++i) {
            QString key(metaEnum.key(i));
            if (key.contains(searchText, Qt::CaseInsensitive)) {
                matches.append(key);
            }
        }
        return matches;
    }

    static QString getConditionName(const EnumALARM::ALARM_CONDITIONS condition)
    {
        const QString result =QMetaEnum::fromType<EnumALARM::ALARM_CONDITIONS>().valueToKey(condition);
        return result;
    }
    static QString getConditionName(const int index)
    {
        const QString result=QMetaEnum::fromType<EnumALARM::ALARM_CONDITIONS>().valueToKey(index);
        return result;
    }

    static QString getAttributesName(const EnumALARM::ALARM_PARAM param)
    {
        const QString result=QMetaEnum::fromType<EnumALARM::ALARM_PARAM>().valueToKey(param);
        return result;
    }

    static QString getAttributesName(const int index)
    {
        const QString result=QMetaEnum::fromType<EnumALARM::ALARM_PARAM>().valueToKey(index);
        return result;
    }


    static QList<QMap<QString, QVariant>> convertKeysToQString(
        const QList<QMap<int, QVariant>> &maps,
        std::function<QMap<QString, QVariant>(const QMap<int, QVariant> &)> convert)
    {
        QList<QMap<QString, QVariant>> newMaps;
        for (const QMap<int, QVariant> &map : maps) {
            newMaps.append(convert(map));
        }
        return newMaps;
    }
    template<typename T>
    static QMap<int, T> initQMap(int count, const T &defaultValue)
    {
        QMap<int, T> map;
        for (int key = 0; key < count; ++key) {
            map.insert(key, defaultValue);
        }
        return map;
    }

    template<typename T>
    static QList<T> initQList(int count, const T &defaultValue)
    {
        QList<T> list;
        for (int key = 0; key < count; ++key) {
            list.insert(key, defaultValue);
        }
        return list;
    }
};


class DSAlarm : public QObject
{
    Q_OBJECT

    REP_PROPERTY(RepAlarmEcgSetting, alarmEcgSetting, AlarmEcgSetting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmNibpSetting, alarmNibpSetting, AlarmNibpSetting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmRespSetting, alarmRespSetting, AlarmRespSetting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmTempSetting, alarmTempSetting, AlarmTempSetting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmSpo2Setting, alarmSpo2Setting, AlarmSpo2Setting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmIbpSetting, alarmIbp1Setting, AlarmIbp1Setting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmIbpSetting, alarmIbp2Setting, AlarmIbp2Setting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmIbpSetting, alarmIbp3Setting, AlarmIbp3Setting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmIbpSetting, alarmIbp4Setting, AlarmIbp4Setting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmGasSetting, alarmGasSetting, AlarmGasSetting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmBfaSetting, alarmBfaSetting, AlarmBfaSetting, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmResult, alarmResult, AlarmResult, MANUAL_EMIT)
    REP_PROPERTY(RepAlarmSetting, alarmSetting, AlarmSetting, AUTO_EMIT)
    AUTO_PROPERTY(bool, isAlarmPause, IsAlarmPause)


    Q_PROPERTY(QList<QVariant> boxLoop READ boxLoop CONSTANT)
    Q_PROPERTY(QList<QVariant> box1 READ box1 WRITE setBox1 NOTIFY box1Changed FINAL)
    Q_PROPERTY(QList<QVariant> box2 READ box2 WRITE setBox2 NOTIFY box2Changed FINAL)
    Q_PROPERTY(QList<QVariant> box3 READ box3 WRITE setBox3 NOTIFY box3Changed FINAL)
    Q_PROPERTY(QList<QVariant> box4 READ box4 WRITE setBox4 NOTIFY box4Changed FINAL)
    Q_PROPERTY(QList<QVariant> technicals READ technicals NOTIFY technicalsChanged)
    Q_PROPERTY(QList<QVariant> physiologicals READ physiologicals NOTIFY physiologicalsChanged)

    QML_EMIT(RepAlarmEcgSetting, alarmEcgSetting)
    QML_EMIT(RepAlarmNibpSetting, alarmNibpSetting)
    QML_EMIT(RepAlarmRespSetting, alarmRespSetting)
    QML_EMIT(RepAlarmTempSetting, alarmTempSetting)
    QML_EMIT(RepAlarmSpo2Setting, alarmSpo2Setting)
    QML_EMIT(RepAlarmIbpSetting, alarmIbp1Setting)
    QML_EMIT(RepAlarmIbpSetting, alarmIbp2Setting)
    QML_EMIT(RepAlarmIbpSetting, alarmIbp3Setting)
    QML_EMIT(RepAlarmIbpSetting, alarmIbp4Setting)
    QML_EMIT(RepAlarmGasSetting, alarmGasSetting)
    QML_EMIT(RepAlarmBfaSetting, alarmBfaSetting)

public:
    DSAlarm(QObject *parent = nullptr);
    ~DSAlarm();

    Q_INVOKABLE void setTempEnable(int key, bool value);
    Q_INVOKABLE bool getTempEnable(int key);

    Q_INVOKABLE void setEcgEnable(int key, bool value);
    Q_INVOKABLE bool getEcgEnable(int key);

    Q_INVOKABLE void setSpo2Enable(int key, bool value);
    Q_INVOKABLE bool getSpo2Enable(int key);

    Q_INVOKABLE void setNibpEnable(int key, bool value);
    Q_INVOKABLE bool getNibpEnable(int key);

    Q_INVOKABLE void setRespEnable(int key, bool value);
    Q_INVOKABLE bool getRespEnable(int key);

    Q_INVOKABLE void setIbp1Enable(int key, bool value);
    Q_INVOKABLE bool getIbp1Enable(int key);

    Q_INVOKABLE void setIbp2Enable(int key, bool value);
    Q_INVOKABLE bool getIbp2Enable(int key);

    Q_INVOKABLE void setGasEnable(int key, bool value);
    Q_INVOKABLE bool getGasEnable(int key);

    Q_INVOKABLE void setBfaEnable(int key, bool value);
    Q_INVOKABLE bool getBfaEnable(int key);


    Q_INVOKABLE void setTempLevel(int key, int value);
    Q_INVOKABLE void setEcgLevel(int key, int value);
    Q_INVOKABLE int  getEcgLevel(int key);
    Q_INVOKABLE void setEcgStLimit(int key, float high, float low);
    Q_INVOKABLE void setSpo2Level(int key, int value);
    Q_INVOKABLE void setNibpLevel(int key, int value);
    Q_INVOKABLE void setRespLevel(int key, int value);
    Q_INVOKABLE void setIbp1Level(int key, int value);
    Q_INVOKABLE void setIbp2Level(int key, int value);
    Q_INVOKABLE void setGasLevel(int key, int value);
    Q_INVOKABLE void setBfaLevel(int key, int value);


  //  Q_INVOKABLE QVariantMap getAlarmObject(const int key) const;

    Q_INVOKABLE bool alarmEnabled(int key) const;
    Q_INVOKABLE bool alarmBlink(int key) const;
    Q_INVOKABLE int alarmLevel(int key) const;


    QList<QVariant> box1() const;
    void setBox1(const QList<QVariant> &newBox1);

    QList<QVariant> box2() const;
    void setBox2(const QList<QVariant> &newBox2);

    QList<QVariant> box3() const;
    void setBox3(const QList<QVariant> &newBox3);

    QList<QVariant> box4() const;
    void setBox4(const QList<QVariant> &newBox4);

    QList<QVariant> boxLoop() const;

    QList<QVariant> technicals() const { return m_listTechnicals; }
    QList<QVariant> physiologicals() const { return m_listPhysiologicals; }


    Q_INVOKABLE void iconUpdate();

public Q_SLOTS:
    void getAlarmResult(RepAlarmResult value);
    void getEcgAlarmSetting(RepAlarmEcgSetting value);


Q_SIGNALS:
    void tempEnableChanged(QMap<int, bool> newValue);
    void ecgEnableChanged(QMap<int, bool> newValue);
    void spo2EnableChanged(QMap<int, bool> newValue);
    void nibpEnableChanged(QMap<int, bool> newValue);
    void ibp1EnableChanged(QMap<int, bool> newValue);
    void ibp2EnableChanged(QMap<int, bool> newValue);
    void respEnableChanged(QMap<int, bool> newValue);
    void gasEnableChanged(QMap<int, bool> newValue);
    void bfaEnableChanged(QMap<int, bool> newValue);
    void box1Changed();
    void box2Changed();
    void box3Changed();
    void box4Changed();
    void activeAlarmChanged();
    void triggered(const bool isReady);
    void technicalsChanged();
    void physiologicalsChanged();
    void pauseIconChanged(int value);


private:
    const QMetaEnum META_ALARM_CONDITIONS  =QMetaEnum::fromType<EnumALARM::ALARM_CONDITIONS>();
    int timerId;
    QList<QVariant> m_box1;
    QList<QVariant> m_box2;
    QList<QVariant> m_box3;
    QList<QVariant> m_box4;
    QList<QVariant> m_boxLoop;
    QMap<int, QMap<int, QVariant>> m_listActive;
    bool m_isReady;
    QList<QVariant> m_listTechnicals;
    QList<QVariant> m_listPhysiologicals;
    int _pauseIcon = 0;
    bool m_initialActiveAlarmEmitted = false;


protected:
    void timerEvent(QTimerEvent *event) override;
};



#endif // DSALARM_H
