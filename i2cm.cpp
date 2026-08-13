#include "i2cm.h"
#include "chartsmanager.h"

I2CM::I2CM(ChartsManager *chartManager)
    : m_chartManager(chartManager)
{
    m_serial = new QSerialPort();
}

I2CM::~I2CM()
{
    disconnect();
    delete m_serial;
}

void I2CM::parseData(const QVector<quint8> &line)
{
    // Сделать цикл
    // Отмаскировать значение (логическое "и/&")
    // if Бит Alert
    // Выделяем поле данных xout [5-0]
    // Преобразовать полученное поле данных в знаковых тип
    /*
     *
     * Инвертирование, учитывать, что 6 бит, а старший бит отвечает за +-
     *
     * Применить функцию для восстановления g
     * Повторить результат для xyz */
    quint8 x=0, y=0, z=0;
    qint8 x_signed = 0, y_signed = 0, z_signed = 0;
    qint8 address = 0x99;
    qint8 reg = 0x00;
    bool changed = false;
    for(int i=1; i < line.size() - 3; i++){
        if(line[i]==address && line[i-1]==reg){
            x = line[i+1];
            y = line[i+2];
            z = line[i+3];
            changed = true;
            break;
        }
    }
    if(!changed) return;
    // 00100000 01000000
    if((x & 64) == 0 && changed == true){ // checks bit[6] is equal to 1 or not, because this bit is responsible for updating
        if((x & 32) == 32){ // checks bit[5] is equal to 1 or not, because this bit is responsible for negative numbers
            /* 2's compliment */
            quint8 inverted = (~x) & 0x3F; // 0x3F = 0011 1111
            quint8 plused = inverted + 1;
            x_signed = -static_cast<qint8>(plused);
        } else x_signed = x;
        m_chartManager->setX((double)x_signed*GRAVITY/SENSITIVITY);
    }
    if((y & 64) == 0 && changed == true){
        if((y & 32) == 32){

            quint8 inverted = (~y) & 0x3F; // 0x3F = 0011 1111
            quint8 plused = inverted + 1;
            y_signed = -static_cast<qint8>(plused);
        } else y_signed = y;
        m_chartManager->setY((double)y_signed*GRAVITY/SENSITIVITY);
    }
    if((z & 64) == 0 && changed == true){
        if((z & 32) == 32){

            quint8 inverted = (~z) & 0x3F; // 0x3F = 0011 1111
            quint8 plused = inverted + 1;
            z_signed = -static_cast<qint8>(plused);
        } else z_signed = z;
        m_chartManager->setZ((double)z_signed*GRAVITY/SENSITIVITY);
    }
}

bool I2CM::connect(const QString &port, int baudRate)
{
    m_serial->setPortName(port);
    m_serial->setBaudRate(baudRate);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);
    return m_serial->open(QIODevice::ReadWrite);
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

