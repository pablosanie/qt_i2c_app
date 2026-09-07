#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "graphwindow.h"
#include "ftdiusbport.h"
#include <QRegularExpression>
#include <QElapsedTimer>
#include <QDir>
#include <QFile>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)

    , ui(new Ui::MainWindow)
    , m_toolBar(new ToolBar(this))
    , m_statFlag(false)
    , m_timer(new QTimer(this))
    , m_timeCounter(0)
    , m_baudRate(100000)
    , m_address(153)






    , m_i2cManager(this)

    , m_settingsDialog(nullptr) // not created

{
    ui->setupUi(this);
    qDebug() << "MainWindow: create graphwindow...";
    m_graphWindow = new GraphWindow(this, &m_i2cManager);
    qDebug() << "MainWindow: show graphwindow...";

    m_settingsDialog = new GraphSettingsDialog(this);
    qDebug() << "MainWindow: settings dialog created";

    //m_graphWindow->show();

    // Spinboxes
    ui->baudrateBox->setMinimum(0);
    ui->baudrateBox->setValue(100000);
    ui->baudrateBox->setMaximum(400000);

    // ui->addressBox->setMinimum(0);
    // ui->addressBox->setValue(153);
    // ui->addressBox->setMaximum(255);




    // Chart
    // m_chartsManager->setupChart(ui->chart);
    // ui->statBox->setChecked(false);

    // Ports
    populatePorts();

    addToolBar(Qt::TopToolBarArea, m_toolBar->createToolBar());
    // Signals
    //connect(m_timer, &QTimer::timeout, this, &MainWindow::onTimer);
    connect(ui->baudrateBox, &QSpinBox::valueChanged, this, &MainWindow::onBaudrateBoxChanged);
    // connect(ui->addressBox, &QSpinBox::valueChanged, this, &MainWindow::onAddressBoxChanged);
    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(m_toolBar, &ToolBar::connectRequest,
            this, &MainWindow::onConnectClicked);
    connect(ui->cmdSendButton, &QPushButton::clicked,
            this, &MainWindow::onCmdSendClicked);
    connect(ui->commandObject, &QLineEdit::returnPressed,
            this, &MainWindow::onCmdSendClicked);

    connect(m_toolBar, &ToolBar::configureGraphRequest,  //
            this, &MainWindow::onConfigureGraphClicked);

    connect(&m_i2cManager, &I2CM::dataSent,
            this, &MainWindow::onDataSent); // when data is sent, it writes to text browser
    connect(&m_i2cManager, &I2CM::dataRead,
            this, &MainWindow::onDataRead); // when data is gotten, it writes to text browser
    // connect(ui->statBox, &QCheckBox::checkStateChanged, this, &MainWindow::onStatBoxChanged);
    connect(this, &MainWindow::connectClick, this, &MainWindow::onConnected);
    connect(this, &MainWindow::disconnectClick, this, &MainWindow::onDisconnected);
    connect(ui->refreshButton, &QPushButton::clicked, this, &MainWindow::onRefreshClicked);
    connect(m_toolBar, &ToolBar::showGraphRequest,
            this, &MainWindow::onShowGraphClicked);
    connect(this, &MainWindow::disconnectPort,
            m_graphWindow, &GraphWindow::onDisconnectPort);


    connect(ui->ATButton, &QPushButton::clicked, this, &MainWindow::onATButtonClicked);
    connect(ui->ATScanButton, &QPushButton::clicked, this, &MainWindow::onATScanButtonClicked);
    connect(ui->ATHelpButton, &QPushButton::clicked, this, &MainWindow::onATHelpButtonClicked);
    connect(ui->ATInfoButton, &QPushButton::clicked, this, &MainWindow::onATInfoButtonClicked);
    connect(ui->ATI2COpenButton, &QPushButton::clicked, this, &MainWindow::onATI2COpenButtonClicked);
    connect(ui->ATI2CPullUpButton, &QPushButton::clicked, this, &MainWindow::onATI2CPullUpButtonClicked);
    connect(ui->ATI2CWriteButton, &QPushButton::clicked, this, &MainWindow::onATI2CWriteButtonClicked);
    connect(ui->ATI2CSAddrButton, &QPushButton::clicked, this, &MainWindow::onATI2CSAddrButtonClicked);
    connect(ui->ATI2CReadButton, &QPushButton::clicked, this, &MainWindow::onATI2CReadButtonClicked);
    connect(ui->ATI2CWRButton, &QPushButton::clicked, this, &MainWindow::onATI2CWRButtonClicked);
    connect(ui->ATI2CCfgButton, &QPushButton::clicked, this, &MainWindow::onATI2CCFGButtonClicked);

    // Settings's connects
    connect(m_settingsDialog, &GraphSettingsDialog::settingsStatus,
            this, &MainWindow::onSettingsApplied);

    qDebug() << "MainWindow: all connections established";
}


