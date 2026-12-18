#include "protocol_logic.h"

protocol_logic::protocol_logic(QObject *parent, com_logic *comLogic) : QObject(parent)
{
    _comLogic = comLogic;

    connect(_comLogic, &com_logic::dReady,
            this, &protocol_logic::processAnswer);
}

protocol_logic::~protocol_logic(){

}

quint8 protocol_logic::calculateXOR(QByteArray& data, quint8 len){
    quint8 checkXOR = 0;
    for(uint8_t i = 2; i < 2+len; i++){
        checkXOR += data[i];
    }

    return ~checkXOR;
}

void protocol_logic::goBL_AWAIT(){
    QByteArray sendData (4, 0);

    sendData[0] = 0x30;
    sendData[1] = 0x01;
    sendData[2] = BL_AWAIT;
    sendData[3] = calculateXOR(sendData, sendData[1]);
    if(!_comLogic->sendData(sendData, 4)){
        return;
    }

}

void protocol_logic::goBL_RESET(){
    QByteArray sendData (4, 0);
    sendData[0] = 0x30;
    sendData[1] = 0x01;
    sendData[2] = SW_RESET;
    sendData[3] = calculateXOR(sendData, sendData[1]);
    if(!_comLogic->sendData(sendData, 4)){
        return;
    }
}

bool protocol_logic::memErase(){
    QByteArray sendData (4, 0);
    sendData[0] = 0x30;
    sendData[1] = 0x01;
    sendData[2] = MEM_ERASE;
    sendData[3] = calculateXOR(sendData, sendData[1]);
    if(!_comLogic->sendData(sendData, 4)){
        return false;
    }

    QByteArray dd;
    if(!_comLogic->recvData(dd)){
        return false;
    }

    return true;
}

void protocol_logic::loadFirmware(){
    goBL_AWAIT();

    if(!memErase()){
        updateLoadStatus("Ошибка очистки");
        return;
    }

    QByteArray sendData;
    quint8 totalLen = 0;
    //upload process
    QFile firmFile;
    firmFile.setFileName(filePath);
    if(!firmFile.open(QIODevice::ReadOnly)){
        updateLoadStatus("Файл не открывается");
        return;
    }
    uint32_t totalFileSize = firmFile.size();
    uint32_t totalBytesWritten = 0;
    uint8_t block_size = BLOCK_SIZE;

    updateLoadStatus("Загрузка...");

    while(totalBytesWritten < totalFileSize){

        if((totalBytesWritten + BLOCK_SIZE) > totalFileSize){
            block_size = totalFileSize - totalBytesWritten;
        }
        totalLen = block_size + 8;
        sendData.resize(totalLen);

        sendData[0] = 0x30;
        sendData[1] = block_size + 5; //
        //info data
        //com
        sendData[2] = MEM_WRITE;
        //addr
        sendData[3] = totalBytesWritten >> 24;
        sendData[4] = totalBytesWritten >> 16;
        sendData[5] = totalBytesWritten >> 8;
        sendData[6] = totalBytesWritten >> 0;

        quint16 readSize = firmFile.read(sendData.data() + 7, block_size);
        sendData[totalLen - 1] = calculateXOR(sendData, totalLen - 3);

        if(!_comLogic->sendData(sendData, totalLen)){
            updateLoadStatus("Ошибка отправки даных");
            return;
        }

        totalBytesWritten += block_size;
        emit updateProgressBar((quint64)(qRound((float)totalBytesWritten / (float)totalFileSize * 100)));
        QThread::msleep(50);
        qDebug() << sendData;
        qDebug() << totalBytesWritten;
    }
    goBL_RESET();
    updateLoadStatus("Загрузка успешна!");
}

void protocol_logic::processAnswer(const QByteArray& recvData){
    switch(_lastCmd){
        case(cmdNone):
        break;

        case(cmdJmp):
        break;

        case(cmdErase):
        break;

        case(cmdWrite):
        break;

        case(cmdReset):
        break;

        default:
        break;

    }
    if (recvData.size() < 2) {
        qDebug() << "Получен слишком короткий или пустой ответ:" << recvData;
        return;
    }else{
        if(recvData.at(0) == 'o' && recvData.at(1) == 'k'){
            qDebug() << "vse kruto";
        }
    }

}
