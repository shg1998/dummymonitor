#ifndef GROUPPROPERTY_H
#define GROUPPROPERTY_H

#include <QObject>
#include <QtQml/qqml.h>
//#include <QQmlParserStatus>

#include "propertyhelper.h"
//#include "qqmlproperty.h"

class GroupProperty : public QObject
{
        Q_OBJECT
        AUTO_PROPERTY(QString,objectName,ObjectName)
        QML_ELEMENT
        public:GroupProperty(QObject *parent = nullptr){}

};



#endif // GROUPPROPERTY_H
