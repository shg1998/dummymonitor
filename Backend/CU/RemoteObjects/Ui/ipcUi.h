/****************************************************************************
**
** Copyright (C) 2017 Ford Motor Company
** Contact: https://www.qt.io/licensing/
**
** This file is part of the QtRemoteObjects module of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:BSD$
** Commercial License Usage
** Licensees holding valid commercial Qt licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The Qt Company. For licensing terms
** and conditions see https://www.qt.io/terms-conditions. For further
** information use the contact form at https://www.qt.io/contact-us.
**
** BSD License Usage
** Alternatively, you may use this file under the terms of the BSD license
** as follows:
**
** "Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are
** met:
**   * Redistributions of source code must retain the above copyright
**     notice, this list of conditions and the following disclaimer.
**   * Redistributions in binary form must reproduce the above copyright
**     notice, this list of conditions and the following disclaimer in
**     the documentation and/or other materials provided with the
**     distribution.
**   * Neither the name of The Qt Company Ltd nor the names of its
**     contributors may be used to endorse or promote products derived
**     from this software without specific prior written permission.
**
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
** "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
** LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
** A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
** OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
** DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
** THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
** OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE."
**
** $QT_END_LICENSE$
**
****************************************************************************/

#ifndef IPC_UI_H
#define IPC_UI_H

#include "rep_ipcUi_source.h"
#include "types.h"

class IpcUi : public IpcUiSimpleSource
{
    Q_OBJECT

    public:
        IpcUi(QObject *parent = nullptr);
        ~IpcUi();
         /* Data received from UI */
        void initialized  (bool  Initialized) override;
        void sendDBCom(RepDBCom value) override;
        void sendNotifier(RepNotifier       value) override;
        void sendDeviceSetting(RepDeviceSetting value) override;
        void sendNetworkSetting(RepNetworkSetting value) override;
        void sendPatientSetting(RepPatientSetting value) override;
        void sendNibpSetting(RepNibpSetting value) override;
        void sendIbp1Setting(RepIbpSetting value) override;
        void sendIbp2Setting(RepIbpSetting value) override;
        void sendIbp3Setting(RepIbpSetting value) override;
        void sendIbp4Setting(RepIbpSetting value) override;
        void sendEcgSetting(RepEcgSetting value) override;
        void sendSpo2Setting(RepSpo2Setting value) override;
        void sendRespSetting(RepRespSetting value) override;
        void sendTempSetting(RepTempSetting value) override;
        void sendGasSetting(RepGasSetting value) override;
        void sendBfaSetting(RepBfaSetting value) override;
        void sendAlarmEcgSetting(RepAlarmEcgSetting value) override;
        void sendAlarmNibpSetting(RepAlarmNibpSetting value) override;
        void sendAlarmSpo2Setting(RepAlarmSpo2Setting value) override;
        void sendAlarmIBP1Setting(RepAlarmIbpSetting value) override;
        void sendAlarmIBP2Setting(RepAlarmIbpSetting value) override;
        void sendAlarmIBP3Setting(RepAlarmIbpSetting value) override;
        void sendAlarmIBP4Setting(RepAlarmIbpSetting value) override;
        void sendAlarmTempSetting(RepAlarmTempSetting value) override;
        void sendAlarmRespSetting(RepAlarmRespSetting value) override;
        void sendAlarmGasSetting(RepAlarmGasSetting value) override;
        void sendAlarmBfaSetting(RepAlarmBfaSetting value) override;
        void sendAlarmSetting(RepAlarmSetting value) override;
        void sendRecorderSetting(RepRecorderSetting value) override;
        void sendNIBPListSetting(RepNIBPListSetting value) override;
        void sendLayout(RepLayout value) override;
        void sendVolume(RepVolume value) override;
        void sendBrightness(RepBrightness value) override;
        void sendFirewall(RepFirewallSetting value) override;
        void sendWifi(RepWifiSetting value) override;



    Q_SIGNALS:
        /* send, data received from UI to CU*/
        void initializedCU  (bool  Initialized);
        void sendDBComCu(RepDBCom value);
        void sendNotifierCu(RepNotifier       value);
        void sendDeviceSettingCu(RepDeviceSetting value);
        void sendNetworkSettingCu(RepNetworkSetting value);
        void sendPatientSettingCu(RepPatientSetting value);
        void sendNibpSettingCu(RepNibpSetting value);
        void sendIbp1SettingCu(RepIbpSetting value);
        void sendIbp2SettingCu(RepIbpSetting value);
        void sendIbp3SettingCu(RepIbpSetting value);
        void sendIbp4SettingCu(RepIbpSetting value);
        void sendEcgSettingCu(RepEcgSetting value);
        void sendSpo2SettingCu(RepSpo2Setting value);
        void sendRespSettingCu(RepRespSetting value);
        void sendTempSettingCu(RepTempSetting value);
        void sendGasSettingCu(RepGasSetting value);
        void sendBfaSettingCu(RepBfaSetting value);
        void sendAlarmEcgSettingCu(RepAlarmEcgSetting value);
        void sendAlarmNibpSettingCu(RepAlarmNibpSetting value);
        void sendAlarmSpo2SettingCu(RepAlarmSpo2Setting value);
        void sendAlarmIBP1SettingCu(RepAlarmIbpSetting value);
        void sendAlarmIBP2SettingCu(RepAlarmIbpSetting value);
        void sendAlarmIBP3SettingCu(RepAlarmIbpSetting value);
        void sendAlarmIBP4SettingCu(RepAlarmIbpSetting value);
        void sendAlarmTempSettingCu(RepAlarmTempSetting value);
        void sendAlarmRespSettingCu(RepAlarmRespSetting value);
        void sendAlarmGasSettingCu(RepAlarmGasSetting value);
        void sendAlarmBfaSettingCu(RepAlarmBfaSetting value);
        void sendAlarmSettingCu(RepAlarmSetting value);
        void sendRecorderSettingCu(RepRecorderSetting value);
        void sendNIBPListSettingCu(RepNIBPListSetting value);
        void sendLayoutCu(RepLayout value);
        void sendVolumeCu(RepVolume value);
        void sendBrightnessCu(RepBrightness value);
        void sendFirewallCu(RepFirewallSetting value);
        void sendWifiCu(RepWifiSetting value);

};

#endif
