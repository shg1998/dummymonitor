#include "nmt.h"

NMT::NMT(QObject *parent) : QObject(parent)
{
    serial = new QSerialPort(this);
    connect(serial, SIGNAL(readyRead()), this, SLOT(readData()));

}
void NMT::openSerialPort()
{
    serial->setBaudRate(QSerialPort::Baud115200);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    serial->setPortName("/dev/ttyUSB0");//ttyUSB0

    if(serial->open(QIODevice::ReadWrite))
    {
        showStatusMessage("NMT port open");
    }
    else
    {
        showStatusMessage("NMT port not open");
    }
}
void NMT::closeSerialPort()
{
    if(serial->isOpen()){
        serial->close();
    }
    showStatusMessage(tr("Disconnected"));
}
void NMT::Run()
{
    openSerialPort();
}

void NMT::Stop()
{
    closeSerialPort();
}





void NMT::writeData(const QByteArray &data)
{

}

void NMT::handleError(QSerialPort::SerialPortError error)
{

}

void NMT::showStatusMessage(const QString &message)
{
qDebug() <<"NMT: "<<message;
}

void NMT::readData_1()
{

    QByteArray data = serial->readAll();
    qDebug()<<data;

}

void NMT::readData()
{
//    rxBuffer.append(serial->readAll());

//    //while (true)
//    //{
//        int startIndex = rxBuffer.indexOf(char(0x55));
//        if (startIndex < 0)
//        {
//            // هیچ شروعی نداریم → دیتای آشغال
//            rxBuffer.clear();
//            return;
//        }

//        int endIndex = rxBuffer.indexOf(char(0xAA), startIndex + 1);
//        if (endIndex < 0)
//        {
//            // شروع داریم ولی پایان هنوز نیامده
//            // صبر می‌کنیم
//            rxBuffer.remove(0, startIndex); // قبل از 0x55 دور ریخته شود
//            return;
//        }

//        // استخراج فریم کامل
//        QByteArray frame = rxBuffer.mid(startIndex, endIndex - startIndex + 1);

//        // حذف فریم از بافر
//        rxBuffer.remove(0, endIndex + 1);

//        // پردازش فریم
//        dataAnalyst(frame);
//    //}






//qDebug () << "data received";
//    rxBuffer.append(serial->readAll());

//       while (true)
//       {
//           // حداقل: 0x55 + LEN + CRC + 0xAA
//           if (rxBuffer.size() < 6)
//               return;

//           // پیدا کردن start byte
//           int start = rxBuffer.indexOf(char(0x55));
//           if (start < 0)
//           {
//               // هیچ هدر معتبری نداریم → همه آشغال
//               rxBuffer.clear();
//               return;
//           }

//           // دیتای قبل از start حذف شود
//           if (start > 0)
//               rxBuffer.remove(0, start);

//           // هنوز LEN نرسیده
//           if (rxBuffer.size() < 4)
//               return;

//           quint8 len = static_cast<quint8>(rxBuffer.at(3));

//           int frameSize =    1 /*55*/
//                            + 1 /*Host/Device Code*/
//                            + 1 /*MSG ID*/
//                            + 1 + len
//                            + 1 /*crc*/
//                            + 1 /*AA*/;

//           // فریم کامل نرسیده
//           if (rxBuffer.size() < frameSize)
//               return;

//           // footer
//           if (static_cast<quint8>(rxBuffer.at(frameSize - 1)) != 0xAA)
//           {
//               // فریم خراب → فقط start byte را بنداز دور
//               rxBuffer.remove(0, 1);
//               continue;
//           }

//           QByteArray frame = rxBuffer.left(frameSize);
//           rxBuffer.remove(0, frameSize);

//           // CRC
////           if (!checkSUM(frame))
////           {
////               qDebug() << "CRC error:" << frame.toHex(' ');
////               continue;
////           }

//           dataAnalyst(frame);
//       }


    QByteArray data = serial->readAll();           // خواندن همه بایت‌های موجود
        if (!data.isEmpty())                           // فقط اگر داده داریم
            qDebug() << "RAW DATA:" << data.toHex(' ');  // چاپ hex به شکل خوانا
}

//void NMT::dataAnalyst(const QByteArray &frame)
//{
//    qDebug().noquote() << "FRAME:" << frame.toHex(' ');

//    if (frame.size() < 4)
//        return;

//    quint8 len = quint8(frame[1]);

//    if (!checkSUM(frame))
//    {
//        qDebug() << "Checksum error";
//        return;
//    }

//    // مثال: تبدیل payload به عدد
//    for (int i = 2; i < frame.size() - 2; i += 2)
//    {
//        quint16 value =
//            quint8(frame[i]) |
//            (quint8(frame[i + 1]) << 8);

//        qDebug() << "Value:" << value;
//    }
//}

void NMT::dataAnalyst(const QByteArray &frame)
{
//    qDebug().noquote() << "FRAME:" << frame.toHex(' ');

//    if (frame.size() < 4)
//        return;








//    quint8 len = quint8(frame[1]);

//    if (!checkSUM(frame))
//    {
//        qDebug() << "Checksum error";
//        return;
//    }

    // مثال: تبدیل payload به عدد
//    for (int i = 2; i < frame.size() - 2; i += 2)
//    {
//        quint16 value =
//            quint8(frame[i]) |
//            (quint8(frame[i + 1]) << 8);

//        qDebug() << "Value:" << value;
//    }





qDebug () << "data analyst";

    quint8 len = static_cast<quint8>(frame[3]);
        QByteArray payload = frame.mid(4, len);

        qDebug().noquote()
            << "FRAME OK"
            << "| LEN =" << len
            << "| PAYLOAD =" << payload.toHex(' ');
}

bool NMT::checkSUM(quint8 len)
{

}

void NMT::writetoFile(const QVector<float> &data)
{

}