MainWindow::~MainWindow()
{
    delete ui;
}

static constexpr quint16 FTDI_VID  = 0x0403;
static constexpr quint16 FT930_PID = 0x603A;

/* Index of the FTDI interface behind a port, or -1 when it can't be told.
 * Windows puts a letter per interface at the end of the serial number,
 * Linux keeps the serial number identical for every channel and exposes
 * the interface number in sysfs instead. */
static int ftdiChannelIndex(const QSerialPortInfo &info)
{
#ifdef Q_OS_WIN
    const QString sn = info.serialNumber();
    if (sn.isEmpty())
        return -1;
    const QChar suffix = sn.back().toUpper();
    if (suffix < QLatin1Char('A') || suffix > QLatin1Char('H'))
        return -1;
    return suffix.unicode() - 'A';
#else
    // resolved first: the sysfs entry is a symlink, so cdUp on the raw path leads astray
    const QString device = QFileInfo(QStringLiteral("/sys/class/tty/%1/device")
                                         .arg(info.portName())).canonicalFilePath();
    if (device.isEmpty())
        return -1;

    QDir dir(device);
    // the tty node hangs under its USB interface, sometimes a level deeper
    for (int up = 0; up < 3; ++up) {
        QFile num(dir.absoluteFilePath(QStringLiteral("bInterfaceNumber")));
        if (num.open(QIODevice::ReadOnly)) {
            bool ok = false;
            const int channel = num.readAll().trimmed().toInt(&ok, 16);
            if (ok)
                return channel;
        }
        if (!dir.cdUp())
            break;
    }
    return -1;
#endif
}

/* Ports carrying no USB ids are worth probing as well, because sysfs may be
 * unreadable. The legacy 16550 nodes ttyS0..ttyS31 exist on every Linux box
 * with nothing behind them though, and opening those only yields I/O errors. */
static bool looksLikeUsbSerial(const QSerialPortInfo &info)
{
#ifdef Q_OS_LINUX
    const QString device = QFileInfo(QStringLiteral("/sys/class/tty/%1/device")
                                         .arg(info.portName())).canonicalFilePath();
    return device.contains(QStringLiteral("/usb"));
#else
    Q_UNUSED(info)
    return true;
#endif
}

#ifdef Q_OS_LINUX
/* Whether the bridge is plugged in at all, told apart from whether the
 * kernel gave it a usable tty. */
static bool ft930OnUsbBus()
{
    const QDir bus(QStringLiteral("/sys/bus/usb/devices"));
    for (const QString &entry : bus.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        QFile vid(bus.filePath(entry + QStringLiteral("/idVendor")));
        QFile pid(bus.filePath(entry + QStringLiteral("/idProduct")));
        if (!vid.open(QIODevice::ReadOnly) || !pid.open(QIODevice::ReadOnly))
            continue;
        if (vid.readAll().trimmed().toLower() == "0403"
            && pid.readAll().trimmed().toLower() == "603a")
            return true;
    }
    return false;
}
#endif

