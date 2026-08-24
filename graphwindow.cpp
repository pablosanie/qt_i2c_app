#include "graphwindow.h"
#include "ui_graphwindow.h"
GraphWindow::GraphWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GraphWindow)
    , m_chartsManager(new ChartsManager(this))
    , m_timer(new QTimer(this))
    , m_timeCounter(0)
    , m_address(153)
    , m_statFlag(true)
    , m_i2cManager(nullptr)
{
    m_chartsManager->setupChart(ui->chart);


    connect(m_timer, &QTimer::timeout, this, &GraphWindow::onTimer);

    m_timer->start(1000);
}


GraphWindow::~GraphWindow()
{
    delete ui;
}

void GraphWindow::onTimer(){ // timer's updating
    m_timeCounter++;

    if(m_statFlag){ // if flag is checked, send cmd to i2c with inputed addr
        QByteArray data;
        data.append(static_cast<char>(m_address));
        data.append(static_cast<char>(0x00)); // address of X
        data.append(static_cast<char>(0x00)); // for X
        data.append(static_cast<char>(0x00)); // for Y
        data.append(static_cast<char>(0x00)); // for Z
        m_i2cManager->sendData(data);
        m_chartsManager->updateData(m_timeCounter);
        ui->xlcdNumber->display(m_chartsManager->getX());
        ui->ylcdNumber->display(m_chartsManager->getY());
        ui->zlcdNumber->display(m_chartsManager->getZ());
    }
}