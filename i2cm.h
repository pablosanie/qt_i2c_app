#ifndef I2CM_H
#define I2CM_H

#include "serialinterface.h"
#include "chartsmanager.h"
#include <QSerialPort>
#include <QSemaphore>

class I2CM : public SerialInterface
{
public:
    I2CM(ChartsManager *chartManager);
    ~I2CM();
    bool connect(const QString &port, int baudRate) override;
    void disconnect() override;
    bool isConnected() const override; // check connection
    void sendData(const QByteArray &data) override;
    // --- Getters ---
    // long getByteCount() const override;
    // long getOverflowCount() const override;
    // long getBufferedCount() const override;
    // long getSpeed() const override;
    // --- Parsing ---
    void parseData(const QVector<quint8> &line);
private:
    ChartsManager *m_chartManager = nullptr;
    static constexpr double GRAVITY = 9.6;        // м/с2
    static constexpr double SENSITIVITY = 21.33;  // count/g
};

#endif // I2CM_H
