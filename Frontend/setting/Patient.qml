pragma Singleton

import QSetting 1.0
import Bedside.Io.Extra 1.15
import QtQuick 2.15
import QtQml.Models 2.1
import QtQuick.Controls 1.4
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/qml/pages/layout"
import "qrc:/qml/style"

import "qrc:/setting/patient"

QtObject {
    id: patientSetting
    objectName: "PatientSetting"
    property string name: qsTr("Patient")+ mytrans.emptyString
    property string icon: "patient-management"
    property var tabs: [qsTr("Profile")+ mytrans.emptyString,qsTr("History")+ mytrans.emptyString]
    property int count: tabs.length
    property int currentTabIndex:0
    property bool menuState: QDeviceProperty.menuOpened
    property var buttons
    property var model
    //item
    property var initialize
    property var profile
    property var patientsList

    property int keyid: SettingsManager.getValue("patient/keyid", -1,Enumerations.QSETTING_TYPE_INT,"Patient")
    property int createTime: SettingsManager.getValue("patient/createTime", 0,Enumerations.QSETTING_TYPE_INT,"Patient")
    property int bedNo: SettingsManager.getValue("patient/bedNo", 1,Enumerations.QSETTING_TYPE_INT,"Patient")
    property int roomNo:SettingsManager.getValue("patient/roomNo", 1,Enumerations.QSETTING_TYPE_INT,"Patient")
    property string patientId:SettingsManager.getValue("patient/patientId", "0",Enumerations.QSETTING_TYPE_STRING,"Patient")
    property int gender:SettingsManager.getValue("patient/gender", 0,Enumerations.QSETTING_TYPE_INT,"Patient")
    property int category:SettingsManager.getValue("patient/category", 0,Enumerations.QSETTING_TYPE_INT,"Patient")
    property string dOB:SettingsManager.getValue("patient/dOB", "",Enumerations.QSETTING_TYPE_STRING,"Patient")
    property string firstName:SettingsManager.getValue("patient/firstName", "",Enumerations.QSETTING_TYPE_STRING,"Patient")
    property string lastName:SettingsManager.getValue("patient/lastName", "",Enumerations.QSETTING_TYPE_STRING,"Patient")
    property real pheight:SettingsManager.getValue("patient/height", 170,Enumerations.QSETTING_TYPE_INT,"Patient")
    property real pweight:SettingsManager.getValue("patient/weight", 70,Enumerations.QSETTING_TYPE_INT,"Patient")
    property int bloodType:SettingsManager.getValue("patient/bloodType", 0,Enumerations.QSETTING_TYPE_INT,"Patient")
    property var dischargeTime:SettingsManager.getValue("patient/dischargeTime", 0,Enumerations.QSETTING_TYPE_INT,"Patient")
    property bool isPatient: SettingsManager.getValue("patient/isPatient", false,Enumerations.QSETTING_TYPE_BOOL,"Patient")

    property var listDel: []


    function init(){

        dsPatient.patientSetting.id = keyid
        dsPatient.patientSetting.timestamp = createTime
        dsPatient.patientSetting.bedNo = bedNo
        dsPatient.patientSetting.roomNo = roomNo
        dsPatient.patientSetting.patientNo = patientId
        dsPatient.patientSetting.gender = gender
        dsPatient.patientSetting.category = category
        dsPatient.patientSetting.dOB = dOB
        dsPatient.patientSetting.firstName = firstName
        dsPatient.patientSetting.lastName = lastName
        dsPatient.patientSetting.height = pheight
        dsPatient.patientSetting.weight = pweight
        dsPatient.patientSetting.bloodType = bloodType
        dsPatient.patientSetting.status = Enumerations.PATIENT_STATTUS_NO_ACTION//Enumerations.PATIENT_STATTUS_UPDATE
        dsPatient.patientSetting.timeDischarge = dischargeTime

        dsPatient.emit_patientSetting()

       // console.log("RepDBCom send qml")
        dsDB.dbCom.target = Enumerations.DBCOMTARGET_PATIENTLIST
        dsDB.emit_dbCom()

        if(isPatient){
            saveBtnID.visible = false
            dischargebtn.visible = true
            updateBtnID. visible = true
        }else{
            saveBtnID.visible = true
            dischargebtn.visible = false
            updateBtnID. visible = false
        }

    }



    // Quick key (dock) Discharge: same as Discharge button below
    function discharge() {
        if (!isPatient || !setupLoader.item)
            return

        Qt.callLater(setupLoader.item.dischargeCallback)

        QDeviceProperty.menuState = QConst.MENU_STATE_CLOSE
        GeneralSetting.menu.opened = false
        GeneralSetting.menu.name = ""
        GeneralSetting.menu.currentTabIndex = -1
    }

    onMenuStateChanged: {
        if (dsDevice.isMenuOpen && GeneralSetting.menu.name === name)
        Qt.callLater(setupLoader.item.cancelCallback)
    }


    patientsList: ObjectModel {
        Loader {
            id: allPatientsLoader
            asynchronous: false
            visible: status === Loader.Ready
            active: true
            sourceComponent: AllPatient{}
        }
    }

    profile: ObjectModel {
        Loader {
            id: setupLoader
            asynchronous: true
            visible: status === Loader.Ready
            active: true
            sourceComponent:PatientProfile{}
        }
    }

    buttons: VisualItemModel {
//        Button {
//            id: cancelBtnID
//            width: BaseSize.menu.footer.buttonWidth
//            height: BaseSize.menu.footer.buttonHeight
//            font.pixelSize: 22
//            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
//            //            enabled: false
//            //            visible: enabled
//            text: "Clear"
//            onClicked: {

//                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

//                Qt.callLater(setupLoader.item.cancelCallback)
//            }
//        }

        Button {
            id: saveBtnID
            visible: keyid < 0
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 22
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            //            enabled: false
            //            visible: enabled
            text: qsTr("New Patient")+ mytrans.emptyString
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                Qt.callLater(setupLoader.item.saveCallback)

                QDeviceProperty.menuState = QConst.MENU_STATE_CLOSE
                GeneralSetting.menu.opened = false
                GeneralSetting.menu.name = ""
                GeneralSetting.menu.currentTabIndex = -1
            }

            ToolTip {
                id: saveTipID
                timeout: 3000
                font.pixelSize: 15
                text: ""
                textColor: Colors.dark
                color: Qt.darker("#DC3545", 1.2)
                Component.onCompleted: hide()
            }
            ToolTip {
                id: saveTipOK
                timeout: 3000
                font.pixelSize: 15
                text: ""
                textColor: Colors.dark
                color: Qt.darker("#5B913B", 1.2)
                Component.onCompleted: hide()
            }
        }

        Button {
            id: updateBtnID
            visible: keyid > 0
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 22
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            //            enabled: false
            //            visible: enabled
            text: qsTr("Update")+ mytrans.emptyString
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                Qt.callLater(setupLoader.item.updateCallback)

                QDeviceProperty.menuState = QConst.MENU_STATE_CLOSE
                GeneralSetting.menu.opened = false
                GeneralSetting.menu.name = ""
                GeneralSetting.menu.currentTabIndex = -1
            }

            ToolTip {
                id: updateTipID
                timeout: 3000
                font.pixelSize: 15
                text: ""
                textColor: Colors.dark
                color: Qt.darker("#DC3545", 1.2)
                Component.onCompleted: hide()
            }
            ToolTip {
                id: updateTipOK
                timeout: 3000
                font.pixelSize: 15
                text: ""
                textColor: Colors.dark
                color: Qt.darker("#5B913B", 1.2)
                Component.onCompleted: hide()
            }
        }


        Button {
            id: dischargebtn
            visible: keyid > 0
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 22
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            //            enabled: false
            //            visible: enabled
            text: qsTr("Discharge")+ mytrans.emptyString
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                Qt.callLater(setupLoader.item.dischargeCallback)

                QDeviceProperty.menuState = QConst.MENU_STATE_CLOSE
                GeneralSetting.menu.opened = false
                GeneralSetting.menu.name = ""
                GeneralSetting.menu.currentTabIndex = -1
            }

        }

        Button {
            id: deleteBtnID
            visible: keyid < 0
            width: BaseSize.menu.footer.buttonWidth
            height: BaseSize.menu.footer.buttonHeight
            font.pixelSize: 22
            anchors.verticalCenter: parent == null ? undefined : parent.verticalCenter
            //            enabled: false
            //            visible: enabled
            text: qsTr("Delete")+ mytrans.emptyString
            onClicked: {

                dsDevice.playeSound(3); // SOUND_TARGET_TOUCH

                // تبدیل Object به Array از کلیدها
                var keysArray = Object.keys(allPatientsLoader.item.selectedKeys)

             //   console.log("Selected keys for deletion:", keysArray)

                if (keysArray.length === 0) {
                  //  console.log("No patients selected for deletion")
                    return
                }

                dsDB.dbCom.target = Enumerations.DBCOMTARGET_PATIENTDELET
                dsDB.dbCom.model = keysArray
                dsDB.emit_dbCom()
            }

            ToolTip {
                id: deleteTipID
                timeout: 3000
                font.pixelSize: 15
                text: ""
                textColor: Colors.dark
                color: Qt.darker("#DC3545", 1.2)
                Component.onCompleted: hide()
            }
            ToolTip {
                id: deleteTipIDTipOK
                timeout: 3000
                font.pixelSize: 15
                text: ""
                textColor: Colors.dark
                color: Qt.darker("#5B913B", 1.2)
                Component.onCompleted: hide()
            }
        }

        Connections{
            target: dsPatient
            function onGetPatientSettingChanged(value){
              //  console.log("********************************************")
              //  console.log(value)
                if(value.status === Enumerations.PATIENT_STATTUS_NEW || value.status === Enumerations.PATIENT_STATTUS_UPDATE){
                    isPatient = true
                    saveBtnID.visible = false
                    updateBtnID.visible = true
                    dischargebtn.visible = true
                    keyid = value.id
                    createTime = value.timestamp
                    bedNo = value.bedNo
                    roomNo =   value.roomNo
                    patientId = value.patientNo
                    gender =  value.gender
                    category =  value.category
                    dOB = value.dOB
                    firstName =   value.firstName
                    lastName = value.lastName
                    pheight =  value.height
                    pweight =  value.weight
                    bloodType =  value.bloodType
                    //  status =
                    dischargeTime = value.timeDischarge

                }else if(value.status === Enumerations.PATIENT_STATTUS_DISCHARG){

                    isPatient = false

                    keyid = -1
                 //   bedNo = -1
                 //   roomNo =   -1
                    patientId = -1
                    gender =  2
                    category =  0
                    // _dOB
                    firstName =   -1
                    lastName = -1
                    pheight =  0
                    pweight =  0
                    bloodType =  -1
                    dischargeTime = -1
                }


                dsPatient.patientSetting.id = keyid
                dsPatient.patientSetting.timestamp = createTime
                dsPatient.patientSetting.bedNo = bedNo
                dsPatient.patientSetting.roomNo = roomNo
                dsPatient.patientSetting.patientNo = patientId
                dsPatient.patientSetting.gender = gender
                dsPatient.patientSetting.category = category
                dsPatient.patientSetting.dOB = dOB
                dsPatient.patientSetting.firstName = firstName
                dsPatient.patientSetting.lastName = lastName
                dsPatient.patientSetting.height = pheight
                dsPatient.patientSetting.weight = pweight
                dsPatient.patientSetting.bloodType = bloodType
                dsPatient.patientSetting.status = Enumerations.PATIENT_STATTUS_NO_ACTION
                dsPatient.patientSetting.timeDischarge = dischargeTime

                dsPatient.emit_patientSetting()

                settingsTimer.start()

                if(isPatient){
                    saveBtnID.visible = false
                    dischargebtn.visible = true
                    updateBtnID. visible = true
                }else{
                    saveBtnID.visible = true
                    dischargebtn.visible = false
                    updateBtnID. visible = false
                }

            }
        }

        Timer {
            id: settingsTimer
            interval: 1000 // 1 ثانیه
            repeat: false
            onTriggered: {
                SettingsManager.setValue("patient/isPatient", isPatient,"Patient")
                SettingsManager.setValue("patient/keyid", keyid,"Patient")
                SettingsManager.setValue("patient/bedNo", bedNo,"Patient")
                SettingsManager.setValue("patient/roomNo", roomNo,"Patient")
                SettingsManager.setValue("patient/patientId", patientId,"Patient")
                SettingsManager.setValue("patient/gender", gender,"Patient")
                SettingsManager.setValue("patient/category", category,"Patient")
                SettingsManager.setValue("patient/dOB", dOB,"Patient")
                SettingsManager.setValue("patient/firstName", firstName,"Patient")
                SettingsManager.setValue("patient/lastName", lastName,"Patient")
                SettingsManager.setValue("patient/height", pheight,"Patient")
                SettingsManager.setValue("patient/weight", pweight,"Patient")
                SettingsManager.setValue("patient/bloodType", bloodType,"Patient")
                SettingsManager.setValue("patient/dischargeTime", dischargeTime,"Patient")
            }
        }
    }

    model: VisualItemModel {

        TableModel {
            model:  profile

            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }

        TableModel {
            model:  patientsList

            headers: []
            visibleHeader: false
            headerSpace: width / 4.4
            spacing: 25
        }

    }
    function tabChangeCallback() {
        if(GeneralSetting.menu.name === name    && GeneralSetting.menu.opened){
            //            if(!isOnInit) onInit()
            //            isOnInit = true

            //            console.log(GeneralSetting.menu.currentTab)
            switch (GeneralSetting.menu.currentTab){
            case tabs[0]:
                if(isPatient){
                    saveBtnID.visible = false
                    dischargebtn.visible = true
                    updateBtnID. visible = true
                }else{
                    saveBtnID.visible = true
                    dischargebtn.visible = false
                    updateBtnID. visible = false
                }
                deleteBtnID. visible = false
                break;

            case tabs[1]:
                saveBtnID.visible = false
                dischargebtn.visible = false
                updateBtnID. visible = false
                deleteBtnID. visible = true



                dsDB.dbCom.target = Enumerations.DBCOMTARGET_PATIENTLIST
                dsDB.emit_dbCom()
                break;
            }
        }
    }

    Component.onCompleted: {
        Qt.callLater(function() {
            GeneralSetting.menu.currentTabChanged.connect(tabChangeCallback);
        });
    }


    initialize:Item {
        Connections {
            target: dsDevice
            function onInitialize(){
                Qt.callLater(init);
             //   console.log("Patient Initialize")
            }
        }

    }
}
