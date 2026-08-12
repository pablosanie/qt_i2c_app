#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QtCharts>
#include <QSerialPort>
#include <QComboBox>
#include <QSerialPortInfo>
#include <QTimer>
#include <QRandomGenerator>
#include "chartsmanager.h"
#include "i2cm.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void populatePorts(); // populating COM ports

private:
    Ui::MainWindow *ui;
    QTimer *m_timer;
    ChartsManager *m_chart;
    I2CM m_i2cManager;
};
#endif // MAINWINDOW_H
