#include "ftdiusbport.h"

#ifdef Q_OS_LINUX

#include <QDebug>
#include <dlfcn.h>
#include <cstdint>

static constexpr quint16 FTDI_VID  = 0x0403;
static constexpr quint16 FT930_PID = 0x603A;

static constexpr uint8_t FTDI_OUT_REQ = 0x40;
static constexpr uint8_t SIO_RESET = 0;
static constexpr uint8_t SIO_SET_MODEM_CTRL = 1;
static constexpr uint8_t SIO_SET_FLOW_CTRL = 2;
static constexpr uint8_t SIO_SET_BAUD_RATE = 3;
static constexpr uint8_t SIO_SET_DATA = 4;
static constexpr uint16_t SIO_RESET_SIO = 0;
static constexpr uint16_t SIO_SET_DTR_HIGH = 0x0101;
static constexpr uint16_t SIO_SET_RTS_LOW  = 0x0200;

static constexpr int LIBUSB_ENDPOINT_IN = 0x80;
static constexpr int LIBUSB_TRANSFER_TYPE_BULK = 2;
static constexpr int LIBUSB_ERROR_NOT_FOUND = -5;
static constexpr int LIBUSB_ERROR_NO_DEVICE = -4;

struct LibusbDeviceDescriptor {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint16_t bcdUSB;
    uint8_t  bDeviceClass;
    uint8_t  bDeviceSubClass;
    uint8_t  bDeviceProtocol;
    uint8_t  bMaxPacketSize0;
    uint16_t idVendor;
    uint16_t idProduct;
    uint16_t bcdDevice;
    uint8_t  iManufacturer;
    uint8_t  iProduct;
    uint8_t  iSerialNumber;
    uint8_t  bNumConfigurations;
};

struct LibusbEndpointDescriptor {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint8_t  bEndpointAddress;
    uint8_t  bmAttributes;
    uint16_t wMaxPacketSize;
    uint8_t  bInterval;
    uint8_t  bRefresh;
    uint8_t  bSynchAddress;
    const unsigned char *extra;
    int extra_length;
};

struct LibusbInterfaceDescriptor {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint8_t  bInterfaceNumber;
    uint8_t  bAlternateSetting;
    uint8_t  bNumEndpoints;
    uint8_t  bInterfaceClass;
    uint8_t  bInterfaceSubClass;
    uint8_t  bInterfaceProtocol;
    uint8_t  iInterface;
    const LibusbEndpointDescriptor *endpoint;
    const unsigned char *extra;
    int extra_length;
};

struct LibusbInterface {
    const LibusbInterfaceDescriptor *altsetting;
    int num_altsetting;
};

struct LibusbConfigDescriptor {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint16_t wTotalLength;
    uint8_t  bNumInterfaces;
    uint8_t  bConfigurationValue;
    uint8_t  iConfiguration;
    uint8_t  bmAttributes;
    uint8_t  MaxPower;
    const LibusbInterface *interface;
    const unsigned char *extra;
    int extra_length;
};

struct LibusbApi {
    void *handle = nullptr;
    int (*init)(void **ctx) = nullptr;
    void (*exit)(void *ctx) = nullptr;
    ssize_t (*get_device_list)(void *ctx, void ***list) = nullptr;
    void (*free_device_list)(void **list, int unref) = nullptr;
    int (*get_device_descriptor)(void *dev, LibusbDeviceDescriptor *desc) = nullptr;
    int (*get_active_config_descriptor)(void *dev, LibusbConfigDescriptor **config) = nullptr;
    void (*free_config_descriptor)(LibusbConfigDescriptor *config) = nullptr;
    int (*open)(void *dev, void **handle) = nullptr;
    void (*close)(void *handle) = nullptr;
    int (*kernel_driver_active)(void *handle, int iface) = nullptr;
    int (*detach_kernel_driver)(void *handle, int iface) = nullptr;
    int (*claim_interface)(void *handle, int iface) = nullptr;
    int (*release_interface)(void *handle, int iface) = nullptr;
    int (*control_transfer)(void *handle, uint8_t bm, uint8_t req, uint16_t value,
                            uint16_t index, unsigned char *data, uint16_t len, unsigned int timeout) = nullptr;
    int (*bulk_transfer)(void *handle, unsigned char ep, unsigned char *data, int len,
                         int *transferred, unsigned int timeout) = nullptr;
    const char *(*strerror)(int code) = nullptr;
    void *(*open_device_with_vid_pid)(void *ctx, uint16_t vid, uint16_t pid) = nullptr;
    void *(*get_device)(void *handle) = nullptr;
};

