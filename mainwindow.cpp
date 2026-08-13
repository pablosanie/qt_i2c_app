#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "chartsmanager.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_timer(new QTimer(this))
    , m_timeCounter(0)
    , m_baudRate(100000)
    , m_address(153)
    , m_chartsManager(new ChartsManager(this))


    , m_i2cManager(m_chartsManager)

{
    ui->setupUi(this);

    // Spinboxes
    ui->baudrateBox->setMinimum(0);
    ui->baudrateBox->setValue(153);
    ui->baudrateBox->setMaximum(255);

    // Chart
    m_chartsManager->setupChart(ui->chart);

    // Signals
    connect(m_timer, &QTimer::timeout, this, &MainWindow::onTimer);
    connect(ui->baudrateBox, &QSpinBox::valueChanged, this, &MainWindow::onBaudrateBoxChanged);
    connect(ui->addressBox, &QSpinBox::valueChanged, this, &MainWindow::onBaudrateBoxChanged);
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

void MainWindow::onTimer(){ // timer's updating
    m_timeCounter++;
    m_chartsManager->updateData(getTimeCounter());
}


/* --- Slots --- */
void MainWindow::onConnectClicked(){
    if(m_i2cManager.isConnected()){
        m_i2cManager.disconnect();
        m_timer->stop();
        ui->connectButton->setText("Connect");
        return;
    }
    QString port = ui->portComboBox->currentText();
    if (m_i2cManager.connect(port, getBaudrate()))
    {
        ui->connectButton->setText("Disconnect");
        m_timer->start(1000);
        qDebug() << "Порт открыт:" << port;
    }
    else
    {
        qDebug() << "Ошибка подключения:" << m_i2cManager.getSerial()->errorString();
        QMessageBox::warning(0, "Предупреждение", "Ошибка подключения\n" + m_i2cManager.getSerial()->errorString());
    }
}

void MainWindow::onBaudrateBoxChanged(int value){
    m_baudRate = value;
}

void MainWindow::onAddressBoxChanged(int value){
    m_address = value;
}

/* --- Getters --- */
int MainWindow::getBaudrate(){
    return m_baudRate;
}

qint64 MainWindow::getTimeCounter(){
    return m_timeCounter;
}