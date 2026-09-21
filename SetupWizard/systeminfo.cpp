#include "systeminfo.h"
#include <QRegularExpression>

SystemInfo::SystemInfo(QObject *parent) : QObject(parent) {}

void SystemInfo::refresh()
{
    QtConcurrent::run([=]() {
        QProcess process;
        process.start("/bin/bash", QStringList() << "-c" <<
            "echo CPU_TEMP:$(cat /sys/class/thermal/thermal_zone0/temp 2>/dev/null || echo 0);"
            "echo CPU_CORES:$(nproc);"
            "echo CPU_MODEL:$(lscpu | grep 'Model name' | cut -d':' -f2 | xargs);"
            "echo RAM_TOTAL:$(free -m | awk '/Mem:/{print $2}');"
            "echo RAM_USED:$(free -m | awk '/Mem:/{print $3}');"
            "echo RAM_PERCENT:$(free -m | awk '/Mem:/{printf \"%.0f\", $3/$2*100}');"
            "echo STORAGE_TOTAL:$(df -h / | awk 'NR==2{print $2}');"
            "echo STORAGE_USED:$(df -h / | awk 'NR==2{print $3}');"
            "echo STORAGE_PERCENT:$(df -h / | awk 'NR==2{print $5}' | tr -d '%');"
            "echo OS_NAME:$(lsb_release -ds 2>/dev/null || echo 'Ubuntu');"
            "echo KERNEL:$(uname -r)");
        process.waitForFinished(5000);
        QString output = process.readAllStandardOutput();
        parseOutput(output);
        emit infoChanged();
    });
}

void SystemInfo::parseOutput(const QString &output)
{
    // Parse key:value pairs
    QMap<QString, QString> map;
    const QStringList lines = output.split('\n', Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        int colonIdx = line.indexOf(':');
        if (colonIdx > 0) {
            QString key = line.left(colonIdx).trimmed();
            QString value = line.mid(colonIdx + 1).trimmed();
            map[key] = value;
        }
    }

    // CPU temp: raw value is millidegrees Celsius, convert
    bool ok;
    int tempMilli = map.value("CPU_TEMP", "0").toInt(&ok);
    if (ok && tempMilli > 0) {
        double tempC = tempMilli / 1000.0;
        m_cpuTemp = QString::number(tempC, 'f', 1) + "°C";
    } else {
        m_cpuTemp = "N/A";
    }

    m_cpuCores = map.value("CPU_CORES", "0").toInt();
    m_cpuModel = map.value("CPU_MODEL", "Unknown");
    m_ramTotal = map.value("RAM_TOTAL", "0") + " MB";
    m_ramUsed = map.value("RAM_USED", "0") + " MB";
    m_ramPercent = map.value("RAM_PERCENT", "0").toInt();
    m_storageTotal = map.value("STORAGE_TOTAL", "0");
    m_storageUsed = map.value("STORAGE_USED", "0");
    m_storagePercent = map.value("STORAGE_PERCENT", "0").toInt();
    m_osName = map.value("OS_NAME", "Ubuntu");
    m_kernelVersion = map.value("KERNEL", "Unknown");
}
