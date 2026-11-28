pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtGraphicalEffects 1.15
import QtQml.Models 2.1
import QtQuick 2.15
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Controls.Styles 1.4
import QtQuick.Layouts 1.15
import Qt.labs.settings 1.0

import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/style"
import "qrc:/src/js/utilitis.js" as JSUtils

import "qrc:/setting/maintenance"
import "qrc:/setting/maintenance/network"
import "qrc:/setting/maintenance/module"
import "qrc:/setting/maintenance/alarm"

QtObject {
    objectName: "Maintenance"
    property bool isActivated: false
    property string name: qsTr("Maintenance")+ mytrans.emptyString
    property string icon: "user-access"
    // set by OpenMenu.qml: true only when the menu was opened with the service password (the normal one leaves it false)
    property bool exportUnlocked: false
    property var tabs: exportUnlocked
                       ? [qsTr("Alarm")+ mytrans.emptyString, qsTr("Module")+ mytrans.emptyString, qsTr("Network")+ mytrans.emptyString
                          ,qsTr("Other")+ mytrans.emptyString, qsTr("Export")+ mytrans.emptyString]
                       : [qsTr("Alarm")+ mytrans.emptyString, qsTr("Module")+ mytrans.emptyString, qsTr("Network")+ mytrans.emptyString
                          ,qsTr("Other")+ mytrans.emptyString]
    property bool isOnInit: false
    property bool isRoleAdmin: true
    property int count: tabs.length
     property int currentTabIndex: 2
    property var model
    property var buttons

    property var initialize
    property var alarm
    property var ecg
    property var ibp
    property var nibp
    property var gas
    property var bfa
    property var network
    property var firewall
    property var adapters
    property var wifi
    property var otherpage
    property var exportpage
    property var recordpage

    property int nibpTimeout:SettingsManager.getValue("maintenance/other/nibpTimeout",Enumerations.NIBP_TIMEOUT_5,Enumerations.QSETTING_TYPE_INT,"Maintenance")
    property int gasProduct: SettingsManager.getValue("gas/isModuleActive",Enumerations.GAS_OFF,Enumerations.QSETTING_TYPE_INT,"GAS")
    property int bfaModule: SettingsManager.getValue("bfa/bfaModule",Enumerations.BFA_OFF,Enumerations.QSETTING_TYPE_INT,"BFA")
    property int calibValue: SettingsManager.getValue("ibp/calibValue",0,Enumerations.QSETTING_TYPE_INT,"IBP")
    property var calibcoeff:SettingsManager.getValue("ibp/calibcoeff",1,Enumerations.QSETTING_TYPE_FLOAT,"IBP")

    property int ibp2calibValue: SettingsManager.getValue("ibp2/calibValue",0,Enumerations.QSETTING_TYPE_INT,"IBP")
    property var ibp2calibcoeff:SettingsManager.getValue("ibp2/calibcoeff",1,Enumerations.QSETTING_TYPE_FLOAT,"IBP")

    property int pauseStatus:SettingsManager.getValue("alarm/pauseStatus",0,Enumerations.QSETTING_TYPE_INT,"ALARM")
    property int pauseInterval:SettingsManager.getValue("alarm/pauseInterval",3,Enumerations.QSETTING_TYPE_INT,"ALARM")

    property string pauseName:SettingsManager.getValue("alarm/pauseName","Alarm",Enumerations.QSETTING_TYPE_STRING,"ALARM")

    //Network
    property int  portUDP : SettingsManager.getValue("Network/portUDP",40,Enumerations.QSETTING_TYPE_INT,"NETWORK")
    property int portTCP : SettingsManager.getValue("Network/portTCP",51,Enumerations.QSETTING_TYPE_INT,"NETWORK")
    property string ip : SettingsManager.getValue("Network/ip","192.168.1.102",Enumerations.QSETTING_TYPE_STRING,"NETWORK")
    property string ipCentral : SettingsManager.getValue("Network/ipCentral","192.168.1.200",Enumerations.QSETTING_TYPE_STRING,"NETWORK")
    property string vendor : SettingsManager.getValue("Network/vendor","Central",Enumerations.QSETTING_TYPE_STRING,"NETWORK")
    property string ipMethod : SettingsManager.getValue("Network/ipMethod","static",Enumerations.QSETTING_TYPE_STRING,"NETWORK")

    property int bedNo: SettingsManager.getValue("patient/bedNo", 1,Enumerations.QSETTING_TYPE_INT,"Patient")

    onCalibcoeffChanged: SettingsManager.setValue("ibp/calibcoeff",calibcoeff,"IBP")
    onIbp2calibcoeffChanged: SettingsManager.setValue("ibp2/calibcoeff",ibp2calibcoeff,"IBP")

    onPauseNameChanged: {
        QDeviceProperty.alarmPauseName = pauseName
        QDeviceProperty.alarmPauseNameSetting = pauseName

        SettingsManager.setValue("alarm/pauseName",pauseName,"ALARM")
    }
    function init(){

        dsNibp.timeout = nibpTimeout//QConverter.nibpTimeoutToList()[nibpTimeout]
        dsDevice.deviceSetting.demo = false
        dsGas.isGas = gasProduct !== 0



        dsBfa.isBfa = bfaModule !== 0
        dsBfa.bfaSetting.isModuleActive = dsBfa.isBfa
        dsBfa.emit_bfaSetting()

        dsIbp.ibp1Setting.calibCoeff = calibcoeff
        dsIbp.ibp1Setting.calibValue = QConst.IBP_CALIBVALUE[calibValue]
        dsIbp.emit_ibp1Setting()

        dsIbp.ibp2Setting.calibCoeff = ibp2calibcoeff
        dsIbp.ibp2Setting.calibValue = QConst.IBP_CALIBVALUE[ibp2calibValue]
        dsIbp.emit_ibp2Setting()

        dsResp.respSetting.isModuleActive = !dsGas.isGas


        dsGas.gasSetting.isModuleActive = dsGas.isGas


        dsNetwork.networkSetting.timestamp = new Date().getTime()
        dsNetwork.networkSetting.portUDP = portUDP
        dsNetwork.networkSetting.portTCP = portTCP
        dsNetwork.networkSetting.ip = ip
        dsNetwork.networkSetting.ipMethod = ipMethod === "dhcp" ? 1 : 0
        dsNetwork.networkSetting.ipCentral = ipCentral
        // the Central connection is always on
        dsNetwork.networkSetting.isCentral = true
        dsNetwork.emit_networkSetting()

         Qt.callLater(() => {_alarm.pauseStatusAlarm();})

    }

    buttons: VisualItemModel {}

    ecg: Ecg{}
    ibp: Ibp{}
    nibp: Nibp{}
    gas: Gas{}
    bfa: BFa{}

    alarm: AlarmMaintenance{id: _alarm}
    otherpage: OtherPage{id: _otherpage}
    exportpage: ExportPage{id: _exportpage}
    recordpage: RecordPage{id: _recordpage}
    // The old Network page is not shown any more (Adapters replaced it). It must not be created either : its text
    // fields write their placeholder values (port 51, Central 192.168.4.200, ...) into dsNetwork.networkSetting and its
    // interface box sends that setting to the Network service at start, which changed the TCP port and dropped the link.
    // network: Network{id: _network}
    firewall: ObjectModel {Firewall{id: _firewall}}
    adapters: ObjectModel{Adapters{id: _adapters}}
    wifi: ObjectModel{Wifi{id: _wifi}}

    model: VisualItemModel {

        VerticalTabView {
            tabNames: [qsTr("ALarm")+ mytrans.emptyString]
            currentIndex: 0
            model: TableModel {
                model: alarm
                headers: []
                visibleHeader: false
                headerSpace: width / 4.4
                spacing: 25
            }
        }
        VerticalTabView {
            tabNames: [qsTr("ECG")+ mytrans.emptyString, qsTr("IBP")+ mytrans.emptyString, qsTr("NIBP")+ mytrans.emptyString
                ,qsTr("GAS")+ mytrans.emptyString,qsTr("BFA")+ mytrans.emptyString]
            currentIndex: 0
            model: [
                TableModel {
                    model: ecg
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                },
                TableModel {
                    model: ibp
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                },
                TableModel {
                    model: nibp
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                },
                TableModel {
                    model: gas
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                },
                TableModel {
                    model: bfa
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                }

            ]
        }
        VerticalTabView {
            tabNames: [qsTr("Adapters")+ mytrans.emptyString,qsTr("Firewall")+ mytrans.emptyString,qsTr("Wifi")+ mytrans.emptyString]
            currentIndex: 0
            model: [
                TableModel {
                    model: adapters
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                },
                TableModel {
                    model: firewall
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                },
                TableModel {
                    model: wifi
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                }
            ]
        }
        VerticalTabView {
            tabNames: [qsTr("Other")+ mytrans.emptyString]
            currentIndex: 0
            model: TableModel {
                model: otherpage
                headers: []
                visibleHeader: false
                headerSpace: width / 4.4
                spacing: 25
            }
        }
        // 5th tab: it is listed in `tabs` (so reachable) only after the service login, see exportUnlocked
        VerticalTabView {
            tabNames: [qsTr("Alarm ECG")+ mytrans.emptyString, qsTr("Recording")+ mytrans.emptyString]
            currentIndex: 0
            model: [
                TableModel {
                    model: exportpage
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                },
                TableModel {
                    model: recordpage
                    headers: []
                    visibleHeader: false
                    headerSpace: width / 4.4
                    spacing: 25
                }
            ]
        }


    }
    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                init();
              //  console.log("maintenance Initialize")
            }
        }
    }

}
