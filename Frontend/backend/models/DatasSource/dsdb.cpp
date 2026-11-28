#include "dsdb.h"

DSDB::DSDB(QObject *parent)
    : QObject{parent}
{
}

void DSDB::getParameterList()
{
     emit parameterListDataChanged(m_PatientList);
}

void DSDB::getDBCom(RepDBCom value)
{
    if(value.target () == DBCOMTARGET_TABULARTRENDS_NOACTION){
        emit tabularTrendsChanged(value);
    }

    if(value.target () == DBCOMTARGET_GRAPHICALTRENDS_NOACTION){
         emit graphicalTrendsChanged(value);
    }
    if(value.target () == DBCOMTARGET_TrendEventSignal_NOACTION){
         emit eventTrendsChanged(value);
    }
    if(value.target () == DBCOMTARGET_Disclosure_NOACTION){
         emit disclosureDataChanged(value);
    }
    if(value.target () == DBCOMTARGET_RawEcgExport_NOACTION){
         emit rawEcgExportChanged(value);
    }
    if(value.target () == DBCOMTARGET_RawEcgRecord_NOACTION){
         emit rawEcgRecordChanged(value);
    }
    if(value.target () == DBCOMTARGET_PatientList_NOACTION){
        qDebug()<<"DBCOMTARGET_PatientList_NOACTION";
         emit parameterListDataChanged(value);

        m_PatientList = value;

    }
}




