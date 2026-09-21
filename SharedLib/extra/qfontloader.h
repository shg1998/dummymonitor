#ifndef QFONTLOADER_H
#define QFONTLOADER_H

#include <QObject>
#include <QUrl>



class QFontLoader : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QUrl source READ source WRITE setSource NOTIFY sourceChanged)
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(Status status READ status NOTIFY statusChanged)


public:
    explicit QFontLoader(QObject *parent = nullptr);
    ~QFontLoader();

    enum Status { Null = 0, Ready, Loading, Error };
    Q_ENUM(Status)


    QUrl source() const;
    Status status() const;
    QString name() const;

    void setName(const QString &name);
     void setSource(const QUrl &url);


private Q_SLOTS:
    void updateFontInfo(const QString&name, QFontLoader::Status);
    QString urlToLocalFileOrQrc(const QUrl &url);
Q_SIGNALS:
    void sourceChanged();
    void nameChanged();
    void statusChanged();


private:
    Status m_status;
    QString m_name;
    QUrl m_source;
};



#endif // QFONTLOADER_H
