#include <QApplication>

#include <QSurfaceFormat>

#include "MetaTypeRegistrar.h"
#include "UI/wavewindow.h"


#include "remoteclients.h"
#include "rep_ipcclient_replica.h"

template<class T>
void initConnections(WaveWindow &dsSignal, QSharedPointer<T> &ptr)
{


    //  qDebug() << "Replica is initialized and ready to use!";

    // send to server

    // RECEIVE
    QObject::connect(ptr.data(), &T::EcgResultChanged, &dsSignal, &WaveWindow::pushEcgPacket ,Qt::QueuedConnection);
    QObject::connect(ptr.data(), &T::SpO2ResultChanged,&dsSignal, &WaveWindow::pushSpo2Packet,Qt::QueuedConnection);
    QObject::connect(ptr.data(), &T::RespResultChanged,&dsSignal, &WaveWindow::pushRespPacket,Qt::QueuedConnection);
    QObject::connect(ptr.data(), &T::Ibp1ResultChanged,&dsSignal, &WaveWindow::pushIbp1Packet,Qt::QueuedConnection);
    QObject::connect(ptr.data(), &T::Ibp2ResultChanged,&dsSignal, &WaveWindow::pushIbp2Packet,Qt::QueuedConnection);
    QObject::connect(ptr.data(), &T::Ibp3ResultChanged,&dsSignal, &WaveWindow::pushIbp3Packet,Qt::QueuedConnection);
    QObject::connect(ptr.data(), &T::Ibp4ResultChanged,&dsSignal, &WaveWindow::pushIbp4Packet,Qt::QueuedConnection);
    QObject::connect(ptr.data(), &T::GasDataChanged,   &dsSignal, &WaveWindow::pushGasPacket ,Qt::QueuedConnection);

    QObject::connect(ptr.data(), &T::EcgSettingChanged,  &dsSignal, &WaveWindow::getEcgSignalSetting ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::Spo2SettingChanged, &dsSignal, &WaveWindow::getSpo2SignalSetting ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::RespSettingChanged, &dsSignal, &WaveWindow::getRespSignalSetting ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::Ibp1SettingChanged, &dsSignal, &WaveWindow::getIbp1SignalSetting ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::Ibp2SettingChanged, &dsSignal, &WaveWindow::getIbp2SignalSetting ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::Ibp3SettingChanged, &dsSignal, &WaveWindow::getIbp3SignalSetting ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::Ibp4SettingChanged, &dsSignal, &WaveWindow::getIbp4SignalSetting ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::GasSettingChanged,  &dsSignal, &WaveWindow::getGasSignalSetting ,Qt::DirectConnection);

    QObject::connect(ptr.data(), &T::EcgParamResultChanged,  &dsSignal, &WaveWindow::getEcgLeadOff ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::EcgFlagChanged,  &dsSignal, &WaveWindow::getEcgFlag ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::RainbowChanged,  &dsSignal, &WaveWindow::getRainbow ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::RespFlagChanged,  &dsSignal, &WaveWindow::getRespLeadOff ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::Ibp1ParamResultChanged,  &dsSignal, &WaveWindow::getIbpLeadOff ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::Ibp2ParamResultChanged,  &dsSignal, &WaveWindow::getIbp2LeadOff ,Qt::DirectConnection);
    QObject::connect(ptr.data(), &T::GasParamDataChanged,  &dsSignal, &WaveWindow::getGasParamData ,Qt::DirectConnection);


    QObject::connect(ptr.data(), &T::LayoutChanged,  &dsSignal, &WaveWindow::getLayout ,Qt::DirectConnection);





}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);


    SharedLib::registerMetaTypes();

    QSurfaceFormat format;

    format.setRenderableType(QSurfaceFormat::OpenGLES);

    format.setVersion(2,0);

    format.setProfile(QSurfaceFormat::NoProfile);

    format.setSwapBehavior(QSurfaceFormat::DoubleBuffer);

    format.setSwapInterval(1);

    format.setSamples(4);//4

    // QPainter (splash) برای رسم خط/قوس نیمه‌شفاف به stencil buffer نیاز دارد؛ بدون آن، دور هر مسیر یک مستطیل پر می‌شود.
    format.setStencilBufferSize(8);

    QSurfaceFormat::setDefaultFormat(format);

    WaveWindow window;

    window.setCursor(Qt::BlankCursor);

    window.resize(1920,1080);

    window.showFullScreen();

    QApplication::setOverrideCursor(Qt::BlankCursor);





    // ********************** SERVER META CONFIG *******************

    RemoteClients<IpcUiSReplica> RemoteClient;
    // RemoteClient.initInSecure("192.168.4.174", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);

    initConnections(window,RemoteClient.getNodePtr());

    return app.exec();
}
