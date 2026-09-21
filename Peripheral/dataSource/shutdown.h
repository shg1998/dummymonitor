#ifndef SHUTDOWN_H
#define SHUTDOWN_H

#include <QObject>

class shutdown : public QObject
{
    Q_OBJECT
public:
    explicit shutdown(QObject *parent = nullptr);

signals:

};

#endif // SHUTDOWN_H