static LibusbApi &usb()
{
    static LibusbApi api;
    static bool tried = false;
    if (tried)
        return api;
    tried = true;
    api.handle = dlopen("libusb-1.0.so.0", RTLD_LAZY);
    if (!api.handle)
        return api;
    auto sym = [&](const char *name) { return dlsym(api.handle, name); };
    api.init = reinterpret_cast<decltype(api.init)>(sym("libusb_init"));
    api.exit = reinterpret_cast<decltype(api.exit)>(sym("libusb_exit"));
    api.get_device_list = reinterpret_cast<decltype(api.get_device_list)>(sym("libusb_get_device_list"));
    api.free_device_list = reinterpret_cast<decltype(api.free_device_list)>(sym("libusb_free_device_list"));
    api.get_device_descriptor = reinterpret_cast<decltype(api.get_device_descriptor)>(sym("libusb_get_device_descriptor"));
    api.get_active_config_descriptor = reinterpret_cast<decltype(api.get_active_config_descriptor)>(sym("libusb_get_active_config_descriptor"));
    api.free_config_descriptor = reinterpret_cast<decltype(api.free_config_descriptor)>(sym("libusb_free_config_descriptor"));
    api.open = reinterpret_cast<decltype(api.open)>(sym("libusb_open"));
    api.close = reinterpret_cast<decltype(api.close)>(sym("libusb_close"));
    api.kernel_driver_active = reinterpret_cast<decltype(api.kernel_driver_active)>(sym("libusb_kernel_driver_active"));
    api.detach_kernel_driver = reinterpret_cast<decltype(api.detach_kernel_driver)>(sym("libusb_detach_kernel_driver"));
    api.claim_interface = reinterpret_cast<decltype(api.claim_interface)>(sym("libusb_claim_interface"));
    api.release_interface = reinterpret_cast<decltype(api.release_interface)>(sym("libusb_release_interface"));
    api.control_transfer = reinterpret_cast<decltype(api.control_transfer)>(sym("libusb_control_transfer"));
    api.bulk_transfer = reinterpret_cast<decltype(api.bulk_transfer)>(sym("libusb_bulk_transfer"));
    api.strerror = reinterpret_cast<decltype(api.strerror)>(sym("libusb_strerror"));
    api.open_device_with_vid_pid = reinterpret_cast<decltype(api.open_device_with_vid_pid)>(sym("libusb_open_device_with_vid_pid"));
    api.get_device = reinterpret_cast<decltype(api.get_device)>(sym("libusb_get_device"));
    return api;
}

static QString usbErr(int code)
{
    if (usb().strerror)
        return QString::fromLatin1(usb().strerror(code));
    return QStringLiteral("libusb error %1").arg(code);
}

/* H-series 16-bit divisor used by FT232H / FT2232H / FT4232H.
 * FT930 speaks the same vendor requests; 0x2500 is just missing in ftdi_sio. */
static void encodeBaudH(int baud, uint16_t *value, uint16_t *index, int iface)
{
    static const unsigned char fracCode[8] = {0, 3, 2, 4, 1, 5, 6, 7};
    if (baud <= 0)
        baud = 9600;
    int divisor = (24000000 + baud / 2) / baud;
    if (divisor < 2)
        divisor = 2;
    const int frac = fracCode[divisor & 0x07];
    divisor >>= 3;
    if (divisor > 0x3fff)
        divisor = 0x3fff;
    *value = static_cast<uint16_t>(divisor);
    *index = static_cast<uint16_t>(((frac << 8) & 0xff00) | (iface & 0xff));
}

static bool findFt930(void *ctx, void **devOut, LibusbConfigDescriptor **cfgOut)
{
    void **list = nullptr;
    const ssize_t n = usb().get_device_list(ctx, &list);
    if (n < 0)
        return false;
    bool ok = false;
    for (ssize_t i = 0; i < n; ++i) {
        LibusbDeviceDescriptor desc{};
        if (usb().get_device_descriptor(list[i], &desc) != 0)
            continue;
        if (desc.idVendor != FTDI_VID || desc.idProduct != FT930_PID)
            continue;
        LibusbConfigDescriptor *cfg = nullptr;
        if (usb().get_active_config_descriptor(list[i], &cfg) != 0)
            continue;
        *devOut = list[i];
        *cfgOut = cfg;
        ok = true;
        break;
    }
    usb().free_device_list(list, 1);
    return ok;
}

