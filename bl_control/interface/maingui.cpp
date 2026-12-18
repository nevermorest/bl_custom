#include "maingui.h"

mainGui::mainGui(QWidget *parent) : QWidget(parent)
{
    _logicThread = new QThread();
    _comLogic = new com_logic();
    _protocolLogic = new protocol_logic(nullptr, _comLogic);

    _comLogic->moveToThread(_logicThread);
    _protocolLogic->moveToThread(_logicThread);
    _logicThread->start();
    setupUI();
    setupConnection();
    quint64 value = 0;
    quint8 data[8] = {};
    data[0] = 0xFF;
    data[1] = 0xAF;
    data[2] = 0x01;
    data[3] = 0xFF;
    data[7] = 0xFF;
    memcpy(&value, &data[0], 8);

    qDebug() << "0x" << QString::number(value, 16).toUpper();
}

mainGui::~mainGui(){

}

void mainGui::setupUI(){
    auto mainVBoxLayout = new QVBoxLayout();
    //connection group box
    {
        auto connectGroupBox = new QGroupBox("Подключение");
        auto connectHint = new QLabel("COM-ПОРТ:");
        comPort_cb = new QComboBox();
        updateComPorts_pb = new QPushButton("Обновить");

        auto connectLayout = new QHBoxLayout();

        connectLayout->addWidget(connectHint);
        connectLayout->addWidget(comPort_cb);
        connectLayout->addWidget(updateComPorts_pb);
        connectGroupBox->setLayout(connectLayout);

        mainVBoxLayout->addWidget(connectGroupBox);
    }

    //load firmware group box
    {
        auto firmwareGroupBox = new QGroupBox("Загрузка прошивки");
        auto pathHint = new QLabel("Путь до прошивки:");
        auto firmwareLayout = new QHBoxLayout();

        firmwarePath_le = new QLineEdit();
        setFirm_pb = new QPushButton("Выбрать");
        loadFirm_pb = new QPushButton("Загрузить");
        loadProgress_pb = new QProgressBar();
        loadProgress_pb->setValue(0);
        loadStatus_label = new QLabel("Статус загрузки: ? ?");

        firmwareLayout->addWidget(pathHint);
        firmwareLayout->addWidget(firmwarePath_le);
        firmwareLayout->addWidget(setFirm_pb);
        firmwareLayout->addWidget(loadFirm_pb);
        firmwareLayout->addWidget(loadStatus_label);
        firmwareLayout->addWidget(loadProgress_pb);

        firmwareGroupBox->setLayout(firmwareLayout);
        mainVBoxLayout->addWidget(firmwareGroupBox);
    }

    setLayout(mainVBoxLayout);
}

void mainGui::setupConnection(){
    setupInterfaceConn();

    setupProtoConn();
}

void mainGui::setupProtoConn(){
    //to
    connect(this, &mainGui::loadFirmware,
            _protocolLogic, &protocol_logic::loadFirmware);

    //from
    connect(_protocolLogic, &protocol_logic::updateProgressBar,
            this, &mainGui::updateProgressBar_slot);

    connect(_protocolLogic, &protocol_logic::updateLoadStatus,
            this, &mainGui::update_load_Status_slot);
}

void mainGui::setupInterfaceConn(){
    connect(updateComPorts_pb, &QPushButton::clicked,
            this, &mainGui::updateAvalComs_slot);

    connect(comPort_cb, &QComboBox::currentTextChanged,
            this, &mainGui::comChange);

    connect(loadFirm_pb, &QPushButton::clicked,
            this, &mainGui::loadFirmare_slot);

    connect(setFirm_pb, &QPushButton::clicked,
            this, &mainGui::chooseFile_slot);
}

void mainGui::updateProgressBar_slot(quint64 load_val){
    loadProgress_pb->setValue(load_val);
}

void mainGui::updateAvalComs_slot(){
    qint8 i;
    qint8 len;

    comPort_cb->clear();
    Coms = QSerialPortInfo::availablePorts();
    i=Coms.length();
    len=i;
    while (i)
    {
        comPort_cb->addItem(Coms.operator [](len-i).portName());
        i--;
    }
}

void mainGui::comChange(QString comName){
    _comLogic->comPortName = comName;
}

void mainGui::loadFirmare_slot(){
    _protocolLogic->filePath = firmwarePath_le->text();
    emit loadFirmware();
}

void mainGui::chooseFile_slot(){
    QString inFilePath = QFileDialog::getOpenFileName(this, "Open File", firmwarePath_le->text(),
                                                      "Binary (*.bin);;All files (*.*)");
    if(inFilePath != ""){
        firmwarePath_le->setText(inFilePath);
        _protocolLogic->filePath = "";
    }
}

void mainGui::update_load_Status_slot(QString status){
    loadStatus_label->setText("Статус: " + status);
}
