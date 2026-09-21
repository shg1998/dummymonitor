#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "backend/models/DatasSource/Module/dsecg.h"
#include "qobject.h"
#include "qthread.h"

class Controller : public QObject {
    Q_OBJECT
  public:
    Controller() {
      w = new DSEcg;
      t = new QThread;
      w->moveToThread(t);
      connect(this, SIGNAL(start(QtCharts::QAbstractSeries *GraphI)), w, SLOT(updateECG(QtCharts::QAbstractSeries *GraphI)));
      connect(w, SIGNAL(result(QtCharts::QAbstractSeries *GraphI)), this, SIGNAL(result(QtCharts::QAbstractSeries *GraphI)));
      t->start();
    }
  private:
    DSEcg * w;
    QThread * t;
  signals:
    void start(QtCharts::QAbstractSeries *GraphI);
    void result(QtCharts::QAbstractSeries *GraphI);
};

#endif // CONTROLLER_H
