#ifndef COM_LOGIC_H
#define COM_LOGIC_H

#include <QDebug>

#include <QObject>
#include <QSerialPort>
#include <QByteArray>

class com_logic : public QObject
{
    Q_OBJECT
public:
    explicit com_logic( QObject *parent = nullptr);
    ~com_logic();

    QString comPortName;



public slots:
    bool sendData(QByteArray&, quint8);
    bool recvData(QByteArray&);

signals:
    void dReady(const QByteArray& data);

private:
    QSerialPort *ComPort;

};

#endif // COM_LOGIC_H
