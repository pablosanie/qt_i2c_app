#include "chartsmanager.h"
#include <QMenu>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>
ChartsManager::ChartsManager(QWidget *parent) : QObject(parent){

}

ChartsManager::~ChartsManager() {

}

void ChartsManager::setupChart(){

}
void ChartsManager::updateData(qint64 timerCounter){
    m_series_x->append(timerCounter, m_x);
    m_series_y->append(timerCounter, m_y);
    m_series_z->append(timerCounter, m_z);
    QValueAxis *axisX = qobject_cast<QValueAxis*>(
        m_chart->axes(Qt::Horizontal).first());
    if (axisX && timerCounter > 60)
        axisX->setRange(timerCounter - 60, timerCounter);
}

void ChartsManager::setX(qint32 x){
    m_x = x;
}

void ChartsManager::setY(qint32 y){
    m_y = y;
}

void ChartsManager::setZ(qint32 z){
    m_z = z;
}