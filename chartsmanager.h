#ifndef CHARTSMANAGER_H
#define CHARTSMANAGER_H

#include <QtCharts>
#include <QObject>
#include <QWidget>

class GraphWindow;

class ChartsManager : public QObject
{
    Q_OBJECT
public:
    explicit ChartsManager(GraphWindow *parent = nullptr);
    ~ChartsManager();
    void setupChart(QChartView *chartView);
    void updateData(qint64 timer);
    void setX(double x);
    void setY(double y);
    void setZ(double z);
    // --- Getters ---
    double getX();
    double getY();
    double getZ();
private:
    GraphWindow *m_mainWindow;
    QChart *m_chart;
    QLineSeries *m_series_x;
    QLineSeries *m_series_y;
    QLineSeries *m_series_z;
    qint32 m_size;
    double m_x;
    double m_y;
    double m_z;
private slots:
    void onXYZsent(double gx, double gy, double gz);
};

#endif // CHARTSMANAGER_H
