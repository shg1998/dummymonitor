#include "mytranslator.h"
#include "qapplication.h"
#include "qdebug.h"
#include <QLocale>

void MyTranslator::updateLanguage(int lang)
{
    qDebug()<<"********************** Translator";

    try {
        switch (lang) {
        case QLocale::Persian:
            qDebug()<<lang;

            if (mTranslator.load(":/Persian.qm")) {
                mApp->installTranslator(&mTranslator);
            }
            break;
        default:
            mApp->removeTranslator(&mTranslator);
            break;
        }
        emit languageChanged();

    } catch (...) {
        qCritical() << "An exception occurred during language update.";
    }
}
