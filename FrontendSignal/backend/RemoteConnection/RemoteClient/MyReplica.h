#include <QtRemoteObjects>
#include <QDebug>

class MyReplica : public QRemoteObjectReplica {
    Q_OBJECT
public:
    using QRemoteObjectReplica::QRemoteObjectReplica;

    bool isManuallyInitialized() const { return m_initialized; }

    void manualInitialize() {
        if (!m_initialized) {
            m_initialized = true;
            emit initialized(); // سیگنال دستی
            qDebug() << "Replica manually initialized!";
        }
    }

signals:
    void initialized(); // سیگنال بازتعریف شده

private:
    bool m_initialized = false; // حالت مقداردهی اولیه
};
