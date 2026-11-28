#include "dsnetwork.h"

DSNetwork::DSNetwork(QObject *parent)
{
    isfirstTime = true;

    QList<QMap<QString, QVariant>> null;

    // connect (this,&DSNetwork::networkSettingChanged ,this,[this](){
    //     for(int i = m_networkSetting.staticMetaObject.propertyOffset(); i < m_networkSetting.staticMetaObject.propertyCount(); ++i)
    //     {
    //         qDebug()<<QString::fromLatin1(m_networkSetting.staticMetaObject.property(i).name())<<" : " <<m_networkSetting.staticMetaObject.property (i).readOnGadget (&m_networkSetting);
    //     }
    //     qDebug()<<Qt::endl;
    // });
}

void DSNetwork::getNetworkResult(RepNetworkResult value)
{
    QStringList wlans;
    QStringList eths;
    for (const QMap<QString, QVariant> &item : value.interface()) {
        if (item.value("type") == "Wifi") {

            if (!wlans.contains(item.value("Name").toString())){
                m_wlanInterfaces.insert(item.value("Name").toString(), item);
                wlans.append(item.value("Name").toString());}
        };
        if (item.value("type") == "Ethernet") {

            if (!eths.contains(item.value("Name").toString())){
                   m_ethInterfaces.insert(item.value("Name").toString(), item);
                eths.append(item.value("Name").toString());}
        };
    }

    // QList<QMap<QString, QVariant>> values = m_ethInterfaces.values("eth0");

    // // Print the values
    // for (QMap<QString, QVariant> value : values) {
    //     qDebug() << value;
    // }


    setisWifi (!wlans.empty ());
    setWlans(wlans);
    setEths(eths);

    Q_EMIT networkResultChanged(value);
}

QMap<QString, QVariant> DSNetwork::getInterface(QString interfaceName)
{
    QMap<QString, QVariant> interface;

    if (m_ethInterfaces.keys().contains(interfaceName)) {
        interface = m_ethInterfaces.value(interfaceName);
    }

    if (m_wlanInterfaces.keys().contains(interfaceName)) {
        interface = m_wlanInterfaces.value(interfaceName);
    }

    // Only the lookup. The setting is not sent here : it holds whatever the pages wrote into it so far, and sending it
    // at start changed the Central port / address of the Network service.
    m_networkSetting.setInterface(interface);
    isfirstTime = false;
    return interface;
}

void DSNetwork::sendNetworkRequest()
{
    QMap<QString, QVariant> null;
    null = m_networkSetting.interface();
    null.clear();
    m_networkSetting.setInterface(null);
    emit networkSettingChanged(m_networkSetting);
}

  QMultiMap<QString,QMap<QString, QVariant >> DSNetwork::filter(QString interfaceName)
{
      QMultiMap<QString,QMap<QString, QVariant >> filteredMultiMap;
    if (m_ethInterfaces.contains(interfaceName)) {
          QMultiMap<QString,QMap<QString, QVariant >>::iterator iter = m_ethInterfaces.find(
            interfaceName);
        while (iter != m_ethInterfaces.end() && iter.key() == interfaceName) {
              filteredMultiMap.insert (iter.key(),iter.value ());
        }
    } else {
          QMultiMap<QString,QMap<QString, QVariant >>::iterator iter = m_wlanInterfaces.find(
            interfaceName);
        while (iter != m_wlanInterfaces.end() && iter.key() == interfaceName) {
            filteredMultiMap.insert (iter.key(),iter.value ());
        }
    }
    return filteredMultiMap;
}

QStringList DSNetwork::eths() const
{
    return m_eths;
}

void DSNetwork::setEths(const QStringList &newEths)
{
    m_eths = newEths;
    emit ethsChanged();
}

QStringList DSNetwork::wlans() const
{
    return m_wlans;
}

void DSNetwork::setWlans(const QStringList &newWlans)
{
    m_wlans = newWlans;
    emit wlansChanged();
}


