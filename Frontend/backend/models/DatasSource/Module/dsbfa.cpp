#include "dsbfa.h"

DSBfa::DSBfa( QObject *parent) :
    QObject(parent)
{

}

void DSBfa::inDataBFA(RepBfa value)
{
    Q_EMIT bfaResultChanged (value);
}

