#ifndef I2CM_H
#define I2CM_H

#include "serialinterface.h"
#include "chartsmanager.h"
#include <QSerialPort>
#include <QSemaphore>
#include <QObject>
#include <QSerialPort>
#include <QByteArray>
#include <QVector>
#include <QDebug>

class I2CM : public QObject, public SerialInterface
{
     Q_OBJECT
public:
    I2CM(ChartsManager *chartManager, QObject *parent);
    ~I2CM();
    bool openPort(const QString &port, int baudRate) override;
    void disconnect() override;
    bool isConnected() const override; // check connection
    void sendData(const QByteArray &data) override;
    // --- Getters ---
    // long getByteCount() const override;
    // long getOverflowCount() const override;
    // long getBufferedCount() const override;
    // long getSpeed() const override;
    // QSerialPort* getSerial() const { return m_serial; }
    // --- Parsing ---
    void parseData(const QVector<quint8> &line);
    void writeRegister(const QByteArray &data);
signals:
    void dataUpdated(qint8 x, qint8 y, qint8 z);
    void errorOccurred(const QString &error);
    void dataSent(const QByteArray &data);
    void dataRead(const QByteArray &data);
private:
    ChartsManager *m_chartManager = nullptr;
    QByteArray m_buffer;
    static constexpr double GRAVITY = 9.6;        // m/s^2
    static constexpr double SENSITIVITY = 21.33;  // count/g

    static constexpr uint8_t I2C_ADDR_WRITE = 0x98;
    static constexpr uint8_t I2C_ADDR_READ = 0x99;
    static constexpr uint8_t ACCEL_REG = 0x00;
private slots:
    void onReadyRead();
};

#endif // I2CM_H
