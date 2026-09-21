#ifndef CO_H
#define CO_H

#include <QObject>

class Co : public QObject
{
    Q_OBJECT
public:
    explicit Co(QObject *parent = nullptr);

public Q_SLOTS:


signals:
};

#endif // CO_H
