#ifndef CHARTSMANAGER_H
#define CHARTSMANAGER_H

#include <QtCharts>
#include <QObject>
#include <QWidget>



class ChartsManager : public QObject
{
    Q_OBJECT
public:
    ChartsManager(QWidget *parent = nullptr);
    ~ChartsManager();
    void setupChart();
    void updateData(qint64 timer);
    void setX(qint32 x);
    void setY(qint32 y);
    void setZ(qint32 z);
protected:
    QChart *m_chart;
    QLineSeries *m_series_x;
    QLineSeries *m_series_y;
    QLineSeries *m_series_z;
    qint32 m_size;
    qint32 m_x;
    qint32 m_y;
    qint32 m_z;
};

#endif // CHARTSMANAGER_H
