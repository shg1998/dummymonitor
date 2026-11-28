#ifndef STARTUPOBJECTS_H
#define STARTUPOBJECTS_H

// Startup diagnostics: how many QML objects does each part of the UI create, and of which types?
// QML calls dsDevice.startupCensus("label", [roots]) / startupCensusEach(...) once everything is built (main.qml,
// runStartupCensus) when BEDUI_CENSUS (or BEDUI_SAMPLE) is set; one journal line per label:
//
//   OBJECTS <label>: total=<objects> types=<distinct types> | <Type> <count>, <Type> <count>, ...
//
// The type names are the QML component names (file names, "DockButton", "QIbp1Item", ...) for components defined in
// QML and the Qt Quick class names ("QQuickText", "QQuickRectangle", ...) for the built-in types. The roots are
// walked through QObject::children() and the visual children of every item (a Loader's item is only a visual
// child). QML singletons are not reachable from the window, they are passed as roots of their own.

#include <QDebug>
#include <QHash>
#include <QMetaObject>
#include <QObject>
#include <QObjectList>
#include <QQuickItem>
#include <QRegularExpression>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVector>

#include <algorithm>

namespace startupobjects {

inline QString typeName(const QObject *object)
{
    QString name = QString::fromLatin1(object->metaObject()->className());
    static const QRegularExpression suffix(QStringLiteral("_QML(TYPE)?_[0-9]+$"));
    name.remove(suffix);
    return name;
}

inline void walk(QObject *object, QHash<QString, int> &counts, QSet<const QObject *> &seen)
{
    if (!object || seen.contains(object))
        return;
    seen.insert(object);
    ++counts[typeName(object)];

    const QObjectList children = object->children();
    for (QObject *child : children)
        walk(child, counts, seen);
    if (QQuickItem *item = qobject_cast<QQuickItem *>(object)) {
        const QList<QQuickItem *> childItems = item->childItems();
        for (QQuickItem *child : childItems)
            walk(child, counts, seen);
    }
}

inline QString summary(const QHash<QString, int> &counts, int maxTypes)
{
    int total = 0;
    QVector<std::pair<int, QString>> sorted;
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        total += it.value();
        sorted.append(std::make_pair(it.value(), it.key()));
    }
    std::sort(sorted.begin(), sorted.end(), [](const std::pair<int, QString> &a, const std::pair<int, QString> &b) {
        return a.first != b.first ? a.first > b.first : a.second < b.second;
    });
    QStringList parts;
    for (int i = 0; i < sorted.size() && i < maxTypes; ++i)
        parts << QStringLiteral("%1 %2").arg(sorted.at(i).second).arg(sorted.at(i).first);
    return QStringLiteral("total=%1 types=%2 | %3").arg(total).arg(counts.size()).arg(parts.join(QStringLiteral(", ")));
}

// all roots together (objects reachable from several roots are counted once)
inline void census(const QString &label, const QVariantList &roots)
{
    QHash<QString, int> counts;
    QSet<const QObject *> seen;
    for (const QVariant &root : roots)
        walk(qvariant_cast<QObject *>(root), counts, seen);
    qInfo().noquote() << QStringLiteral("OBJECTS %1: %2").arg(label, summary(counts, 14));
}

// one line per root, labelled with the root's own type name (the singletons: "Ecg", "Maintenance", ...)
inline void censusEach(const QString &label, const QVariantList &roots)
{
    int index = 0;
    for (const QVariant &root : roots) {
        QObject *object = qvariant_cast<QObject *>(root);
        QHash<QString, int> counts;
        QSet<const QObject *> seen;
        walk(object, counts, seen);
        qInfo().noquote() << QStringLiteral("OBJECTS %1[%2] %3: %4")
                             .arg(label)
                             .arg(index++)
                             .arg(object ? typeName(object) : QStringLiteral("null"), summary(counts, 6));
    }
}

// Images (Image, IconImage, ...): which file or icon, the sourceSize that was asked for and the size that was loaded
// (implicitWidth/Height = the pixmap). A big loaded size next to a small item is wasted memory and time:
//   IMAGES <label>: n=<images> ~<MB> MB | <name or file> asked=<w>x<h> loaded=<w>x<h> x<count>, ... (biggest first)
inline bool isImageBase(const QObject *object)
{
    for (const QMetaObject *meta = object->metaObject(); meta; meta = meta->superClass()) {
        if (qstrcmp(meta->className(), "QQuickImageBase") == 0)
            return true;
    }
    return false;
}

inline void walkImages(QObject *object, QHash<QString, int> &counts, QHash<QString, double> &bytes,
                       QSet<const QObject *> &seen)
{
    if (!object || seen.contains(object))
        return;
    seen.insert(object);

    if (isImageBase(object)) {
        QString what = object->property("name").toString();
        if (what.isEmpty()) {
            what = object->property("source").toUrl().toString();
            what = what.mid(what.lastIndexOf(QLatin1Char('/')) + 1);
        }
        const QSize asked = object->property("sourceSize").toSize();
        const double width = object->property("implicitWidth").toDouble();
        const double height = object->property("implicitHeight").toDouble();
        const QString key = QStringLiteral("%1 asked=%2x%3 loaded=%4x%5")
                .arg(what.isEmpty() ? typeName(object) : what)
                .arg(asked.width()).arg(asked.height())
                .arg(qRound(width)).arg(qRound(height));
        ++counts[key];
        bytes[key] += width * height * 4;
    }

    const QObjectList children = object->children();
    for (QObject *child : children)
        walkImages(child, counts, bytes, seen);
    if (QQuickItem *item = qobject_cast<QQuickItem *>(object)) {
        const QList<QQuickItem *> childItems = item->childItems();
        for (QQuickItem *child : childItems)
            walkImages(child, counts, bytes, seen);
    }
}

inline void images(const QString &label, const QVariantList &roots)
{
    QHash<QString, int> counts;
    QHash<QString, double> bytes;
    QSet<const QObject *> seen;
    for (const QVariant &root : roots)
        walkImages(qvariant_cast<QObject *>(root), counts, bytes, seen);

    int total = 0;
    double totalBytes = 0;
    QVector<std::pair<double, QString>> sorted;
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        total += it.value();
        totalBytes += bytes.value(it.key());
        sorted.append(std::make_pair(bytes.value(it.key()), it.key()));
    }
    std::sort(sorted.begin(), sorted.end(), [](const std::pair<double, QString> &a, const std::pair<double, QString> &b) {
        return a.first > b.first;
    });
    QStringList parts;
    for (int i = 0; i < sorted.size() && i < 14; ++i)
        parts << QStringLiteral("%1 x%2").arg(sorted.at(i).second).arg(counts.value(sorted.at(i).second));
    qInfo().noquote() << QStringLiteral("IMAGES %1: n=%2 ~%3 MB | %4")
                         .arg(label).arg(total).arg(totalBytes / (1024 * 1024), 0, 'f', 1).arg(parts.join(QStringLiteral(", ")));
}

inline bool enabled()
{
    return qEnvironmentVariableIntValue("BEDUI_CENSUS") > 0 || qEnvironmentVariableIntValue("BEDUI_SAMPLE") > 0;
}

} // namespace startupobjects

#endif // STARTUPOBJECTS_H
