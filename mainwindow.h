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
#include <QChartView>
#include "chartsmanager.h"
#include "i2cm.h"
#include "toolbar.h"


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
    QByteArray parseCommandString(const QString &cmd);
    // --- Getters ---
    qint64 getTimeCounter();
    int getBaudrate();
    bool getStatFlag();


    QToolBar* createToolBar();

    // --- Setters ---
    void setBaudrate(int value);
signals:
    void statIsTurnedOn();
    void statIsTurnedOff();
    void disconnectClick();
    void connectClick();
private:
    // --- UI ---
    Ui::MainWindow *ui;
    ToolBar *m_toolBar;
    bool m_statFlag;

    QTimer *m_timer;
    qint64 m_timeCounter;
    int m_baudRate;
    quint8 m_address;
    ChartsManager *m_chartsManager;
    I2CM m_i2cManager;

private slots:
    void onConnected();
    void onDisconnected();
    void onTimer();
    void onConnectClicked();
    void onBaudrateBoxChanged(int value);
    void onAddressBoxChanged(int value);
    void onCmdSendClicked();
    void onDataSent(const QByteArray &data);
    void onDataRead(const QByteArray &data);
    void onStatBoxChanged();
};
#endif // MAINWINDOW_H
