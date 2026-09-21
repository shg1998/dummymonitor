#pragma once
#ifndef PROPERTYHELPER_H
#define PROPERTYHELPER_H

#include <QDebug>
#include <QMap>
#include <QObject>
//See Gist Comment for description, usage, warnings and license information

//function's name most be capitilize
#define AUTO_PROPERTY(TYPE, NAME, FNAME) \
    Q_PROPERTY(TYPE NAME READ NAME WRITE set##FNAME NOTIFY NAME##Changed) \
public: \
    TYPE NAME() const \
    { \
        return m_##NAME; \
    } \
    void set##FNAME(TYPE value) \
    { \
        if (m_##NAME == value) \
            return; \
        m_##NAME = value; \
        Q_EMIT NAME##Changed(value); \
    } \
Q_SIGNALS: \
    void NAME##Changed(TYPE value); \
\
private: \
    TYPE m_##NAME;

#define SET_QSIGNAL(TYPE, NAME) \
Q_SIGNALS: \
    void NAME##Changed(TYPE value);

//function's name most be capitilize
#define REP_PROPERTY(TYPE, NAME, FNAME, FLAG) \
    Q_PROPERTY(TYPE NAME READ NAME WRITE set##FNAME NOTIFY NAME##Changed) \
public: \
    const TYPE &NAME() const \
    { \
        return m_##NAME; \
    } \
    void set##FNAME(TYPE value) \
    { \
        value.setTimestamp(QDateTime::currentMSecsSinceEpoch()); \
        if (m_##NAME == value) \
            return; \
        m_##NAME = value; \
        if (strcmp(#FLAG, "AUTO_EMIT") == 0) \
            Q_EMIT NAME##Changed(value); \
    } \
Q_SIGNALS: \
    void NAME##Changed(TYPE value); \
\
private: \
    TYPE m_##NAME;

#define READONLY_PROPERTY(TYPE, NAME, FNAME) \
    Q_PROPERTY(TYPE NAME READ NAME CONSTANT) \
public: \
    TYPE NAME() const \
    { \
        return m_##NAME; \
    } \
\
private: \
    TYPE m_##NAME;

#define QMETA_ENUM(CLASS, NAME) QMetaEnum meta##NAME = QMetaEnum::fromType<CLASS::NAME>();

#define CONST_PROPERTY(TYPE, NAME, VALUE) \
    Q_PROPERTY(TYPE NAME MEMBER NAME CONSTANT FINAL) \
public: \
     const TYPE NAME = VALUE;

#define CONST_TYPE(TYPE, NAME, VALUE) \
    Q_PROPERTY(TYPE T_##NAME MEMBER T_##NAME CONSTANT FINAL) \
public: \
    const TYPE T_##NAME = VALUE;

#define Q_MAP(TYPE, NAME, ...) \
public: \
    QMap<QString, TYPE> NAME = QMap<QString, TYPE>(QMap<QString, TYPE>(__VA_ARGS__));

#define QML_EMIT(TYPE, PROPERTY) \
public Q_SLOTS: \
    void emit_##PROPERTY() \
    { \
        m_##PROPERTY.setTimestamp(QDateTime::currentMSecsSinceEpoch()); \
        Q_EMIT PROPERTY##Changed(m_##PROPERTY); \
    }

#define QML_PROPERTY_MAP \
private: \
    QQmlPropertyMap properties; \
signals: \
    void propertyChanged(const QString &key, const QVariant &value) \
    { \
        properties.insert(key, value); \
    }

#define SEND_CONNECTION(INSTANC_SENDER, SENDER, SIGNAL_NAME, SLOT_NAMAE) \
    QObject::connect(&INSTANC_SENDER, &SENDER::SIGNAL_NAME, ptr.data(), &IpcUiReplica::SLOT_NAMAE);


#define RECEIVE_CONNECTION(INSTANC_RECEIVER, RECEIVER, SIGNAL_NAME, SLOT_NAMAE) \
    QObject::connect(ptr.data(), &IpcUiReplica::SIGNAL_NAME, &INSTANC_RECEIVER, &RECEIVER::SLOT_NAMAE);





#endif // PROPERTYHELPER_H
