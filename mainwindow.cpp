#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "chartsmanager.h"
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

    , m_chartsManager(new ChartsManager(this))





    , m_i2cManager(m_chartsManager, this)

{
    ui->setupUi(this);

    // Spinboxes
    ui->baudrateBox->setMinimum(0);
    ui->baudrateBox->setValue(100000);
    ui->baudrateBox->setMaximum(400000);

    ui->addressBox->setMinimum(0);
    ui->addressBox->setValue(153);
    ui->addressBox->setMaximum(255);




    // Chart
    m_chartsManager->setupChart(ui->chart);
    ui->statBox->setChecked(false);

    // Ports
    populatePorts();

    addToolBar(Qt::TopToolBarArea, m_toolBar->createToolBar());
    // Signals
    connect(m_timer, &QTimer::timeout, this, &MainWindow::onTimer);
    connect(ui->baudrateBox, &QSpinBox::valueChanged, this, &MainWindow::onBaudrateBoxChanged);
    connect(ui->addressBox, &QSpinBox::valueChanged, this, &MainWindow::onAddressBoxChanged);
    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(m_toolBar, &ToolBar::connectRequest,
            this, &MainWindow::onConnectClicked);
    connect(ui->cmdSendButton, &QPushButton::clicked,
            this, &MainWindow::onCmdSendClicked);

    connect(&m_i2cManager, &I2CM::dataSent,
            this, &MainWindow::onDataSent);
    connect(&m_i2cManager, &I2CM::dataRead,
            this, &MainWindow::onDataRead);
    connect(ui->statBox, &QCheckBox::checkStateChanged, this, &MainWindow::onStatBoxChanged);
    connect(this, &MainWindow::connectClick, this, &MainWindow::onConnected);
    connect(this, &MainWindow::disconnectClick, this, &MainWindow::onDisconnected);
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

void MainWindow::onConnected(){
    ui->addressBox->setEnabled(false);
    ui->baudrateBox->setEnabled(false);
}
void MainWindow::onDisconnected(){
    ui->addressBox->setEnabled(true);
    ui->baudrateBox->setEnabled(true);
}

void MainWindow::onTimer(){ // timer's updating
    m_timeCounter++;

    if(ui->statBox->isChecked()){
        QByteArray data;
        data.append(static_cast<char>(0x01));
        data.append(static_cast<char>(m_address));
        data.append(static_cast<char>(0x00));
        data.append(static_cast<char>(0x00));
        data.append(static_cast<char>(0x00));
        data.append(static_cast<char>(0x00));
        m_i2cManager.sendData(data);
        m_chartsManager->updateData(getTimeCounter());
        ui->xlcdNumber->display(m_chartsManager->getX());
        ui->ylcdNumber->display(m_chartsManager->getY());
        ui->zlcdNumber->display(m_chartsManager->getZ());
    }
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

    // Удаляем пробелы
    QString clean = cmd.simplified();
    clean.remove(" ");

    // Поддерживаемые форматы:
    // 1. "98 00 01" → 0x98 0x00 0x01
    // 2. "0x98 0x00 0x01" → 0x98 0x00 0x01
    // 3. "980001" → 0x98 0x00 0x01

    if (clean.startsWith("0x")) {
        // Формат: "0x98 0x00 0x01"
        QStringList parts = cmd.split(' ', Qt::SkipEmptyParts);
        for (const QString &part : parts) {
            bool ok;
            uint8_t byte = part.toUInt(&ok, 0);  // 0 = автоопределение (0x, 0b, 0o)
            if (ok) {
                result.append(static_cast<char>(byte));
            }
        }
    } else if (clean.length() % 2 == 0 && clean.contains(QRegularExpression("^[0-9A-Fa-f]+$"))) {
        // Формат: "980001" (чистый hex)
        QByteArray hexData = QByteArray::fromHex(clean.toUtf8());
        result = hexData;
    } else {
        // Формат: "98 00 01" (без 0x)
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

void MainWindow::onCmdSendClicked()
{
    if (!m_i2cManager.isConnected()) {
        QMessageBox::warning(this, "Ошибка", "Не подключено!");
        return;
    }

    QString cmdText = ui->commandObject->text();
    if (cmdText.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите команду!");
        return;
    }

    QByteArray command = parseCommandString(cmdText);

    if (command.isEmpty()) {
        QMessageBox::warning(this, "Ошибка",
                             "Неверный формат команды!\n"
                             "Поддерживаемые форматы:\n"
                             "- 0x98 0x00 0x01\n"
                             "- 98 00 01\n"
                             "- 980001");
        return;
    }

    // Отправляем
    m_i2cManager.writeRegister(command);

    // Добавляем в лог
    QString hex;
    for (int i = 0; i < command.size(); ++i) {
        hex += QString("0x%1 ").arg(static_cast<uint8_t>(command[i]), 2, 16, QChar('0'));
    }
    ui->sentText->append("> " + hex);
}


/* --- Slots --- */

void MainWindow::onBaudrateBoxChanged(int value){
    m_baudRate = value;

    // Используем метод ToolBar для обновления комбобокса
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
        //m_statTimer->stop();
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
        //if(m_statFlag) m_statTimer->start(1000);
        qDebug() << "Port is open:" << port;
        emit connectClick();
    }
    else
    {
        qDebug() << "Connection error:" << m_i2cManager.getSerial()->errorString();
        QMessageBox::warning(0, "Warning", "Connection error\n" + m_i2cManager.getSerial()->errorString());
    }
}
void MainWindow::onStatBoxChanged(){
    if(ui->statBox->isChecked()){
        ui->cmdSendButton->setEnabled(false);
        m_statFlag = true;
        emit statIsTurnedOn();
    }
    else{
        ui->cmdSendButton->setEnabled(true);
        m_statFlag = false;
        emit statIsTurnedOff();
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