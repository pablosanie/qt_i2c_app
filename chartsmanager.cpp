#include "chartsmanager.h"
#include "graphwindow.h"
#include <QMenu>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>

ChartsManager::ChartsManager(GraphWindow *parent) : m_mainWindow(parent){
    connect(m_i) // доделать
}

ChartsManager::~ChartsManager() {

}

void ChartsManager::setupChart(QChartView *chartView){
    m_series_x = new QLineSeries();
    m_series_y = new QLineSeries();
    m_series_z = new QLineSeries();

    m_chart = new QChart();

    m_chart->addSeries(m_series_x);
    m_chart->addSeries(m_series_y);
    m_chart->addSeries(m_series_z);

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
    m_series_y->attachAxis(axisX);
    m_series_y->attachAxis(axisY);
    m_series_z->attachAxis(axisX);
    m_series_z->attachAxis(axisY);

    // Axises's names
    m_series_x->setName("x");
    m_series_y->setName("y");
    m_series_z->setName("z");

    // Set chart into QChartView
    chartView->setChart(m_chart);
    chartView->setRenderHint(QPainter::Antialiasing);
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