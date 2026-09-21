#include <QUrl>
#include <QDebug>
#include <QFontDatabase>
#include <QObject>
//#include <QQmlFile>
#include "qfontloader.h"


QFontLoader::QFontLoader(QObject *parent) : QObject(parent)
{

}

QFontLoader::~QFontLoader()
{

}

QUrl QFontLoader::source() const
{
    return m_source;
}
QString QFontLoader::urlToLocalFileOrQrc(const QUrl &url)
{
    if (url.isLocalFile()) {
        return url.toLocalFile();
    } else if (url.scheme() == "qrc") {
        return ":" + url.path();
    }
    return QString();
}
void QFontLoader::setSource(const QUrl &url)
{
      if (url == m_source)
          return;
      m_source = url;
      Q_EMIT sourceChanged();
      QString localFile = urlToLocalFileOrQrc(m_source);
      if (!localFile.isEmpty()) {
              int id = QFontDatabase::addApplicationFont(localFile);
              if (id != -1) {
                  updateFontInfo(QFontDatabase::applicationFontFamilies(id).at(0), Ready);
              } else {
                  updateFontInfo(QString(), Error);
              }
      }
}

QString QFontLoader::name() const
{
return m_name;
}

void QFontLoader::setName(const QString &name)
{

      if (m_name == name)
          return;
      m_name = name;
      Q_EMIT nameChanged();
      m_status = Ready;
      Q_EMIT statusChanged();
}

QFontLoader::Status QFontLoader::status() const
{
 return m_status;
}

void QFontLoader::updateFontInfo(const QString &name, Status status)
{

       if (name != m_name) {
            m_name = name;
           Q_EMIT nameChanged();
       }
       if (status != m_status) {
           if (status == Error)
               //qDebug() << "Cannot load font: \"" << name << '"';
           m_status = status;
           Q_EMIT statusChanged();
       }
   }
