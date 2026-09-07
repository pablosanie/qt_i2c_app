#include "graphwindow.h"
#include "ui_graphwindow.h"
GraphWindow::GraphWindow(QWidget *parent, I2CM *i2cm_manager)
    : QWidget(parent, Qt::Window)
    , ui(new Ui::GraphWindow)
    , m_chartsManager(new ChartsManager(this, i2cm_manager))
    , m_timer(new QTimer(this))
    , m_timeCounter(0)
    , m_address(0x4C)
    , m_reg(0)

    , m_statFlag(false)
    , m_i2cManager(i2cm_manager)
{
    ui->setupUi(this);
    setVisible(false);
    setWindowTitle("Accelerometer Graph");  // Graph
    setWindowFlags(Qt::Window | Qt::WindowCloseButtonHint | Qt::WindowMinimizeButtonHint);

    qDebug() << "GraphWindow: i2cm_manager =" << i2cm_manager;
    qDebug() << "GraphWindow: m_i2cManager =" << m_i2cManager;
    qDebug() << "GraphWindow: calling setupChart...";

    m_chartsManager->setupChart(ui->chart);
    qDebug() << "GraphWindow: setupChart finished";

    qDebug() << "GraphWindow: connecting timer...";
    connect(m_timer, &QTimer::timeout, this, &GraphWindow::onTimer);
    qDebug() << "GraphWindow: timer connected";

    qDebug() << "GraphWindow: starting timer...";
    //m_timer->start(1000);
    qDebug() << "GraphWindow: constructor finished";

    connect(ui->TurnOnButton, &QPushButton::clicked, this, &GraphWindow::onTurnOnButtonClicked);
}


GraphWindow::~GraphWindow()
{
    delete ui;
}
void GraphWindow::closeEvent(QCloseEvent *event)
{
    // stop timer not to work in background
    m_timer->stop();
    // hide, not close
    hide();

    // accept hiding
    event->accept();

    qDebug() << "GraphWindow: closed (hidden)";
}
void GraphWindow::showEvent(QShowEvent *event)
{

    QWidget::showEvent(event);

    if (!m_timer->isActive()) {
        m_timer->start(1000);
        qDebug() << "GraphWindow: timer started (window shown)";
    }
    QString cmd = "AT+I2CSADDR=";
    QByteArray data = cmd.toUtf8();
    data += QByteArray::number(m_address, 16);
    data += "\r\n";
    m_i2cManager->sendData(data);
    // cmd = "AT+I2CWRITE=16";
    // data = cmd.toUtf8();
    // data += ",";
    // data += QByteArray::number(7, 16);
    // data += " 1\r\n";
    // m_i2cManager->sendData(data);
}
void GraphWindow::onTimer(){ // timer's updating
    qDebug() << "onTimer called, m_timeCounter =" << m_timeCounter;
    m_timeCounter++;

    if(m_statFlag && m_i2cManager){ // if flag is checked, send cmd to i2c with inputed addr
        QString cmd = "AT+I2CWR=";

        QByteArray data = cmd.toUtf8();
        data += QString("3,").toUtf8();
        data += QString("16,").toUtf8();
        data += QByteArray::number(m_reg, 16);
        data += "\r\n";
        m_i2cManager->sendData(data);
        m_chartsManager->updateData(m_timeCounter);
        ui->xlcdNumber->display(m_chartsManager->getX());
        ui->ylcdNumber->display(m_chartsManager->getY());
        ui->zlcdNumber->display(m_chartsManager->getZ());
        qDebug() << "onTimer: data sent";
    }
}
void GraphWindow::onDisconnectPort()
{
    QCloseEvent event;
    closeEvent(&event);
}
void GraphWindow::onTurnOnButtonClicked(){
    QString cmd = "AT+I2CWRITE=16";
    QByteArray data = cmd.toUtf8();
    data += ",";
    data += QByteArray::number(7, 16);
    data += " 1\r\n";
    m_i2cManager->sendData(data);
}


void GraphWindow::setAxises(quint8 axises){

    m_chartsManager->setupChart(ui->chart, axises);
}