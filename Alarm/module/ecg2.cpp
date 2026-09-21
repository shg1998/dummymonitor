#include "ecg2.h"

ecg2::ecg2()
{

}

void ecg2::print_log()
{
    output OO = output();
    qDebug() << "class ecg2 constructed. \tinherited from IModuleAlarm. \tno function to implement.";
    qDebug() << "the struct <output> is available";
    qDebug() << "output.parameterName = " << OO.parameterName;
}
