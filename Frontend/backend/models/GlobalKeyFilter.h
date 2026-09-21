#ifndef GLOBALKEYFILTER_H
#define GLOBALKEYFILTER_H
#include "qcoreevent.h"
#include "qevent.h"
#include <QObject>
class GlobalKeyFilter : public QObject
{
    Q_OBJECT
public:
    explicit GlobalKeyFilter(QObject *parent = nullptr) : QObject(parent) {}

signals:
    void f2Pressed();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (event->type() == QEvent::KeyPress) {
            QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
            if (keyEvent->key() == Qt::Key_F2) {
                emit f2Pressed();
                return true;
            }
        }
        return QObject::eventFilter(obj, event);
    }
};
#endif // GLOBALKEYFILTER_H
