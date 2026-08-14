#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "chartsmanager.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_toolBar(new ToolBar(this))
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
    ui->baudrateBox->setValue(100000);
    ui->baudrateBox->setMaximum(400000);

    ui->addressBox->setMinimum(0);
    ui->addressBox->setValue(153);
    ui->addressBox->setMaximum(255);

    // Chart
    m_chartsManager->setupChart(ui->chart);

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
        ui->connectButton->setText("Подключить");
        if (m_toolBar) {
            m_toolBar->setConnectActionText("Подключить");
        }
        return;
    }
    QString port = ui->portComboBox->currentText();
    if (m_i2cManager.connect(port, m_baudRate))
    {
        ui->connectButton->setText("Отключить");
        m_toolBar->setConnectActionText("Отключить");
        m_timer->start(1000);
        //if(m_statFlag) m_statTimer->start(1000);
        qDebug() << "Порт открыт:" << port;
    }
    else
    {
        qDebug() << "Ошибка подключения:" << m_i2cManager.getSerial()->errorString();
        QMessageBox::warning(0, "Предупреждение", "Ошибка подключения\n" + m_i2cManager.getSerial()->errorString());
    }
}

/* --- Getters --- */
int MainWindow::getBaudrate(){
    return m_baudRate;
}

qint64 MainWindow::getTimeCounter(){
    return m_timeCounter;
}

// --- Setters --
void MainWindow::setBaudrate(int value){
    m_baudRate = value;
    ui->baudrateBox->setValue(value);
}