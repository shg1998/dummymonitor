// PatientSettingHelper.js
.pragma library

function fillPatientSetting(dsPatient, data) {
    dsPatient.patientSetting.bedNo = data.bedNo
    dsPatient.patientSetting.roomNo = data.roomNo
    dsPatient.patientSetting.patientId = data.patientId
    dsPatient.patientSetting.gender = data.gender
    dsPatient.patientSetting.category = data.category
    dsPatient.patientSetting.firstName = data.firstName
    dsPatient.patientSetting.lastName = data.lastName
    dsPatient.patientSetting.height = data.height
    dsPatient.patientSetting.weight = data.weight
    dsPatient.patientSetting.bloodType = data.bloodType
    dsPatient.patientSetting.status = data.status
}

