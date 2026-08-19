#ifndef SERIALINTERFACE_H
#define SERIALINTERFACE_H

#include <QString>
#include <QByteArray>
#include <QSerialPort>

class SerialInterface {
public:
    virtual ~SerialInterface() {}
    virtual bool openPort(const QString &port, int baudRate) = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;
    virtual void sendData(const QByteArray &data) = 0;

    /* Getters */
    // virtual long getByteCount() const = 0;
    // virtual long getOverflowCount() const = 0;
    // virtual long getBufferedCount() const = 0;
    // virtual long getSpeed() const = 0;
    virtual QSerialPort* getSerial() const;
protected:
    QSerialPort *m_serial = nullptr;
};

#endif // SERIALINTERFACE_H
