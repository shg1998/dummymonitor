#ifndef MYTRANSLATOR_H
#define MYTRANSLATOR_H

#include <QObject>
#include <QGuiApplication>
#include <QTranslator>

class MyTranslator: public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString emptyString READ getEmptyString  NOTIFY languageChanged)
public:
    explicit MyTranslator(QGuiApplication* app){mApp = app;}
    QString getEmptyString(){return "";}

signals:
     void languageChanged();

public slots:
     void updateLanguage(int lang);

private:
     QGuiApplication* mApp;
     QTranslator mTranslator;


};

#endif // MYTRANSLATOR_H
