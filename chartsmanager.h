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
protected:
    QChart *m_chart;
    QLineSeries *m_series_x;
    QLineSeries *m_series_y;
    QLineSeries *m_series_z;
    qint32 m_size;
};

#endif // CHARTSMANAGER_H
