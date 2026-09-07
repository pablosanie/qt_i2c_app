#include "i2cm.h"

I2CM::I2CM(QObject *parent)
    : QObject(parent)
{
    m_serial = new QSerialPort(this);
    m_ftdiPoll = new QTimer(this);
    m_ftdiPoll->setInterval(20);

    connect(m_serial, &QSerialPort::readyRead,
            this, &I2CM::onReadyRead);
    connect(m_ftdiPoll, &QTimer::timeout,
            this, &I2CM::onFtdiPoll);
}

I2CM::~I2CM()
{
    disconnect();
    delete m_serial;
}

QString I2CM::lastError() const
{
    if (!m_lastError.isEmpty())
        return m_lastError;
    if (m_serial)
        return m_serial->errorString();
    return QString();
}

bool I2CM::openFtdiChannel(int iface, int baudRate)
{
    if (m_serial->isOpen())
        m_serial->close();
    if (!m_ftdi.open(iface, baudRate)) {
        m_lastError = m_ftdi.errorString();
        return false;
    }
    m_buffer.clear();
    m_ftdiPoll->start();
    return true;
}

bool I2CM::openSerialPort(const QString &port, int baudRate)
{
    m_ftdiPoll->stop();
    m_ftdi.close();
    m_serial->setPortName(port);
    if (!m_serial->open(QIODevice::ReadWrite)) {
        m_lastError = m_serial->errorString();
        return false;
    }

    /* applied on the open handle: a custom baud rate set beforehand
     * is silently dropped by the Linux driver */
    if (!m_serial->setBaudRate(baudRate))
        qWarning() << "I2CM: baudrate" << baudRate << "rejected:" << m_serial->errorString();
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);
    m_serial->setDataTerminalReady(true);
    m_serial->setRequestToSend(false);
    m_serial->clear();
    m_buffer.clear();
    return true;
}

bool I2CM::openPort(const QString &port, int baudRate)
{
    m_lastError.clear();
    if (port.startsWith(QStringLiteral("ftdi:"))) {
        bool ok = false;
        const int iface = port.mid(QStringLiteral("ftdi:").size()).toInt(&ok);
        if (!ok) {
            m_lastError = QStringLiteral("bad FTDI channel %1").arg(port);
            return false;
        }
        return openFtdiChannel(iface, baudRate);
    }
    return openSerialPort(port, baudRate);
}

void I2CM::parseData(const QVector<quint8> &line)
{
    if (line.size() < 3)
        return;
    quint8 x = line[0];
    quint8 y = line[1];
    quint8 z = line[2];

    qint8 x_signed = 0, y_signed = 0, z_signed = 0;
    bool changed = false;

    // Parsing X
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

    // Parsing Y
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

    // Parsing Z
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

    // if (m_chartManager) { // ПЕРЕДЕЛАТЬ В СИИГНАЛЫ
    //     m_chartManager->setX(gx);
    //     m_chartManager->setY(gy);
    //     m_chartManager->setZ(gz);
    // }
    emit sendXYZtoChart(gx, gy, gz);

    emit dataUpdated(x_signed, y_signed, z_signed);
}

void I2CM::disconnect()
{
    m_ftdiPoll->stop();
    m_ftdi.close();
    if (m_serial->isOpen())
        m_serial->close();
}

bool I2CM::isConnected() const // checks connection
{
    return m_ftdi.isOpen() || m_serial->isOpen();
}

void I2CM::sendData(const QByteArray &data)
{
    if (!isConnected())
        return;
    if (m_ftdi.isOpen()) {
        qDebug() << "Sending data via FTDI USB, bytes:" << data.size();
        m_ftdi.write(data);
        emit dataSent(data);
        return;
    }
    qDebug() << "Sending data, current baudrate:" << m_serial->baudRate();
    m_serial->write(data);
    m_serial->flush();
    emit dataSent(data);
}

void I2CM::writeRegister(const QByteArray &data) // unnecessary in v2.0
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

    sendData(command);

    // to hex
    QString hex;
    for (int i = 0; i < command.size(); ++i) {
        hex += QString("0x%1 ").arg(static_cast<uint8_t>(command[i]), 2, 16, QChar('0'));
    }
    qDebug() << "Send:" << hex;
}


// void I2CM::onReadyRead()
// {
//     QByteArray data = m_serial->readAll();
//     m_buffer.append(data);

//     // Login received data
//     QString hex;
//     for (int i = 0; i < data.size(); ++i) {
//         hex += QString("0x%1 ").arg(static_cast<uint8_t>(data[i]), 2, 16, QChar('0'));
//     }
//     qDebug() << "Recv:" << hex;
//     QByteArray packet = m_buffer;
//     QVector<quint8> line;
//     for (int i = 0; i < packet.size(); ++i) {
//         line.append(static_cast<quint8>(packet[i]));
//     }
//     emit dataRead(packet);
//     parseData(line);
//     m_buffer.remove(0, packet.size());
// }

void I2CM::onFtdiPoll()
{
    if (!m_ftdi.isOpen()) {
        m_ftdiPoll->stop();
        return;
    }
    const QByteArray chunk = m_ftdi.readAvailable();
    if (!chunk.isEmpty())
        handleIncoming(chunk);
}

void I2CM::onReadyRead()
{
    handleIncoming(m_serial->readAll());
}

void I2CM::handleIncoming(const QByteArray &data)
{
    m_buffer.append(data);

    // Login received data until buffer hasn't got strings
    while(true){
        int end = m_buffer.indexOf('\n');
        if(end<0) // no '\n' -> -1
            break;

        /* Take bytes before '\n'.
         * trimmed() takes off '\r' and spaces on edges */
        QByteArray line = m_buffer.left(end).trimmed();

        /* Abort this string with '\n' */
        m_buffer.remove(0, end + 1);

        emit dataRead(line);
        qDebug() << "Recv: " << line;
        if(line.startsWith("+I2CREAD:") || line.startsWith("+I2CWR:")){ // isn't ERROR or OK

            // Everything after ':' is data
            const QByteArray payload = line.mid(line.indexOf(':')+1).trimmed();

            QVector<quint8> bytes;

            // If there is a space, split it
            for(const QByteArray &tok : payload.split(' ')){
                if(tok.isEmpty())
                    continue;
                bool ok = false;
                bytes.append(static_cast<quint8>(tok.toUInt(&ok, 16)));
                if(!ok)
                    return;
            }
            parseData(bytes);
        }
    }

    // QString str;
    // str = QString::fromUtf8(data);
    // qDebug() << "Recv:" << str;
    // emit dataRead(data);
    // parseData(data.to);
    // m_buffer.remove(0, data.size());
}