static bool endpointsOf(const LibusbConfigDescriptor *cfg, int iface,
                        unsigned char *epIn, unsigned char *epOut, int *maxPacket)
{
    if (!cfg || iface < 0 || iface >= cfg->bNumInterfaces)
        return false;
    const LibusbInterface &in = cfg->interface[iface];
    if (in.num_altsetting < 1)
        return false;
    const LibusbInterfaceDescriptor &alt = in.altsetting[0];
    *epIn = 0;
    *epOut = 0;
    *maxPacket = 64;
    for (int e = 0; e < alt.bNumEndpoints; ++e) {
        const LibusbEndpointDescriptor &ep = alt.endpoint[e];
        if ((ep.bmAttributes & 0x03) != LIBUSB_TRANSFER_TYPE_BULK)
            continue;
        if (ep.bEndpointAddress & LIBUSB_ENDPOINT_IN) {
            *epIn = ep.bEndpointAddress;
            *maxPacket = ep.wMaxPacketSize & 0x7ff;
        } else {
            *epOut = ep.bEndpointAddress;
        }
    }
    return *epIn && *epOut;
}

QList<FtdiUsbPort::Channel> FtdiUsbPort::listFt930Channels()
{
    QList<Channel> out;
    auto &a = usb();
    if (!a.handle || !a.init)
        return out;
    void *ctx = nullptr;
    if (a.init(&ctx) != 0)
        return out;
    void *dev = nullptr;
    LibusbConfigDescriptor *cfg = nullptr;
    if (findFt930(ctx, &dev, &cfg) && cfg) {
        for (int i = 0; i < cfg->bNumInterfaces; ++i) {
            Channel ch;
            ch.interfaceNumber = cfg->interface[i].altsetting[0].bInterfaceNumber;
            out.append(ch);
        }
        a.free_config_descriptor(cfg);
    }
    a.exit(ctx);
    return out;
}

FtdiUsbPort::FtdiUsbPort() = default;

FtdiUsbPort::~FtdiUsbPort()
{
    close();
}

void FtdiUsbPort::setError(const QString &msg)
{
    m_error = msg;
    qWarning() << "FtdiUsbPort:" << msg;
}

bool FtdiUsbPort::open(int interfaceNumber, int baudRate)
{
    close();
    auto &a = usb();
    if (!a.handle || !a.init) {
        setError(QStringLiteral("libusb-1.0.so.0 is not available"));
        return false;
    }
    if (a.init(&m_ctx) != 0) {
        setError(QStringLiteral("libusb_init failed"));
        m_ctx = nullptr;
        return false;
    }

    m_handle = a.open_device_with_vid_pid(m_ctx, FTDI_VID, FT930_PID);
    if (!m_handle) {
        setError(QStringLiteral("cannot open FT930 0403:603a — plug it in and allow udev access (plugdev)"));
        close();
        return false;
    }

    void *dev = a.get_device(m_handle);
    LibusbConfigDescriptor *cfg = nullptr;
    if (!dev || a.get_active_config_descriptor(dev, &cfg) != 0 || !cfg) {
        setError(QStringLiteral("cannot read FT930 configuration"));
        close();
        return false;
    }

    m_interface = interfaceNumber;
    if (!endpointsOf(cfg, interfaceNumber, &m_epIn, &m_epOut, &m_maxPacket)) {
        a.free_config_descriptor(cfg);
        setError(QStringLiteral("FT930 interface %1 has no bulk endpoints").arg(interfaceNumber));
        close();
        return false;
    }
    a.free_config_descriptor(cfg);

    if (a.kernel_driver_active(m_handle, m_interface) == 1) {
        const int rc = a.detach_kernel_driver(m_handle, m_interface);
        if (rc != 0 && rc != LIBUSB_ERROR_NOT_FOUND)
            qWarning() << "FtdiUsbPort: detach ftdi_sio on iface" << m_interface << usbErr(rc);
    }

    const int rcClaim = a.claim_interface(m_handle, m_interface);
    if (rcClaim != 0) {
        setError(QStringLiteral("cannot claim FT930 interface %1 (%2)")
                     .arg(m_interface).arg(usbErr(rcClaim)));
        close();
        return false;
    }

    a.control_transfer(m_handle, FTDI_OUT_REQ, SIO_RESET, SIO_RESET_SIO,
                       static_cast<uint16_t>(m_interface), nullptr, 0, 1000);
    a.control_transfer(m_handle, FTDI_OUT_REQ, SIO_SET_FLOW_CTRL, 0,
                       static_cast<uint16_t>(m_interface), nullptr, 0, 1000);
    a.control_transfer(m_handle, FTDI_OUT_REQ, SIO_SET_DATA, 0x0008,
                       static_cast<uint16_t>(m_interface), nullptr, 0, 1000);
    a.control_transfer(m_handle, FTDI_OUT_REQ, SIO_SET_MODEM_CTRL, SIO_SET_DTR_HIGH,
                       static_cast<uint16_t>(m_interface), nullptr, 0, 1000);
    a.control_transfer(m_handle, FTDI_OUT_REQ, SIO_SET_MODEM_CTRL, SIO_SET_RTS_LOW,
                       static_cast<uint16_t>(m_interface), nullptr, 0, 1000);
    if (!setBaudRate(baudRate)) {
        close();
        return false;
    }

    m_open = true;
    m_error.clear();
    qDebug() << "FtdiUsbPort: opened interface" << m_interface
             << "epOut" << Qt::hex << m_epOut << "epIn" << m_epIn
             << "baud" << Qt::dec << baudRate;
    return true;
}

