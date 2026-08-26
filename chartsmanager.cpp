#include "chartsmanager.h"
#include "graphwindow.h"
#include "i2cm.h"
#include <QMenu>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>

ChartsManager::ChartsManager(GraphWindow *parent, I2CM *i2cm_manager) : m_mainWindow(parent)
    , m_i2cManager(i2cm_manager)

{
    if(m_i2cManager)connect(m_i2cManager, &I2CM::sendXYZtoChart, this, &ChartsManager::onXYZsent); //
}

ChartsManager::~ChartsManager() {

}

void ChartsManager::setupChart(QChartView *chartView, quint8 series_num){
    qDebug() << "ChartsManager::setupChart start";
    m_series_x = new QLineSeries();
    qDebug() << "m_series_x created";
    if(series_num >= 2){
    m_series_y = new QLineSeries();
    qDebug() << "m_series_y created";
    }
    if(series_num >=3){
    m_series_z = new QLineSeries();
    qDebug() << "m_series_z created";
    }
    m_chart = new QChart();
    qDebug() << "m_chart created";

    m_chart->addSeries(m_series_x);
    if(series_num >= 2)m_chart->addSeries(m_series_y);
    if(series_num >= 3)m_chart->addSeries(m_series_z);
    qDebug() << "series added to chart";

    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText("Time (s)");
    axisX->setRange(0,60);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Acceleration (m/s^2)");
    axisY->setRange(-15,15);

    // Axises's positions
    m_chart->addAxis(axisX, Qt::AlignBottom);
    m_chart->addAxis(axisY, Qt::AlignLeft);
    m_series_x->attachAxis(axisX);
    m_series_x->attachAxis(axisY);
    if(series_num >= 2)m_series_y->attachAxis(axisX);
    if(series_num >= 2)m_series_y->attachAxis(axisY);
    if(series_num >= 3)m_series_z->attachAxis(axisX);
    if(series_num >= 3)m_series_z->attachAxis(axisY);
    qDebug() << "axes attached";

    // Axises's names
    m_series_x->setName("x");
    if(series_num >= 2)m_series_y->setName("y");
    if(series_num >= 3)m_series_z->setName("z");

    // Set chart into QChartView
    qDebug() << "setting chart to view...";
    qDebug() << "chartView =" << chartView;

    if (!chartView) {
        qDebug() << "ERROR: chartView is nullptr!";
        return;
    }
    chartView->setChart(m_chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    qDebug() << "ChartsManager::setupChart finished";

}
void ChartsManager::updateData(qint64 timerCounter){ // updates chart
    m_series_x->append(timerCounter, m_x); // (t, Acc)
    m_series_y->append(timerCounter, m_y);
    m_series_z->append(timerCounter, m_z);
    QValueAxis *axisX = qobject_cast<QValueAxis*>(
        m_chart->axes(Qt::Horizontal).first());
    if (axisX && timerCounter > 60)
        axisX->setRange(timerCounter - 60, timerCounter); // shifts graph
}

void ChartsManager::setX(double x){
    m_x = x;
}

void ChartsManager::setY(double y){
    m_y = y;
}

void ChartsManager::setZ(double z){
    m_z = z;
}


double ChartsManager::getX(){
    return m_x;
}

double ChartsManager::getY(){
    return m_y;
}

double ChartsManager::getZ(){
    return m_z;
}

// --- Slots ---
void ChartsManager::onXYZsent(double gx, double gy, double gz){
    setX(gx);
    setY(gy);
    setZ(gz);
}