#include "i2cm.h"
#include "chartsmanager.h"

I2CM::I2CM(ChartsManager *chartManager, QObject *parent)
    : QObject(parent),
    m_chartManager(chartManager)
{
    m_serial = new QSerialPort(this);

    connect(m_serial, &QSerialPort::readyRead,
            this, &I2CM::onReadyRead);
}

I2CM::~I2CM()
{
    disconnect();
    delete m_serial;
}

// void I2CM::parseData(const QVector<quint8> &line)
// {
//     // Сделать цикл
//     // Отмаскировать значение (логическое "и/&")
//     // if Бит Alert
//     // Выделяем поле данных xout [5-0]
//     // Преобразовать полученное поле данных в знаковых тип
//     /*
//      *
//      * Инвертирование, учитывать, что 6 бит, а старший бит отвечает за +-
//      *
//      * Применить функцию для восстановления g
//      * Повторить результат для xyz */
//     quint8 x=0, y=0, z=0;
//     qint8 x_signed = 0, y_signed = 0, z_signed = 0;
//     qint8 address = 0x99;
//     qint8 reg = 0x00;
//     bool changed = false;
//     for(int i=1; i < line.size() - 3; i++){
//         if(line[i]==address && line[i-1]==reg){
//             x = line[i+1];
//             y = line[i+2];
//             z = line[i+3];
//             changed = true;
//             break;
//         }
//     }
//     if(!changed) return;
//     // 00100000 01000000
//     if((x & 64) == 0 && changed == true){ // checks bit[6] is equal to 1 or not, because this bit is responsible for updating
//         if((x & 32) == 32){ // checks bit[5] is equal to 1 or not, because this bit is responsible for negative numbers
//             /* 2's compliment */
//             quint8 inverted = (~x) & 0x3F; // 0x3F = 0011 1111
//             quint8 plused = inverted + 1;
//             x_signed = -static_cast<qint8>(plused);
//         } else x_signed = x;
//         m_chartManager->setX((double)x_signed*GRAVITY/SENSITIVITY);
//     }
//     if((y & 64) == 0 && changed == true){
//         if((y & 32) == 32){

//             quint8 inverted = (~y) & 0x3F; // 0x3F = 0011 1111
//             quint8 plused = inverted + 1;
//             y_signed = -static_cast<qint8>(plused);
//         } else y_signed = y;
//         m_chartManager->setY((double)y_signed*GRAVITY/SENSITIVITY);
//     }
//     if((z & 64) == 0 && changed == true){
//         if((z & 32) == 32){

//             quint8 inverted = (~z) & 0x3F; // 0x3F = 0011 1111
//             quint8 plused = inverted + 1;
//             z_signed = -static_cast<qint8>(plused);
//         } else z_signed = z;
//         m_chartManager->setZ((double)z_signed*GRAVITY/SENSITIVITY);
//     }
// }

bool I2CM::openPort(const QString &port, int baudRate)
{
    m_serial->setPortName(port);
    m_serial->setBaudRate(baudRate);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);
    return m_serial->open(QIODevice::ReadWrite);
}

void I2CM::parseData(const QVector<quint8> &line)
{
    if (line.size() < 3) return;
    //if (line[0] != I2C_ADDR_READ) return;

    quint8 x = line[0];
    quint8 y = line[1];
    quint8 z = line[2];

    qint8 x_signed = 0, y_signed = 0, z_signed = 0;
    bool changed = false;

    // Парсим X
    if ((x & 0x40) == 0) {
        if ((x & 0x20) == 0x20) {
            quint8 inverted = (~x) & 0x3F;
            quint8 plused = inverted + 1;
            x_signed = -static_cast<qint8>(plused);
        } else {
            x_signed = static_cast<qint8>(x);
        }
        changed = true;
    }

    // Парсим Y
    if ((y & 0x40) == 0) {
        if ((y & 0x20) == 0x20) {
            quint8 inverted = (~y) & 0x3F;
            quint8 plused = inverted + 1;
            y_signed = -static_cast<qint8>(plused);
        } else {
            y_signed = static_cast<qint8>(y);
        }
        changed = true;
    }

    // Парсим Z
    if ((z & 0x40) == 0) {
        if ((z & 0x20) == 0x20) {
            quint8 inverted = (~z) & 0x3F;
            quint8 plused = inverted + 1;
            z_signed = -static_cast<qint8>(plused);
        } else {
            z_signed = static_cast<qint8>(z);
        }
        changed = true;
    }

    if (!changed) return;

    double gx = static_cast<double>(x_signed) * GRAVITY / SENSITIVITY;
    double gy = static_cast<double>(y_signed) * GRAVITY / SENSITIVITY;
    double gz = static_cast<double>(z_signed) * GRAVITY / SENSITIVITY;

    if (m_chartManager) {
        m_chartManager->setX(gx);
        m_chartManager->setY(gy);
        m_chartManager->setZ(gz);
    }

    emit dataUpdated(x_signed, y_signed, z_signed);
}

void I2CM::disconnect()
{
    if (m_serial->isOpen())
        m_serial->close();
}

bool I2CM::isConnected() const // checks connection
{
    return m_serial->isOpen();
}

void I2CM::sendData(const QByteArray &data)
{
    if (isConnected()) {
        m_serial->write(data);
    }
}

void I2CM::writeRegister(const QByteArray &data)
{
    if (data.size() < 2) {
        emit errorOccurred("Data too short");
        return;
    }

    uint8_t addr = static_cast<uint8_t>(data[0]);
    uint8_t reg = static_cast<uint8_t>(data[1]);
    QByteArray command;
    command.append(static_cast<char>(addr));  // 0x98
    command.append(static_cast<char>(reg));   // 0x00
    command.append(data.mid(2));
    if (!isConnected()) {
        emit errorOccurred("Not connected");
        return;
    }

    m_serial->write(command);
    m_serial->flush();

    emit dataSent(command);

    // to hex
    QString hex;
    for (int i = 0; i < command.size(); ++i) {
        hex += QString("0x%1 ").arg(static_cast<uint8_t>(command[i]), 2, 16, QChar('0'));
    }
    qDebug() << "Send:" << hex;
}


void I2CM::onReadyRead()
{
    QByteArray data = m_serial->readAll();
    m_buffer.append(data);

    // Login received data
    QString hex;
    for (int i = 0; i < data.size(); ++i) {
        hex += QString("0x%1 ").arg(static_cast<uint8_t>(data[i]), 2, 16, QChar('0'));
    }
    qDebug() << "Recv:" << hex;
    QByteArray packet = m_buffer;
    QVector<quint8> line;
    for (int i = 0; i < packet.size(); ++i) {
        line.append(static_cast<quint8>(packet[i]));
    }
    emit dataRead(packet);
    parseData(line);
    m_buffer.remove(0, packet.size());
}