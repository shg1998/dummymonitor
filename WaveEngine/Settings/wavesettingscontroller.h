#pragma once
#include "Core/WaveChannelRegistry.h"
#include "Ingest/wavedataingestor.h"

#include "enumeration/edevice.h"
#include "enumeration/eecg.h"
#include "enumeration/espo2.h"
#include "enumeration/eresp.h"
#include "enumeration/eibp.h"
#include "enumeration/egas.h"

using namespace EnumDevice;
using namespace EnumECG;
using namespace EnumSPO2;
using namespace EnumRESP;
using namespace EnumIBP;
using namespace EnumGAS;

// تنها مسئولیتش: تبدیل تنظیمات کاربر/دستگاه (sweep، gain، label،
// lead، pace detect، active/inactive) به متن و geometry کانال‌ها.
// هیچ‌چیزی درباره‌ی GL/رسم/ورود داده‌ی خام/چیدمان صفحه اینجا نیست.
//
// نکته: setXxxCascadeLines() اینجا نیست -- چون تنها صداکننده‌شون
// updateLayout()ه، پس تو WaveLayoutManager (قدم بعدی) قرار می‌گیرن.
class WaveSettingsController
{
public:
    WaveSettingsController(WaveChannelRegistry &registry, WaveDataIngestor &ingestor)
        : m_registry(registry), m_ingestor(ingestor) {}

    // ─── ECG ───
    void sweepCallbackEcg(int value);
    void gainCallbackEcg(int value);
    void reportMeasuredEcgGain(int gain);   // از پکت داده صدا زده میشه (پل موقت)
    void leadCallbackEcg(int value);
    void filterCallbackEcg(int value);
    void paceDetectCallbackEcg(bool value);
    void isActiveCallbackEcg(bool value);
    void setEcgSignalValid(bool valid);
    void setEcg12SignalValid(int lead, bool valid);

    // ─── SPO2 ───
    void sweepCallbackSpo2(int value);
    void sensivityCallbackSpo2(int value);
    void isActiveCallbackSpo2(bool value);
    void setSpo2SignalValid(bool valid);

    // ─── RESP ───
    void sweepCallbackResp(int value);
    void gainCallbackResp(int value);
    void leadCallbackResp(int value);
    void isActiveCallbackResp(bool value);
    void setRespSignalValid(bool valid);

    // ─── IBP1 ───
    void sweepCallbackIbp(int value);
    void labelCallbackIbp(int value);
    void rengeCallbackIbp(int highScale, int lowScale);
    void isActiveCallbackIbp(bool value);
    void setIbp1SignalValid(bool valid);

    // ─── IBP2 ───
    void sweepCallbackIbp2(int value);
    void labelCallbackIbp2(int value);
    void rengeCallbackIbp2(int highScale, int lowScale);
    void isActiveCallbackIbp2(bool value);
    void setIbp2SignalValid(bool valid);

    // ─── GAS ───
    void sweepCallbackGas(int value);
    void isActiveCallbackGas(bool value);
    void scaleCallbackIGas(int scale, int unit);
    void fillCallbackGas(bool value);
    void sidestreamCallbackGas(bool value);
    void autoScaleCallbackGas(int value);
    void setGasSignalValid(bool valid);

    // این getterها رو WaveLayoutManager (قدم بعدی) برای تصمیم‌گیری
    // درباره‌ی visibility هر صفحه لازم داره
    bool isEcgActive()  const { return m_isActiveEcg; }
    bool isSpo2Active() const { return m_isActiveSpo2; }
    bool isRespActive() const { return m_isActiveResp; }
    bool isIbp1Active() const { return m_isActiveIbp1; }
    bool isIbp2Active() const { return m_isActiveIbp2; }
    bool isGasActive()  const { return m_isActiveGas; }

private:
    void updateGainText();

    WaveChannelRegistry &m_registry;
    WaveDataIngestor &m_ingestor;

    int m_ecgGain = 0;
    int m_ecgGainSetting = 0;

    bool m_isActiveEcg  = true;
    bool m_isActiveSpo2 = true;
    bool m_isActiveResp = false;
    bool m_isActiveIbp1 = true;
    bool m_isActiveIbp2 = false;
    bool m_isActiveGas  = false;
};
