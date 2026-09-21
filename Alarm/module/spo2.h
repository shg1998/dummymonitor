#ifndef SPO2_H
#define SPO2_H

#include <QObject>
#include <QTimer>
#include "modulealarm.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/ealarm.h"
using namespace EnumALARM;



// MASIMO EX3-2 (seq 23)
#define ADHESIVE_SENSOR_EXPIRED         0x1
#define INCOMPATIBLE_ADHESIVE_SENSOR    0x2
#define UNRECOGNIZED_ADHESIVE_SENSOR    0x4
#define DEFECTIVE_ADHESIVE_SENSOR       0x8
#define SENSOR_OFF                      0x20
#define PULSE_SEARCH                    0x40
#define INTERFERENCE_DETECTED           0x80
#define LOW_PERFUSION_INDEX             0x100
#define DEMO                            0x200
#define ADHESIVE_SENSOR_NEAR_EXPIRATION 0x400
#define CHECK_SENSOR_CONNECTION         0x1000
#define ONLY_MODE                       0x2000
// MASIMO EX3-1 (seq 22)
#define NO_CABLE                        0x1
#define CABLE_EXPIRED                   0x2
#define INCOMPATIBLE_CABLE              0x4
#define UNRECOGNIZED_CABLE              0x8
#define DEFECTIVE_CABLE                 0x10
#define CABLE_NEAR_EXPIRATION           0x20
#define NO_SENSOR                       0x80
#define SENSOR_EXPIRED                  0x100
#define INCOMPATIBLE_SENSOR             0x200
#define UNRECOGNIZED_SENSOR             0x400
#define DEFECTIVE_SENSOR                0x800
#define CHECK_CABLE_or_SENSOR_FAULT     //0x
#define SENSOR_NEAR_EXPIRATION          0x4000
#define NO_ADHESIVE_SENSOR              0x8000
// MASIMO EX2
#define AMBIENT_LIGHT                   0x0040
#define LOW_SIG_IQ                      0x0400



#define VALID_EX3_2_MASK  (ADHESIVE_SENSOR_EXPIRED | INCOMPATIBLE_ADHESIVE_SENSOR | \
                           UNRECOGNIZED_ADHESIVE_SENSOR | DEFECTIVE_ADHESIVE_SENSOR | \
                           SENSOR_OFF | PULSE_SEARCH | INTERFERENCE_DETECTED | \
                           LOW_PERFUSION_INDEX | DEMO | ADHESIVE_SENSOR_NEAR_EXPIRATION | \
                           CHECK_SENSOR_CONNECTION | ONLY_MODE)

#define VALID_EX3_1_MASK  (NO_CABLE | CABLE_EXPIRED | INCOMPATIBLE_CABLE | \
                           UNRECOGNIZED_CABLE | DEFECTIVE_CABLE | CABLE_NEAR_EXPIRATION | \
                           NO_SENSOR | SENSOR_EXPIRED | INCOMPATIBLE_SENSOR | \
                           UNRECOGNIZED_SENSOR | DEFECTIVE_SENSOR | SENSOR_NEAR_EXPIRATION | \
                           NO_ADHESIVE_SENSOR)



class Spo2: public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit Spo2(QObject *parent = nullptr);

    inline static bool SPO2AlarmActivated = false;
    inline static bool SPO2DesatAlarmActivated = false;
    inline static int PR;       // to transfer to ecg

Q_SIGNALS:
    /* send to server. */
    void sendSPO2AlarmBoard (int alarmCondition, output alarmParam);





public Q_SLOTS:
    /* receive from server. */
    void getRainbow(RepRainbow value);
    void getSpo2Setting (RepSpo2Setting value);
    void getAlarmSpo2Setting (RepAlarmSpo2Setting value);


private:

    bool m_boardReady = false;
    bool m_hasSeenNoCable = false;

    struct currentSituation
    {

        int PI;
        int PVI;
        int SPO2;

        int Exception2;
        int Exception3_1;
        int Exception3_2;


        int SPO2_LIM_LOW;
        int SPO2_LIM_HIGH;
        int SPO2_ALARM_LEVEL;
        int DESAT_ALARM_LEVEL;
        bool fisrtTime = true;
    };
    currentSituation CS = currentSituation();




    // finals to send to MGMT (setAlarmBoard)
    struct final_situation
    {
        // MASIMO EX2 (more detailed info than EX1)
        output alarmParam_MASIMO_AMBIENT_LIGHT;
        output alarmParam_MASIMO_LOW_SIG_IQ;


        // MASIMO EX3-1 (seq 22)
        output alarmParam_MASIMO_NO_CABLE;
        output alarmParam_MASIMO_CABLE_EXPIRED;
        output alarmParam_MASIMO_INCOMPATIBLE_CABLE;
        output alarmParam_MASIMO_UNRECOGNIZED_CABLE;
        output alarmParam_MASIMO_DEFECTIVE_CABLE;
        output alarmParam_MASIMO_CABLE_NEAR_EXPIRATION;
        output alarmParam_MASIMO_NO_SENSOR;
        output alarmParam_MASIMO_SENSOR_EXPIRED;
        output alarmParam_MASIMO_INCOMPATIBLE_SENSOR;
        output alarmParam_MASIMO_UNRECOGNIZED_SENSOR;
        output alarmParam_MASIMO_DEFECTIVE_SENSOR;
        output alarmParam_MASIMO_CHECK_CABLE_or_SENSOR_FAULT;
        output alarmParam_MASIMO_SENSOR_NEAR_EXPIRATION;
        output alarmParam_MASIMO_NO_ADHESIVE_SENSOR;

        // MASIMO EX3-2 (seq 23)
        output alarmParam_MASIMO_ADHESIVE_SENSOR_EXPIRED;
        output alarmParam_MASIMO_INCOMPATIBLE_ADHESIVE_SENSOR;
        output alarmParam_MASIMO_UNRECOGNIZED_ADHESIVE_SENSOR;
        output alarmParam_MASIMO_DEFECTIVE_ADHESIVE_SENSOR;
        output alarmParam_MASIMO_SENSOR_OFF;
        output alarmParam_MASIMO_PULSE_SEARCH;
        output alarmParam_MASIMO_INTERFERECE_DETECTED;
        output alarmParam_MASIMO_LOW_PERFUSION_INDEX;
        output alarmParam_MASIMO_DEMO;
        output alarmParam_MASIMO_ADHESIVE_SENSOR_NEAR_EXPIRATION;
        output alarmParam_MASIMO_CHECK_SENSOR_CONNECTION;
        output alarmParam_MASIMO_ONLY_MODE;

        // MASIMO PHYSIOLOGICALS & ...
        output alarmParam_MASIMO_ASYSTOLE;
        output alarmParam_MASIMO_SPO2_LOW;
        output alarmParam_MASIMO_SPO2_HIGH;
        output alarmParam_MASIMO_PR_LOW;
        output alarmParam_MASIMO_PR_HIGH;
        output alarmParam_MASIMO_PVI_LOW;
        output alarmParam_MASIMO_PI_LOW;
        output alarmParam_MASIMO_SPCO_LOW;
        output alarmParam_MASIMO_SPOC_LOW;
        output alarmParam_MASIMO_SPMET_LOW;
        output alarmParam_MASIMO_SPHB_LOW;
        output alarmParam_MASIMO_SIGNAL_WEAK;
    };
    final_situation FS = final_situation();

    void techAlarms() ;
    void physAlarms() ;
    int roundRainbowToInt(quint16 rawValue, quint16 limit, quint16 divide, quint8 digitPoint);


};

#endif // SPO2_H
