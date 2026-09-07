#ifndef FTDIUSBPORT_H
#define FTDIUSBPORT_H

#include <QByteArray>
#include <QString>
#include <QList>

/* Userspace FTDI D2XX/VCP-style access via libusb.
 * Needed on Linux for FT930 (bcdDevice 0x2500): ftdi_sio refuses that chip
 * type, so no tty ever appears. Windows still uses QSerialPort. */
class FtdiUsbPort
{
public:
    struct Channel {
        int interfaceNumber = -1;
        QString serial;
    };

    FtdiUsbPort();
    ~FtdiUsbPort();

    static QList<Channel> listFt930Channels();

    bool open(int interfaceNumber, int baudRate);
    void close();
    bool isOpen() const { return m_open; }
    qint64 write(const QByteArray &data);
    QByteArray readAvailable();
    QString errorString() const { return m_error; }

private:
    bool setBaudRate(int baudRate);
    void setError(const QString &msg);

    void *m_ctx = nullptr;
    void *m_handle = nullptr;
    int m_interface = -1;
    unsigned char m_epIn = 0;
    unsigned char m_epOut = 0;
    int m_maxPacket = 64;
    bool m_open = false;
    QString m_error;
};

#endif // FTDIUSBPORT_H
