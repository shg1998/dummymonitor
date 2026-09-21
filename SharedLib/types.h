#ifndef __TYPES_H
#define __TYPES_H


#define ECG_DATA_TYPE       quint8
#define ECG_RAWDATA_TYPE    quint16
#define ECG_SM12_DATA_TYPE  quint32
#define RESP_DATA_TYPE      quint8
#define IBP_DATA_TYPE       quint16
#define SPO2_DATA_TYPE      quint8
#define CO_DATA_TYPE        quint16
#define Gas_DATA_TYPE       quint8

#define IBP_BLANK_NUMBER        9999
#define IBP_INVALID_NUMBER      9998

#define RESP_BLANK_NUMBER        255
#define RESP_INVALID_NUMBER      254

#define TEMP_BLANK_NUMBER        255

#define ECG_INVALID_NUMBER      -1
#define ST_BLANK_NUMBER        9999

#define SPO2_INVALID_NUMBER      0

//Down Sample
#define IMPOSSIBLE_MAX   8388607
#define IMPOSSIBLE_MIN   -8388607



#endif // GLOBAL_H