/* Cheching is this port a AT I2C */
static bool isAtI2CPort(const QString &portName, int baud){
    QSerialPort sp;
    sp.setPortName(portName);
    if(!sp.open(QIODevice::ReadWrite)){
        qDebug() << "MainWindow: cannot probe" << portName << sp.errorString();
        return false;
    }
    /* applied on the open handle: a custom baud rate set beforehand
     * is silently dropped by the Linux driver */
    sp.setBaudRate(baud);
    sp.setDataBits(QSerialPort::Data8);
    sp.setParity(QSerialPort::NoParity);
    sp.setStopBits(QSerialPort::OneStop);
    sp.setFlowControl(QSerialPort::NoFlowControl);
    sp.setDataTerminalReady(true);
    sp.setRequestToSend(false);
    sp.clear();

    sp.write("AT\r\n");
    if(!sp.waitForBytesWritten(200)){
        sp.close();
        return false;
    }

    /* the answer arrives in chunks, so keep collecting until OK shows up */
    QByteArray ans;
    QElapsedTimer elapsed;
    elapsed.start();
    while(elapsed.elapsed() < 800){
        if(sp.waitForReadyRead(100))
            ans += sp.readAll();
        if(ans.contains("OK")){
            sp.close();
            qDebug() << "MainWindow: there is I2C on" << portName;
            return true;
        }
        if(ans.contains("ERROR"))
            break;
    }
    sp.close();
    qDebug() << "MainWindow: couldn't find i2c on" << portName << "answer:" << ans;
    return false;
}

void MainWindow::populatePorts()
{
    const QString previous = ui->portComboBox->currentData().toString();
    /* probing opens the port, which would kick out a running session */
    const bool mayProbe = !m_i2cManager.isConnected();

    ui->portComboBox->clear();
    QString i2cPort;
    QList<QString> probeCandidates;
    bool sawFt930Port = false;

    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
#ifdef Q_OS_LINUX
        /* 16550 leftovers: no USB device behind them */
        if (!looksLikeUsbSerial(info)
            && !(info.hasVendorIdentifier() && info.hasProductIdentifier()))
            continue;
#endif
        QString label = info.portName();
        const bool isFt930 = info.hasVendorIdentifier() && info.hasProductIdentifier()
                             && info.vendorIdentifier() == FTDI_VID
                             && info.productIdentifier() == FT930_PID;
        sawFt930Port = sawFt930Port || isFt930;

        if (isFt930) {
            switch (ftdiChannelIndex(info)) {
            case 0: label += " (UART0)"; break;
            case 1: label += " (UART1)"; break;
            case 2: label += " (UART2)"; break;
            case 3:
                label += " (I2C/UART3/SPI)";
                i2cPort = info.portName(); // save COM to change
                break;
            default:
                probeCandidates.append(info.portName());
                break;
            }
        } else if (!info.hasVendorIdentifier() && looksLikeUsbSerial(info)) {
            probeCandidates.append(info.portName());
        }

        // in combo: undestandable text, data = real COM
        ui->portComboBox->addItem(label, info.portName());
    }

    if (i2cPort.isEmpty() && mayProbe) {
        for (const QString &candidate : probeCandidates) {
            if (!isAtI2CPort(candidate, m_baudRate))
                continue;
            const int idx = ui->portComboBox->findData(candidate);
            if (idx >= 0)
                ui->portComboBox->setItemText(idx, candidate + " (I2C)");
            i2cPort = candidate;
            break;
        }
    }

    // select by data, nope by text
    const int idx = ui->portComboBox->findData(i2cPort.isEmpty() ? previous : i2cPort);
    if (idx >= 0)
        ui->portComboBox->setCurrentIndex(idx);

