#ifndef I2CM_H
#define I2CM_H

#include "serialinterface.h"
#include "ftdiusbport.h"
#include <QSerialPort>
#include <QSemaphore>
#include <QObject>
#include <QByteArray>
#include <QVector>
#include <QDebug>
#include <QTimer>

class I2CM : public QObject, public SerialInterface
{
     Q_OBJECT
public:
    I2CM(QObject *parent);
    ~I2CM();
    bool openPort(const QString &port, int baudRate) override;
    void disconnect() override;
    bool isConnected() const override; // check connection
    void sendData(const QByteArray &data) override;
    QString lastError() const;
    void parseData(const QVector<quint8> &line);
    void writeRegister(const QByteArray &data);
signals:
    void dataUpdated(qint8 x, qint8 y, qint8 z);
    void errorOccurred(const QString &error);
    void dataSent(const QByteArray &data);
    void dataRead(const QByteArray &data);
    void sendXYZtoChart(double gx, double gy, double gz);
private:
    void handleIncoming(const QByteArray &data);
    bool openFtdiChannel(int iface, int baudRate);
    bool openSerialPort(const QString &port, int baudRate);

    QByteArray m_buffer;
    FtdiUsbPort m_ftdi;
    QTimer *m_ftdiPoll = nullptr;
    QString m_lastError;
    static constexpr double GRAVITY = 9.6;        // m/s^2
    static constexpr double SENSITIVITY = 21.33;  // count/g

    static constexpr uint8_t I2C_ADDR_WRITE = 0x98;
    static constexpr uint8_t I2C_ADDR_READ = 0x99;
    static constexpr uint8_t ACCEL_REG = 0x00;
private slots:
    void onReadyRead();
    void onFtdiPoll();
};

#endif // I2CM_H
