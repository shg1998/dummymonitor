#ifndef SETTINGMANAGER_H
#define SETTINGMANAGER_H

#include "qtconcurrentrun.h"
#include <QSettings>
#include <QString>
#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QObject>
#include <QJSValue>

#include <enumeration/eecg.h>
#include <enumeration/espo2.h>
#include <enumeration/eresp.h>
#include <enumeration/etemp.h>
#include <enumeration/eibp.h>
#include <enumeration/enibp.h>
#include <enumeration/eui.h>
using namespace EnumECG;
using namespace EnumSPO2;
using namespace EnumRESP;
using namespace EnumTEMP;
using namespace EnumIBP;
using namespace EnumNIBP;
using namespace EnumUI;


class SettingsManager : public QObject {
    Q_OBJECT
public:
    static  SettingsManager* instance(const QString &profileName = "default",
                             QSettings::Format format = QSettings::IniFormat,
                             QSettings::Scope scope = QSettings::UserScope,
                             const QString &organization = "SAADAT.CO",
                             const QString &application = "MyApp",
                             const QString &domain = "saadatco.com",
                             const QString &version = "v1.0.0",
                             QObject *parent = nullptr){
        static SettingsManager *instance = nullptr;
        if (instance == nullptr) {
            instance = new SettingsManager(profileName, format, scope, organization, application, domain, version, parent);
        }
        return instance;
    }


    Q_INVOKABLE QVariant getValue(const QString &key ,const QVariant &defaultValue = QVariant(),const qint8 &type = QSETTING_TYPE_STRING,const QString &group = "General") {
        QVariant value;
        bool pendingFound = false;
        {
            // a value that has been set but is not written yet is the current value (setValue returns before the
            // write): answer with it, and without taking the mutex that the disk write holds
            QMutexLocker pendingLocker(&pendingMutex);
            for (int i = pending.size() - 1; i >= 0; --i) {
                if (pending.at(i).key == key && pending.at(i).group == group) {
                    value = pending.at(i).value;
                    pendingFound = true;
                    break;
                }
            }
        }
        if (!pendingFound) {
            QMutexLocker locker(&mutex);
            settings->beginGroup(group);
            value = settings->value(key, defaultValue);
            settings->endGroup();
        }

        switch (type) {
        case QSETTING_TYPE_STRING: return value.toString();
        case QSETTING_TYPE_BOOL: return value.toBool();
        case QSETTING_TYPE_INT: return value.toInt();
        case QSETTING_TYPE_FLOAT: return value.toFloat();
        case QSETTING_TYPE_List:return value.toStringList();
        default: return defaultValue;
        }
    }

    Q_INVOKABLE void setValue(const QString &key, const QVariant &v, const QString &group = "General") {
        // JS arrays/objects from QML may arrive as QJSValue, which QSettings cannot save (read back as invalid)
        const QVariant value = v.userType() == qMetaTypeId<QJSValue>() ? v.value<QJSValue>().toVariant() : v;
        bool startFlush = false;
        {
            QMutexLocker pendingLocker(&pendingMutex);
            pending.append({group, key, value});
            if (!flushScheduled) {
                flushScheduled = true;
                startFlush = true;
            }
        }
        if (startFlush)
            QtConcurrent::run([this]() { flushPending(); });
    }

    Q_INVOKABLE void beginGroup(const QString &group) {
        settings->beginGroup(group);
    }

    Q_INVOKABLE void endGroup() {
        settings->endGroup();
    }

    Q_INVOKABLE void reset() {
        QString configDirPath = QDir::homePath() + "/.config/" + organizationName;
        QDir configDir(configDirPath);
        if (configDir.exists()) {
            QStringList files = configDir.entryList(QDir::Files);
            for (const QString &file : files) {
                QFile::remove(configDir.filePath(file));
            }
        }
        setProfile("default");
        qDebug() << "Default profile recreated.";
    }