#ifdef Q_OS_LINUX
    if (!sawFt930Port) {
        const auto channels = FtdiUsbPort::listFt930Channels();
        for (const auto &ch : channels) {
            QString label = QStringLiteral("FT930 iface %1").arg(ch.interfaceNumber);
            switch (ch.interfaceNumber) {
            case 0: label = QStringLiteral("FT930 UART0"); break;
            case 1: label = QStringLiteral("FT930 UART1"); break;
            case 2: label = QStringLiteral("FT930 UART2"); break;
            case 3:
                label = QStringLiteral("FT930 I2C/UART3/SPI");
                i2cPort = QStringLiteral("ftdi:%1").arg(ch.interfaceNumber);
                break;
            }
            ui->portComboBox->addItem(label, QStringLiteral("ftdi:%1").arg(ch.interfaceNumber));
            sawFt930Port = true;
        }
        if (!channels.isEmpty()) {
            qDebug() << "MainWindow: FT930 has no tty (kernel: unknown device type 0x2500),"
                        " using libusb on" << channels.size() << "interfaces";
        } else if (ft930OnUsbBus()) {
            qWarning() << "MainWindow: FT930 is on the USB bus but neither a tty nor libusb "
                          "could open it — check udev permissions for 0403:603a";
        }
        const int libusbIdx = ui->portComboBox->findData(i2cPort);
        if (libusbIdx >= 0)
            ui->portComboBox->setCurrentIndex(libusbIdx);
    }
#endif
}



QByteArray MainWindow::parseCommandString(const QString &cmd)
{
    QByteArray result;

    // Remove spaces
    QString clean = cmd.simplified();
    clean.remove(" ");

    // Supported formats:
    // 1. "98 00 01" -> 0x98 0x00 0x01
    // 2. "0x98 0x00 0x01" -> 0x98 0x00 0x01
    // 3. "980001" -> 0x98 0x00 0x01

    if (clean.startsWith("0x")) {
        // Format: "0x98 0x00 0x01"
        QStringList parts = cmd.split(' ', Qt::SkipEmptyParts);
        for (const QString &part : parts) {
            bool ok;
            uint8_t byte = part.toUInt(&ok, 0);  // 0 = auto (0x, 0b, 0o)
            if (ok) {
                result.append(static_cast<char>(byte));
            }
        }
    } else if (clean.length() % 2 == 0 && clean.contains(QRegularExpression("^[0-9A-Fa-f]+$"))) {
        // Format: "980001" (hex)
        QByteArray hexData = QByteArray::fromHex(clean.toUtf8());
        result = hexData;
    } else {
        // Format: "98 00 01" (without 0x)
        QStringList parts = cmd.split(' ', Qt::SkipEmptyParts);
        for (const QString &part : parts) {
            bool ok;
            uint8_t byte = part.toUInt(&ok, 16);  // Явно hex
            if (ok) {
                result.append(static_cast<char>(byte));
            }
        }
    }

    return result;
}




/* --- Slots --- */
void MainWindow::onCmdSendClicked()
{
    if (!m_i2cManager.isConnected()) {
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }

    QString cmdText = ui->commandObject->text();
    if (cmdText.isEmpty()) {
        QMessageBox::warning(this, "Error", "Input the command!");
        return;
    }

    QByteArray command = cmdText.toUtf8();

    if (!command.endsWith("\r\n")) {
        if (command.endsWith('\n') || command.endsWith('\r'))
            command.chop(1);
        command += "\r\n";
    }

    // Send command to I2C
    m_i2cManager.sendData(command);
}

void MainWindow::onBaudrateBoxChanged(int value){
    m_baudRate = value;

    // Use method ToolBar to update combobox
    if (m_toolBar) {
        m_toolBar->updateBaudrateCombo(value);
    }
}

void MainWindow::onAddressBoxChanged(int value){
    m_address = value;
}


