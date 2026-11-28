#ifndef CHARTSMANAGER_H
#define CHARTSMANAGER_H

#include <QtCharts>
#include <QObject>
#include <QWidget>

class I2CM;
class GraphWindow;

class ChartsManager : public QObject
{
    Q_OBJECT
public:
    explicit ChartsManager(GraphWindow *parent = nullptr, I2CM *i2cm_manager = nullptr);
    ~ChartsManager();
    void setupChart(QChartView *chartView, quint8 series_num = 3);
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
    I2CM *m_i2cManager;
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
