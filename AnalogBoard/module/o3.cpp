#include "o3.h"

O3::O3(QObject *parent) : QObject(parent)
{
    serial = new QSerialPort(this);
    connect(serial, SIGNAL(readyRead()), this, SLOT(readData()));

}
void O3::openSerialPort()
{

    serial->setBaudRate(QSerialPort::Baud9600);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    serial->setPortName("/dev/ttyUSB1");

    if(serial->open(QIODevice::ReadWrite))
    {
        showStatusMessage("O3port open");
    }
    else
    {
        showStatusMessage("O3port not open");
    }

}
void O3::closeSerialPort()
{

    if(serial->isOpen()){
        serial->close();
    }
    showStatusMessage(tr("Disconnected"));
}
void O3::handleError(QSerialPort::SerialPortError error)
{

    //    if (error == QSerialPort::ResourceError) {
    //        showStatusMessage(serial->errorString());
    //        closeSerialPort();
    //    }

}
void O3::showStatusMessage(const QString &message)
{
    qDebug() <<"O3: "<<message;
}

void O3::readData()
{
     QByteArray data = serial->readAll();

     qDebug() <<"O3: "<<data.size();
}

void O3::dataAnalyst()
{

}
void O3::writeData(const QByteArray &data)
{

    serial->write(data);
    if(!serial->waitForBytesWritten())
        showStatusMessage("Failed to write on serial port!");

}
void O3::Run()
{
    openSerialPort();
}
