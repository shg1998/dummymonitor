#include "databasemanager.h"
#include <QSqlError>
#include <QTimer>

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
    , m_host("localhost")
    , m_database("med_device")
    , m_username("meduser")
    , m_password("010203")
{
    m_writePool.maxConnections = 1;  // فقط یک writer
    m_readPool.maxConnections = 2;   // تا 4 reader

    qDebug() << "[DatabaseManager] Initialized with Write/Read separation";
    qDebug() << "[DatabaseManager] Max connections: Write=1, Read=4";

    // تایمر برای پاک‌سازی connection های بلااستفاده
    QTimer* cleanupTimer = new QTimer(this);
    connect(cleanupTimer, &QTimer::timeout,
            this, &DatabaseManager::cleanupOldConnections);
    cleanupTimer->start(CLEANUP_INTERVAL);
}

DatabaseManager::~DatabaseManager()
{
    closeAllConnections();
    qDebug() << "[DatabaseManager] Destroyed";
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

QSqlDatabase DatabaseManager::getWriteConnection()
{
    return getConnection(WRITE_CONNECTION);
}

QSqlDatabase DatabaseManager::getReadConnection()
{
    return getConnection(READ_CONNECTION);
}

QSqlDatabase DatabaseManager::getConnection(ConnectionType type)
{
    ConnectionPool& pool = (type == WRITE_CONNECTION) ? m_writePool : m_readPool;
    QMutexLocker locker(&pool.mutex);

    quintptr threadId = reinterpret_cast<quintptr>(QThread::currentThreadId());
    QString prefix = (type == WRITE_CONNECTION) ? "write" : "read";
    QString connectionName = QString("%1_thread_%2").arg(prefix).arg(threadId);

    // اگر connection برای این thread وجود دارد
    if (pool.connections.contains(threadId)) {
        auto& pair = pool.connections[threadId];
        QSqlDatabase& db = pair.first;

        if (db.isOpen() && db.isValid()) {
            // به‌روزرسانی زمان آخرین استفاده
            pair.second = QDateTime::currentDateTime();
            return db;
        } else {
            // connection خراب است، حذف کن
            qWarning() << "[DatabaseManager] Invalid connection detected:" << connectionName;
            db.close();
            QSqlDatabase::removeDatabase(connectionName);
            pool.connections.remove(threadId);
        }
    }

    // بررسی محدودیت تعداد connection
    if (pool.connections.size() >= pool.maxConnections) {
        if (type == WRITE_CONNECTION) {
            qCritical() << "[DatabaseManager] Write connection already exists!";
            // این نباید اتفاق بیفتد - یعنی یک thread دیگر دارد می‌نویسد
            return QSqlDatabase();
        }

        // برای read pool، اگر پر شد، قدیمی‌ترین را ببند
        quintptr oldestThreadId = 0;
        QDateTime oldestTime = QDateTime::currentDateTime();

        for (auto it = pool.connections.begin(); it != pool.connections.end(); ++it) {
            if (it.value().second < oldestTime) {
                oldestTime = it.value().second;
                oldestThreadId = it.key();
            }
        }

        if (oldestThreadId != 0) {
            qDebug() << "[DatabaseManager] Read pool full, closing oldest connection";
            QString oldName = QString("read_thread_%1").arg(oldestThreadId);
            pool.connections[oldestThreadId].first.close();
            QSqlDatabase::removeDatabase(oldName);
            pool.connections.remove(oldestThreadId);
        }
    }

    // ایجاد connection جدید
    bool readOnly = (type == READ_CONNECTION);
    QSqlDatabase db = createConnection(connectionName, readOnly);

    if (db.isValid() && db.isOpen()) {
        pool.connections.insert(threadId, qMakePair(db, QDateTime::currentDateTime()));

        emit connectionEstablished(connectionName);
        qDebug() << "[DatabaseManager]" << prefix << "connection created:"
                 << connectionName
                 << "| Total in pool:" << pool.connections.size();

        return db;
    }

    qCritical() << "[DatabaseManager] Failed to create" << prefix << "connection";
    return QSqlDatabase();
}

QSqlDatabase DatabaseManager::createConnection(const QString& name, bool readOnly)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL", name);
    db.setHostName(m_host);
    db.setDatabaseName(m_database);
    db.setUserName(m_username);
    db.setPassword(m_password);

    // تنظیمات اتصال برای Raspberry Pi
    QString options =
            "MYSQL_OPT_RECONNECT=1;"
            "MYSQL_OPT_CONNECT_TIMEOUT=5;"
            "MYSQL_OPT_READ_TIMEOUT=10;"
            "MYSQL_OPT_WRITE_TIMEOUT=10;";
            // "CLIENT_COMPRESS=1;"
            // "MYSQL_OPT_LOCAL_INFILE=0";

    db.setConnectOptions(options);

    if (!db.open()) {
        QString error = db.lastError().text();
        qCritical() << "[DatabaseManager] Connection failed:" << error;
        emit connectionError(error);
        return QSqlDatabase();
    }

    // بهینه‌سازی connection
    optimizeConnection(db, readOnly);

    qDebug() << "[DatabaseManager] Connection opened:" << name
             << (readOnly ? "(READ-ONLY)" : "(WRITE)");

    return db;
}

