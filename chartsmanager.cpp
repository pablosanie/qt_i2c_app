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
    m_series_x->append(timerCounter, /* */);
    QValueAxis *axisX = qobject_cast<QValueAxis*>(
        m_chart->axes(Qt::Horizontal).first());
    if (axisX && timerCounter > 60)
        axisX->setRange(timerCounter - 60, timerCounter);
}