bool FtdiUsbPort::setBaudRate(int baudRate)
{
    uint16_t value = 0;
    uint16_t index = 0;
    encodeBaudH(baudRate, &value, &index, m_interface);
    const int rc = usb().control_transfer(m_handle, FTDI_OUT_REQ, SIO_SET_BAUD_RATE,
                                          value, index, nullptr, 0, 1000);
    if (rc < 0) {
        setError(QStringLiteral("SET_BAUD_RATE %1 failed (%2)").arg(baudRate).arg(usbErr(rc)));
        return false;
    }
    return true;
}

void FtdiUsbPort::close()
{
    auto &a = usb();
    if (m_handle && a.release_interface && m_interface >= 0)
        a.release_interface(m_handle, m_interface);
    if (m_handle && a.close)
        a.close(m_handle);
    if (m_ctx && a.exit)
        a.exit(m_ctx);
    m_handle = nullptr;
    m_ctx = nullptr;
    m_interface = -1;
    m_open = false;
}

qint64 FtdiUsbPort::write(const QByteArray &data)
{
    if (!m_open || data.isEmpty())
        return 0;
    int transferred = 0;
    const int rc = usb().bulk_transfer(m_handle, m_epOut,
                                       reinterpret_cast<unsigned char *>(const_cast<char *>(data.data())),
                                       data.size(), &transferred, 1000);
    if (rc < 0) {
        setError(QStringLiteral("bulk OUT failed (%1)").arg(usbErr(rc)));
        return -1;
    }
    return transferred;
}

QByteArray FtdiUsbPort::readAvailable()
{
    QByteArray payload;
    if (!m_open)
        return payload;
    unsigned char buf[512];
    for (int n = 0; n < 8; ++n) {
        int transferred = 0;
        const int rc = usb().bulk_transfer(m_handle, m_epIn, buf, sizeof(buf),
                                           &transferred, 1);
        if (rc == LIBUSB_ERROR_NO_DEVICE) {
            setError(QStringLiteral("FT930 disconnected"));
            close();
            break;
        }
        if (rc < 0 || transferred <= 0)
            break;
        /* each USB packet starts with 2 FTDI status bytes */
        int off = 0;
        const int pkt = m_maxPacket > 0 ? m_maxPacket : 64;
        while (off < transferred) {
            const int chunk = qMin(pkt, transferred - off);
            if (chunk > 2)
                payload.append(reinterpret_cast<char *>(buf + off + 2), chunk - 2);
            off += chunk;
        }
        if (transferred < static_cast<int>(sizeof(buf)))
            break;
    }
    return payload;
}

#else // !Q_OS_LINUX

QList<FtdiUsbPort::Channel> FtdiUsbPort::listFt930Channels() { return {}; }
FtdiUsbPort::FtdiUsbPort() = default;
FtdiUsbPort::~FtdiUsbPort() = default;
bool FtdiUsbPort::open(int, int) { return false; }
void FtdiUsbPort::close() {}
qint64 FtdiUsbPort::write(const QByteArray &) { return -1; }
QByteArray FtdiUsbPort::readAvailable() { return {}; }

#endif
