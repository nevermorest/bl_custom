#ifndef PROTOCOL_LOGIC_H
#define PROTOCOL_LOGIC_H
#include <QDebug>
#include <QFile>
#include <QThread>
#include <QObject>
#include "logic/com_logic.h"

#define BLOCK_SIZE 128

#define BL_AWAIT 0x01
#define MEM_ERASE 0x02
#define MEM_WRITE 0x03
#define SW_RESET 0x04

/*
 *
 * Load process:
 * Set bl from timeout state to await load end state
 * Erase Memory sectors
 * Load firmware
 * Reset
 *
 */

typedef enum{
    cmdNone = -1,
    cmdJmp = 0,
    cmdErase,
    cmdWrite,
    cmdReset
} lastCommand;

class protocol_logic : public QObject
{
    Q_OBJECT
public:
    explicit protocol_logic(QObject *parent = nullptr, com_logic* _comLogic = nullptr);
    ~protocol_logic();

    com_logic* _comLogic;

    lastCommand _lastCmd = cmdNone;

    QString filePath = "";

    QByteArray transmData;

public slots:
    void loadFirmware();
    void goBL_AWAIT();
    void goBL_RESET();
    bool memErase();

    quint8 calculateXOR(QByteArray&, quint8);
    void processAnswer(const QByteArray&);

signals:
    void updateProgressBar(quint64);
    void updateLoadStatus(QString);
};

#endif // PROTOCOL_LOGIC_H
