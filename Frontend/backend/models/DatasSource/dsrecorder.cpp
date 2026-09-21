#include "dsrecorder.h"

DSRecorder::DSRecorder(QObject *parent)
    : QObject(parent)
{

}

void DSRecorder::getRecSetting(RepRecorderSetting value)
{
    m_recorderSetting = value;
    emit_recorderSetting ();
}

void DSRecorder::getNibpLSetting(RepNIBPListSetting value)
{
    qDebug() << "getNibpLSetting";
    m_nibpListSetting = value;
    emit_nibpListSetting ();
}
