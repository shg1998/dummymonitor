#ifndef BFA_H
#define BFA_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"
#include "enumeration/ealarm.h"
#include "modulealarm.h"
#include "enumeration/ebfa.h"

using namespace EnumALARM;

// BLOCK STATUS
#define NO_ERROR            0x0
#define ARTIFACT            0x1
#define ELECTRODE_ALARM     0x2
#define SQI_LOW             0x4
#define IMPEDANCE_HIGH      0x8
#define LINK_OFF            0x10


class Bfa: public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit Bfa(QObject *parent = nullptr);
    inline static bool bfaAlarmActivated;




private:
    struct currentSituation
    {
        // values
        int     bfi;


        // limits
        int     bfiLimLow  = 30;
        int     bfiLimHigh = 60;

        // levels
        int     bfiLevel;
        int     sqiLevel;
        int     impLevel;


        // others
        int     status;
        bool    isValid; // BUG false when no data is coming.
        bool    isModuleActive = false; // true when module is active in maintenance
    };
    currentSituation CS = currentSituation();


    // finals to send to MGMT
    struct final_situation
    {
        // BFA PHYSIOLOGICALS
        output alarmParam_BFI_HIGH;
        output alarmParam_BFI_LOW;


        // BFA TECHNICALS
        output alarmParam_BFA_ARTIFACT;
        output alarmParam_BFA_ELECTRODE_ALM;
        output alarmParam_BFA_SQI_LOW;
        output alarmParam_BFA_IMPEDANCE_HIGH;
        output alarmParam_BFA_LINK_OFF;

    };

    void techAlarms() ;
    void physAlarms() ;
    void clearAlarms();


Q_SIGNALS:
    /* send to server. */
    void sendBfaAlarmBoard (int alarmCondition, output alarmParam);


public Q_SLOTS:
    /* receive from server. */
    void getBFAData(RepBfa value);
    void getBfaSettingData(RepBfaSetting value);
    void getBFAAlarmSettingData(RepAlarmBfaSetting value);
};

#endif // BFA_H
