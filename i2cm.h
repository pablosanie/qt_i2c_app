#ifndef I2CM_H
#define I2CM_H

#include "serialinterface.h"
#include <QSerialPort>
#include <QSemaphore>

class I2CM : public SerialInterface
{
public:
    I2CM();

    bool connect(const QString &port, int baudRate) override;
    void disconnect() override;
    bool isConnected() const override; // check connection
    void sendData(const QByteArray &data) override;
    // --- Getters ---
    long getByteCount() const override;
    long getOverflowCount() const override;
    long getBufferedCount() const override;
    long getSpeed() const override;
    QSerialPort* getSerial() const;
    // --- Parsing ---
    void parseData(const QString &line);
};

#endif // I2CM_H
