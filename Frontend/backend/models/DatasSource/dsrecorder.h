#ifndef DSRECORDER_H
#define DSRECORDER_H

#include <QObject>
#include <QQmlPropertyMap>
#include "rep_ipcGlobal_merged.h"
#include "extra/propertyhelper.h"

class DSRecorder: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    REP_PROPERTY(RepRecorderSetting,recorderSetting,RecorderSetting,MANUAL_EMIT)
    REP_PROPERTY(RepNIBPListSetting,nibpListSetting,NIBPListSetting,MANUAL_EMIT)

    QML_EMIT(RepRecorderSetting,recorderSetting)
    QML_EMIT(RepNIBPListSetting,nibpListSetting)

    public:
        explicit DSRecorder(QObject *parent = nullptr);


public Q_SLOTS:
    // Receive from Server to  //ui
    void getRecSetting(RepRecorderSetting value);
    void getNibpLSetting(RepNIBPListSetting value);

Q_SIGNALS:

private:

};

#endif // DSRECORDER_H
