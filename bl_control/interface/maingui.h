#ifndef MAINGUI_H
#define MAINGUI_H

#include "logic/com_logic.h"
#include "logic/protocol_logic.h"

#include <QDebug>

#include <QWidget>
#include <QObject>
#include <QThread>

#include <QSerialPort>
#include <QSerialPortInfo>
#include <QFileDialog>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>


#include <QLineEdit>
#include <QLabel>

#include <QPushButton>
#include <QComboBox>
#include <QProgressBar>


class mainGui : public QWidget
{
    Q_OBJECT
public:
    explicit mainGui(QWidget *parent = nullptr);
    ~mainGui();
    QList <QSerialPortInfo> Coms;
    com_logic* _comLogic;
    protocol_logic* _protocolLogic;
    QThread* _logicThread;
private:
    void setupUI();
    void setupConnection();
    void setupInterfaceConn();
    void setupProtoConn();

public slots:
    void update_load_Status_slot(QString);

    void updateAvalComs_slot();
    void comChange(QString);
    void loadFirmare_slot();
    void chooseFile_slot();
    void updateProgressBar_slot(quint64);
signals:
    void loadFirmware();

protected:
    //!connection
    QComboBox* comPort_cb;
    QPushButton* updateComPorts_pb;

    //!firmware control widgets
    QLineEdit* firmwarePath_le;
    QPushButton* setFirm_pb;
    QPushButton* loadFirm_pb;
    QLabel* loadStatus_label;
    QProgressBar* loadProgress_pb;
};

#endif // MAINGUI_H
