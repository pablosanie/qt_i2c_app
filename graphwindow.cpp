#include "graphwindow.h"
#include "ui_graphwindow.h"
GraphWindow::GraphWindow(QWidget *parent, I2CM *i2cm_manager)
    : QWidget(parent, Qt::Window)
    , ui(new Ui::GraphWindow)
    , m_chartsManager(new ChartsManager(this, i2cm_manager))
    , m_timer(new QTimer(this))
    , m_timeCounter(0)
    , m_address(153)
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
}
void GraphWindow::onTimer(){ // timer's updating
    qDebug() << "onTimer called, m_timeCounter =" << m_timeCounter;
    m_timeCounter++;

    if(m_statFlag && m_i2cManager){ // if flag is checked, send cmd to i2c with inputed addr
        QByteArray data;
        data.append(static_cast<char>(m_address));
        data.append(static_cast<char>(m_reg)); // address of X
        data.append(static_cast<char>(0x00)); // for X
        data.append(static_cast<char>(0x00)); // for Y
        data.append(static_cast<char>(0x00)); // for Z
        m_i2cManager->sendData(data);
        m_chartsManager->updateData(m_timeCounter);
        ui->xlcdNumber->display(m_chartsManager->getX());
        ui->ylcdNumber->display(m_chartsManager->getY());
        ui->zlcdNumber->display(m_chartsManager->getZ());
        qDebug() << "onTimer: data sent";
    }
}
void GraphWindow::setAxises(quint8 axises){
    m_chartsManager->setupChart(ui->chart, axises);
}