void MainWindow::onConnectClicked(){
    if(m_i2cManager.isConnected()){
        m_i2cManager.disconnect();
        m_timer->stop();
        ui->connectButton->setText("Connect");
        if (m_toolBar) {
            m_toolBar->setConnectActionText("Connect");
        }
        emit disconnectClick();
        return;

    }
    QString port = ui->portComboBox->currentData().toString();
    if (m_i2cManager.openPort(port, m_baudRate))
    {
        ui->connectButton->setText("Disconnect");
        m_toolBar->setConnectActionText("Disconnect");
        m_timer->start(1000);
        qDebug() << "Port is open:" << port;
        emit connectClick();
    }
    else
    {
        qDebug() << "Connection error:" << m_i2cManager.lastError();
        QMessageBox::warning(0, "Warning", "Connection error\n" + m_i2cManager.lastError());
    }
}
void MainWindow::onRefreshClicked(){
    populatePorts();
}
// void MainWindow::onStatBoxChanged(){
//     if(ui->statBox->isChecked()){
//         ui->cmdSendButton->setEnabled(false); // turn off button that is responsible for sending of command
//         m_statFlag = true;
//         emit statIsTurnedOn();
//     }
//     else{
//         ui->cmdSendButton->setEnabled(true);
//         m_statFlag = false;
//         emit statIsTurnedOff();
//     }
// }

void MainWindow::onShowGraphClicked()
{
    if (m_graphWindow) {
        if(!m_i2cManager.isConnected()){
            QMessageBox::warning(this, "Error", "No connected!");
            return;
        }
        // if window is hidden, open it
        if (m_graphWindow->isHidden()) {
            m_graphWindow->show();
        }

        // raise to foreground
        m_graphWindow->raise();
        m_graphWindow->activateWindow();
        qDebug() << "GraphWindow shown";
    }
}
void MainWindow::onConfigureGraphClicked()
{
    if (m_settingsDialog) {
        // Показываем диалог
        m_settingsDialog->show();
        m_settingsDialog->raise();
        m_settingsDialog->activateWindow();
        qDebug() << "Settings dialog opened";
    }
}
void MainWindow::onSettingsApplied(bool stat, quint8 addr, quint8 reg, quint8 axises)
{
    qDebug() << "Settings applied:"
             << "stat=" << stat
             << "reg=" << reg
             << "axises=" << axises;

    // applies setting to graph
    if (m_graphWindow) {
        // send setting to GraphWindow
        m_graphWindow->setStatFlag(stat);
        m_graphWindow->setRegister(reg);
        m_graphWindow->setAddress(addr);
        m_graphWindow->setAxises(axises);

        qDebug() << "Settings applied to GraphWindow";
    }
}


void MainWindow::onConnected(){
    // ui->addressBox->setEnabled(false);
    ui->baudrateBox->setEnabled(false);
    ui->refreshButton->setEnabled(false);
    ui->portComboBox->setEnabled(false);
}
void MainWindow::onDisconnected(){
    // ui->addressBox->setEnabled(true);
    ui->baudrateBox->setEnabled(true);
    ui->refreshButton->setEnabled(true);
    ui->portComboBox->setEnabled(true);
    emit disconnectPort();
}

void MainWindow::onDataSent(const QByteArray &data)
{
    ui->receivedText->append("> " + QString::fromUtf8(data).trimmed());
}
void MainWindow::onDataRead(const QByteArray &data)
{
    ui->receivedText->append("< " + QString::fromUtf8(data).trimmed());
}