void DatabaseManager::optimizeConnection(QSqlDatabase& db, bool readOnly)
{
    QSqlQuery query(db);

    if (readOnly) {
        // بهینه‌سازی برای read-only
        query.exec("SET SESSION TRANSACTION READ ONLY");
        query.exec("SET SESSION query_cache_type = ON");
        query.exec("SET SESSION query_cache_limit = 2M");
    } else {
        // بهینه‌سازی برای write
        query.exec("SET SESSION autocommit = 1");
        query.exec("SET SESSION innodb_flush_log_at_trx_commit = 2");
        query.exec("SET SESSION sync_binlog = 0");
    }

    // تنظیمات عمومی
    query.exec("SET SESSION sql_mode = 'NO_AUTO_VALUE_ON_ZERO'");
    query.exec("SET SESSION wait_timeout = 300");
    query.exec("SET SESSION interactive_timeout = 300");
    query.exec("SET SESSION max_allowed_packet = 16777216"); // 16MB
}

void DatabaseManager::cleanupOldConnections()
{
    QDateTime now = QDateTime::currentDateTime();

    // پاک‌سازی read pool
    {
        QMutexLocker locker(&m_readPool.mutex);
        QList<quintptr> toRemove;

        for (auto it = m_readPool.connections.begin();
             it != m_readPool.connections.end(); ++it) {

            qint64 idleSeconds = it.value().second.secsTo(now);

            if (idleSeconds > CONNECTION_IDLE_TIMEOUT) {
                toRemove.append(it.key());
            }
        }

        for (quintptr threadId : toRemove) {
            QString connName = QString("read_thread_%1").arg(threadId);
            qDebug() << "[DatabaseManager] Closing idle read connection:" << connName;

            m_readPool.connections[threadId].first.close();
            QSqlDatabase::removeDatabase(connName);
            m_readPool.connections.remove(threadId);
        }

        if (!toRemove.isEmpty()) {
            qDebug() << "[DatabaseManager] Cleaned up" << toRemove.size()
                     << "idle connections. Active reads:" << m_readPool.connections.size();
        }
    }

    // Write connection معمولاً نباید بسته شود چون دائماً فعال است
}

void DatabaseManager::closeAllConnections()
{
    qDebug() << "[DatabaseManager] Closing all connections...";

    // بستن write connections
    {
        QMutexLocker locker(&m_writePool.mutex);
        for (auto it = m_writePool.connections.begin();
             it != m_writePool.connections.end(); ++it) {

            QString connName = QString("write_thread_%1").arg(it.key());
            it.value().first.close();
            QSqlDatabase::removeDatabase(connName);
        }
        m_writePool.connections.clear();
    }

    // بستن read connections
    {
        QMutexLocker locker(&m_readPool.mutex);
        for (auto it = m_readPool.connections.begin();
             it != m_readPool.connections.end(); ++it) {

            QString connName = QString("read_thread_%1").arg(it.key());
            it.value().first.close();
            QSqlDatabase::removeDatabase(connName);
        }
        m_readPool.connections.clear();
    }

    qDebug() << "[DatabaseManager] All connections closed";
}

bool DatabaseManager::isHealthy()
{
    int validConnections = 0;

    {
        QMutexLocker locker(&m_writePool.mutex);
        for (const auto& pair : m_writePool.connections) {
            if (pair.first.isValid() && pair.first.isOpen()) {
                validConnections++;
            }
        }
    }

    {
        QMutexLocker locker(&m_readPool.mutex);
        for (const auto& pair : m_readPool.connections) {
            if (pair.first.isValid() && pair.first.isOpen()) {
                validConnections++;
            }
        }
    }

    return validConnections > 0;
}

int DatabaseManager::activeConnectionsCount()
{
    int count = 0;

    {
        QMutexLocker locker(&m_writePool.mutex);
        count += m_writePool.connections.size();
    }

    {
        QMutexLocker locker(&m_readPool.mutex);
        count += m_readPool.connections.size();
    }

    return count;
}

QString DatabaseManager::getPreparedStatement(const QString& key)
{
    QMutexLocker locker(&m_statementsMutex);
    return m_preparedStatements.value(key, QString());
}

void DatabaseManager::setPreparedStatement(const QString& key, const QString& sql)
{
    QMutexLocker locker(&m_statementsMutex);
    m_preparedStatements[key] = sql;
}

bool DatabaseManager::ensureDatabaseExists()
{
    // اتصال به MySQL بدون انتخاب database
    QSqlDatabase tempDb = QSqlDatabase::addDatabase("QMYSQL", "temp_create_db");
    tempDb.setHostName(m_host);
    tempDb.setUserName(m_username);
    tempDb.setPassword(m_password);

    if (!tempDb.open()) {
        qCritical() << "[DatabaseManager] Cannot connect to server:"
                    << tempDb.lastError().text();
        QSqlDatabase::removeDatabase("temp_create_db");
        return false;
    }

    QSqlQuery query(tempDb);
    QString createDb = QString(
                "CREATE DATABASE IF NOT EXISTS `%1` "
                "CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci"
                ).arg(m_database);

    bool success = query.exec(createDb);

    if (!success) {
        qCritical() << "[DatabaseManager] CREATE DATABASE failed:"
                    << query.lastError().text();
    } else {
        qDebug() << "[DatabaseManager] Database ensured:" << m_database;
    }

    tempDb.close();
    QSqlDatabase::removeDatabase("temp_create_db");

    return success;
}

bool DatabaseManager::testConnection()
{
    QSqlDatabase db = getWriteConnection();

    if (!db.isValid() || !db.isOpen()) {
        qWarning() << "[DatabaseManager] Test connection failed";
        return false;
    }

    QSqlQuery query(db);
    if (!query.exec("SELECT 1")) {
        qWarning() << "[DatabaseManager] Test query failed:"
                   << query.lastError().text();
        return false;
    }

    qDebug() << "[DatabaseManager] Connection test: OK";
    return true;
}
