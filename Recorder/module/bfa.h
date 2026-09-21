#ifndef BFA_H
#define BFA_H

#include <QObject>

class Bfa : public QObject
{
    Q_OBJECT
public:
    explicit Bfa(QObject *parent = nullptr);

public Q_SLOTS:
                // Receive from Server to  //ui

signals:
};

#endif // BFA_H