    Q_INVOKABLE void setProfile(const QString &profileName) {
        if (currentProfileName == profileName) {
            qDebug() << "Profile is already set to:" << profileName;
            return; // Avoid redundant reloading
        }

        currentProfileName = profileName;
        QString configDirPath = QDir::homePath() + "/.config/" + organizationName;
        QDir configDir(configDirPath);
        if (!configDir.exists() && !configDir.mkpath(".")) {
            qWarning() << "Failed to create configuration directory:" << configDirPath;
            return;
        }

        settingsFilePath = configDirPath + "/" + profileName + ".ini";
        delete settings; // Clean up the existing QSettings instance
        settings = new QSettings(settingsFilePath, settingsFormat);

        if (!QFile::exists(settingsFilePath)) {
            createProfile();
        }

        emit profileChanged(profileName); // Notify listeners of profile change
        qDebug() << "Profile Switched:" << profileName;
    }

    QString getCurrentProfileName() const {
        return currentProfileName;
    }

    QString getSettingsFilePath() const {
        return settingsFilePath;
    }

signals:
    void profileChanged(const QString &newProfileName);
    void valueChanged(const QString &key, const QVariant &value);
    void groupValueChanged(const QString &groupName, const QString &key, const QVariant &value);

private:
    explicit SettingsManager(const QString &profileName = "default",
                                 QSettings::Format format = QSettings::IniFormat,
                                 QSettings::Scope scope = QSettings::UserScope,
                                 const QString &organization = "SAADAT.CO",
                                 const QString &application = "MyApp",
                                 const QString &domain = "saadatco.com",
                                 const QString &version = "v1.0.0",
                                 QObject *parent = nullptr)
            : QObject(parent),
              settingsFormat(format),
              settingsScope(scope),
              organizationName(organization),
              applicationName(application),
              organizationDomain(domain),
              applicationVersion(version) {
            setAppInfo(organization, application, domain, version);
            setProfile(profileName.isEmpty() ? "default" : profileName); // Set default profile if none specified
          //  initializeDefaultSettings(); // Initialize settings for first run
        }


    QString currentProfileName;
    QString settingsFilePath;
    QSettings::Format settingsFormat;
    QSettings::Scope settingsScope;
    QString organizationName;
    QString applicationName;
    QString organizationDomain;
    QString applicationVersion;
    QSettings *settings = nullptr;
    QMutex mutex;               // QSettings (and the file) belongs to whoever holds it

    // Values set by setValue that are not in the file yet. At startup the settings pages save dozens of values; each
    // one used to be its own task that rewrote the whole file and waited for the disk (sync) while holding `mutex`, and
    // every getValue of the main thread waited behind them (seconds of "syscall" in the startup profile). Now the values
    // are queued and one task writes everything that has been queued with a single sync. Lock order: mutex, then
    // pendingMutex (getValue never holds both).
    struct PendingWrite {
        QString group;
        QString key;
        QVariant value;
    };
    QMutex pendingMutex;
    QList<PendingWrite> pending;
    bool flushScheduled = false;    // a task is writing the queue (guarded by pendingMutex)

    void flushPending() {
        for (;;) {
            QList<PendingWrite> batch;
            {
                QMutexLocker locker(&mutex);
                {
                    QMutexLocker pendingLocker(&pendingMutex);
                    if (pending.isEmpty()) {
                        flushScheduled = false;
                        return;
                    }
                    batch.swap(pending);
                }
                for (const PendingWrite &write : qAsConst(batch)) {
                    settings->beginGroup(write.group);
                    settings->setValue(write.key, write.value);
                    settings->endGroup();
                }
                settings->sync(); // Ensure changes are written to the file
            }
            for (const PendingWrite &write : qAsConst(batch)) {
                emit groupValueChanged(write.group, write.key, write.value); // Notify group-specific listeners
                emit valueChanged(write.key, write.value); // Notify general listeners
            }
        }
    }

    void createProfile() {
        QFile file(settingsFilePath);
        if (file.open(QIODevice::WriteOnly)) {
            QTextStream out(&file);
            out << "[General]" << Qt::endl;
            file.close();
        } else {
            qWarning() << "Failed to create configuration file:" << settingsFilePath;
        }
    }

    void initializeDefaultSettings();

    void setAppInfo(const QString &organization, const QString &application, const QString &domain, const QString &version) {
        organizationName = organization;
        applicationName = application;
        organizationDomain = domain;
        applicationVersion = version;

        QCoreApplication::setOrganizationName(organizationName);
        QCoreApplication::setApplicationName(applicationName);
        QCoreApplication::setOrganizationDomain(organizationDomain);
        QCoreApplication::setApplicationVersion(applicationVersion);
    }
};


#endif // SETTINGMANAGER_H
