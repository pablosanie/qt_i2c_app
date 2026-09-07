#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "graphwindow.h"
#include <QRegularExpression>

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

/* Cheching is this port a AT I2C */
static bool isAtI2CPort(const QString &portName, int baud){
    QSerialPort sp;
    sp.setPortName(portName);
    sp.setBaudRate(baud);
    sp.setDataBits(QSerialPort::Data8);
    sp.setParity(QSerialPort::NoParity);
    sp.setStopBits(QSerialPort::OneStop);
    if(!sp.open(QIODevice::ReadWrite))return false;
    sp.write("AT\r\n");
    sp.flush();
    if(!sp.waitForReadyRead(300)){
        sp.close();
        return false;
    }
    const QByteArray ans = sp.readAll();
    sp.close();
    return ans.contains("OK");
}

void MainWindow::populatePorts()
{
    ui->portComboBox->clear();
    QString i2cPort;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        QString label = info.portName();
        // channel
        if (info.vendorIdentifier() == 0x0403
            && info.productIdentifier() == 0x603A) {
            const QString sn = info.serialNumber();
            if (sn.endsWith("A")) label += " (UART0)";
            else if (sn.endsWith("B")) label += " (UART1)";
            else if (sn.endsWith("C")) label += " (UART2)";
            else if (sn.endsWith("D")) {
                label += " (I2C/UART3/SPI)";
                i2cPort = info.portName(); // save COM to change
            }
            else if (isAtI2CPort(info.portName(), m_baudRate)) {
                label += " (I2C)";
                i2cPort = info.portName();
            }
        }
        // in combo: undestandable text, data = real COM
        ui->portComboBox->addItem(label, info.portName());
    }
    if (!i2cPort.isEmpty()) {
        // select by data, nope by text
        const int idx = ui->portComboBox->findData(i2cPort);
        if (idx >= 0)
            ui->portComboBox->setCurrentIndex(idx);
    }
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
        qDebug() << "Connection error:" << m_i2cManager.getSerial()->errorString();
        QMessageBox::warning(0, "Warning", "Connection error\n" + m_i2cManager.getSerial()->errorString());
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