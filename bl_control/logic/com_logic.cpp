#include "com_logic.h"

com_logic::com_logic( QObject *parent) : QObject(parent)
{
    comPortName = "";
    ComPort = new QSerialPort(this);
}

com_logic::~com_logic(){
}



bool com_logic::sendData(QByteArray& wrData, quint8 totalLen){
    if(comPortName == ""){
        return false;
    }
    ComPort->setPortName(comPortName);

    if(!ComPort->isOpen()){
        if(!ComPort->open(QIODevice::ReadWrite)){
            return false;
        }
        ComPort->setBaudRate(QSerialPort::Baud115200);
        ComPort->setDataBits(QSerialPort::Data8);
        ComPort->setParity(QSerialPort::NoParity);
        ComPort->setStopBits(QSerialPort::OneStop);
        ComPort->setFlowControl(QSerialPort::NoFlowControl);
    }
    ComPort->clear(QSerialPort::AllDirections);

    qint64 bytesWritten = ComPort->write(wrData);
    //ComPort->flush();

    if(!ComPort->waitForBytesWritten(1000)){
        qDebug() << " ошибка записи по времени";
        return false;
    }

    if(bytesWritten != totalLen){
        qDebug() << " Количество отправленных данных неправильное";
        ComPort->clear();
        ComPort->close();
        return false;
    }


    return true;
}

bool com_logic::recvData(QByteArray &rdData){
    QByteArray received;

    if(ComPort->waitForReadyRead(3000)){
        received.resize(128);
        received = ComPort->readAll();
    }else{
        ComPort->clear();
        ComPort->close();
        qDebug() << "ошибка чтения";
        return false;
    }

    emit dReady(received);
    return true;
    //
}