void MainWindow::onATButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    m_i2cManager.sendData(QString("AT\r\n").toUtf8());
}
void MainWindow::onATScanButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    m_i2cManager.sendData(QString("AT+SCAN\r\n").toUtf8());
}
void MainWindow::onATHelpButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    m_i2cManager.sendData(QString("AT+HELP\r\n").toUtf8());
}
void MainWindow::onATInfoButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    m_i2cManager.sendData(QString("AT+INFO\r\n").toUtf8());
}
void MainWindow::onATI2COpenButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    m_i2cManager.sendData(QString("AT+I2COPEN\r\n").toUtf8());
}
void MainWindow::onATI2CPullUpButtonClicked(){
    bool ok = false;
    QString params = QInputDialog::getText(
        this,
        "AT+I2CPULLUP",
        "Input '?' to check pull up\n'=1' to enable\n'=0' to disable:",
        QLineEdit::Normal,
        "",
        &ok
        );
    if (ok && !params.trimmed().isEmpty()) {
        QByteArray cmd = ("AT+I2CPULLUP" + params + "\r\n").toUtf8();
        m_i2cManager.sendData(cmd);
    }
}
void MainWindow::onATI2CWriteButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    bool ok = false;
    QString params = QInputDialog::getText(
        this,
        "AT+I2CWRITE",
        "Write data into some register (and next registers)\nInput '=<FORMAT>,<REG> <DATA>'\nFormat could be 16 or 10\nEnter params (e.g. 16,2 12 34):",
        QLineEdit::Normal,
        "",
        &ok
        );
    if (ok && !params.trimmed().isEmpty()) {
        QByteArray cmd = ("AT+I2CWRITE" + params + "\r\n").toUtf8();
        m_i2cManager.sendData(cmd);
    }
}
void MainWindow::onATI2CSAddrButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    bool ok = false;
    QString params = QInputDialog::getText(
        this,
        "AT+I2CSADDR",
        "Slave address\nInput '=' and address to set it\nor '?' to get to know address:",
        QLineEdit::Normal,
        "",
        &ok
        );
    if (ok && !params.trimmed().isEmpty()) {
        QByteArray cmd = ("AT+I2CSADDR" + params + "\r\n").toUtf8();
        m_i2cManager.sendData(cmd);
    }
}
void MainWindow::onATI2CReadButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    bool ok = false;
    QString params = QInputDialog::getText(
        this,
        "AT+I2CREAD",
        "Read data from 0 register (and next registers)\nInput '=<LEN>,<FORMAT> '\nFormat could be 16 or 10\nEnter params (e.g. 5,16):",
        QLineEdit::Normal,
        "",
        &ok
        );
    if (ok && !params.trimmed().isEmpty()) {
        QByteArray cmd = ("AT+I2CREAD" + params + "\r\n").toUtf8();
        m_i2cManager.sendData(cmd);
    }
}
void MainWindow::onATI2CWRButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    bool ok = false;
    QString params = QInputDialog::getText(
        this,
        "AT+I2CWR",
        "Read data from specific register (and next registers)\nInput '=<LEN>,<FORMAT>,<REG> '\nFormat could be 16 or 10\nEnter params (e.g. 5,16,7):",
        QLineEdit::Normal,
        "",
        &ok
        );
    if (ok && !params.trimmed().isEmpty()) {
        QByteArray cmd = ("AT+I2CWR" + params + "\r\n").toUtf8();
        m_i2cManager.sendData(cmd);
    }
}
void MainWindow::onATI2CCFGButtonClicked(){
    if(!m_i2cManager.isConnected()){
        QMessageBox::warning(this, "Error", "No connected!");
        return;
    }
    bool ok = false;
    QString params = QInputDialog::getText(
        this,
        "AT+I2CCFG",
        "Set mode of speed of I2C and frequency\nInput '=<MODE>,<FREQ>'\nMODE: 0 is 100kHz max\n      1 is 400kHz max\n      2 is 1 MHz max\n      3 is 3.4MHz max\nFREQ is decimal between 1 and 3400000:",
        QLineEdit::Normal,
        "",
        &ok
        );
    if (ok && !params.trimmed().isEmpty()) {
        QByteArray cmd = ("AT+I2CCFG" + params + "\r\n").toUtf8();
        m_i2cManager.sendData(cmd);
    }
}

/* --- Getters --- */
int MainWindow::getBaudrate(){
    return m_baudRate;
}

qint64 MainWindow::getTimeCounter(){
    return m_timeCounter;
}

bool MainWindow::getStatFlag(){
    return m_statFlag;
}

// --- Setters --
void MainWindow::setBaudrate(int value){
    m_baudRate = value;
    ui->baudrateBox->setValue(value);
}