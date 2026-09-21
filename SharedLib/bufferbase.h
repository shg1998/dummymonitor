
#ifndef BUFFERBASE_H
#define BUFFERBASE_H

#include <QObject>
#include <QString>
#include <QDebug>

class BufferBase : public QObject
{
    Q_OBJECT
public:
    explicit BufferBase(const QString &filename, QObject *parent = nullptr)
        : QObject(parent), m_filename(filename), m_isRecording(false) {}

    QString filename() const { return m_filename; }
    void setFilename(const QString &filename) { m_filename = filename; }
    bool isRecording() const { return m_isRecording; }

public slots:
    virtual void startRecording() {
        if (m_filename.isEmpty()) {
            qWarning() << "نام فایل تنظیم نشده، ضبط غیرفعال";
            return;
        }
        m_isRecording = true;
        clearBuffer();
        qDebug() << "شروع ضبط برای" << m_filename;
    }

    virtual void stopAndSave() {
        if (!m_isRecording) return;
        m_isRecording = false;
        saveToFile();
        qDebug () << "saving record";

    }

    // متدهای خالص که باید در کلاس مشتق شده پیاده‌سازی شوند
    virtual bool saveToFile() = 0;
    virtual void clearBuffer() = 0;

protected:
    QString m_filename;
    bool m_isRecording;
};

#endif // BUFFERBASE_H
