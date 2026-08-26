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

    // Settings's connects
    connect(m_settingsDialog, &GraphSettingsDialog::settingsStatus,
            this, &MainWindow::onSettingsApplied);

    qDebug() << "MainWindow: all connections established";
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::populatePorts(){ // populating COM ports
    ui->portComboBox->clear();
    for(const QSerialPortInfo &info : QSerialPortInfo::availablePorts()){
        ui->portComboBox->addItem(info.portName());
    }
}

void MainWindow::onShowGraphClicked()
{
    if (m_graphWindow) {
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
}

void MainWindow::onDataSent(const QByteArray &data)
{
    QString hex;
    for (int i = 0; i < data.size(); ++i) {
        hex += QString("0x%1 ").arg(static_cast<uint8_t>(data[i]), 2, 16, QChar('0'));
    }
    ui->sentText->append("> " + hex);
}
void MainWindow::onDataRead(const QByteArray &data)
{
    QString hex;
    for (int i = 0; i < data.size(); ++i) {
        hex += QString("0x%1 ").arg(static_cast<uint8_t>(data[i]), 2, 16, QChar('0'));
    }
    ui->receivedText->append("> " + hex);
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

    QByteArray command = parseCommandString(cmdText);

    if (command.isEmpty()) {
        QMessageBox::warning(this, "Error",
                             "Wrong format of cmd!\n"
                             "Supported formats:\n"
                             "- 0x01 0x98 0x00 0x01\n"
                             "- 01 98 00 01\n"
                             "- 01980001");
        return;
    }

    // Send command to I2C
    m_i2cManager.writeRegister(command);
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
    QString port = ui->portComboBox->currentText();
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