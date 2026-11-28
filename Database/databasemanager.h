#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMutex>
#include <QMutexLocker>
#include <QThread>
#include <QHash>
#include <QDateTime>
#include <QTimer>
#include <QDebug>

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    enum ConnectionType {
        WRITE_CONNECTION,
        READ_CONNECTION
    };

    // دسترسی به instance یکتا
    static DatabaseManager& instance();

    // دریافت connection بر اساس نوع
    QSqlDatabase getConnection(ConnectionType type = READ_CONNECTION);

    // متدهای صریح برای راحتی استفاده
    QSqlDatabase getWriteConnection();
    QSqlDatabase getReadConnection();

    // A private read-only connection for a long job running in its own thread (e.g. the USB export).
    // It is NOT part of the pool (so it can never evict the connections used by the other readers).
    // The caller must close it and call QSqlDatabase::removeDatabase(name) when finished.
    QSqlDatabase createDedicatedReadConnection(const QString& name) { return createConnection(name, true); }

    // مدیریت prepared statements
    QString getPreparedStatement(const QString& key);
    void setPreparedStatement(const QString& key, const QString& sql);

    // مدیریت connection ها
    void closeAllConnections();
    bool isHealthy();

    // تنظیمات
    void setMaxReadConnections(int max) { m_readPool.maxConnections = max; }
    int activeConnectionsCount();

    // Database initialization
    bool ensureDatabaseExists();
    bool testConnection();

signals:
    void connectionError(const QString& error);
    void connectionEstablished(const QString& connectionName);

private:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();

    // جلوگیری از کپی (Singleton pattern)
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    // ایجاد و مدیریت connection
    QSqlDatabase createConnection(const QString& name, bool readOnly = false);
    void cleanupOldConnections();
    void optimizeConnection(QSqlDatabase& db, bool readOnly);

    // ساختار Connection Pool
    struct ConnectionPool {
        QMutex mutex;
        QHash<quintptr, QPair<QSqlDatabase, QDateTime>> connections; // threadId -> (db, lastUsed)
        int maxConnections;

        ConnectionPool() : maxConnections(1) {}
    };

    ConnectionPool m_writePool;  // فقط 1 connection
    ConnectionPool m_readPool;   // حداکثر 4 connection

    QHash<QString, QString> m_preparedStatements;
    QMutex m_statementsMutex;

    // اطلاعات اتصال
    QString m_host;
    QString m_database;
    QString m_username;
    QString m_password;

    static const int CONNECTION_IDLE_TIMEOUT = 300; // 5 دقیقه
    static const int CLEANUP_INTERVAL = 60000;      // 1 دقیقه
};

#endif // DATABASEMANAGER_H
