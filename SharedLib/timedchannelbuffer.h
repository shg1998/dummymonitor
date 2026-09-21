// timedchannelbuffer.h
#ifndef TIMEDCHANNELBUFFER_H
#define TIMEDCHANNELBUFFER_H

#include "QtConcurrent/qtconcurrentrun.h"
#include "bufferbase.h"
#include <QVector>
#include <QFile>
#include <QTextStream>
#include "recordercoordinator.h"
#include <QMutex>

template<typename T>
class TimedChannelBuffer : public BufferBase
{
public:
    explicit TimedChannelBuffer(const QString &filename = "", QObject *parent = nullptr)
        : BufferBase(filename, parent)
    {
//        auto* coord = RecorderCoordinator::instance();
//        connect(coord, &RecorderCoordinator::recordingStarted,
//                this, &TimedChannelBuffer::startRecording);
//        connect(coord, &RecorderCoordinator::recordingStopped,
//                this, &TimedChannelBuffer::stopAndSave);
    }


    // اضافه کردن یک نمونه
    void append(const T &sample) {
        if (isRecording()) {
            QtConcurrent::run([this, sample]() {
                QMutexLocker locker(&m_mutex);
                m_buffer.append(sample);
            });
        }
    }

    // اضافه کردن چند نمونه
    void append(const QVector<T> &samples) {
        if (isRecording()) {
            // کپی برداری برای امنیت
            QVector<T> copy = samples;
            QtConcurrent::run([this, copy]() {
                QMutexLocker locker(&m_mutex);
                m_buffer.append(copy);
            });
        }
    }

    // پیاده‌سازی متدهای خالص از کلاس پایه
    bool saveToFile() override {
        if (m_filename.isEmpty()) {
            qWarning() << "نام فایل تنظیم نشده";
            return false;
        }

        // 1. تمام appendهای در صف QtConcurrent تموم بشن (اختیاری ولی امن)
        QThreadPool::globalInstance()->waitForDone();

        // 2. فایل‌نویسی را به یک نخ دیگر بفرست
        QtConcurrent::run([this]() {
            QMutexLocker locker(&m_mutex);  // قفل بافر برای امنیت

            if (m_buffer.isEmpty()) {
                qDebug() << "بافر خالی است:" << m_filename;
                return;
            }

            QFile file(m_filename);
            if (!file.open(QFile::WriteOnly | QFile::Text)) {
                qWarning() << "خطا در باز کردن فایل" << m_filename;
                return;
            }

            QTextStream out(&file);
            for (const T &val : m_buffer) {
                out << val << "\n";
            }
            file.close();

            qDebug() << "ذخیره شد:" << m_buffer.size() << "نمونه در" << m_filename;
            m_buffer.clear();   // پاک‌سازی داخل قفل
        });

        return true;  // بلافاصله برمی‌گردد، UI آزاد می‌ماند
    }

    void clearBuffer() override {
        QMutexLocker locker(&m_mutex);
        m_buffer.clear();
    }

private:
    QVector<T> m_buffer;
    QMutex m_mutex;
};


#endif
