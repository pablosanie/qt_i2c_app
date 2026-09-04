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
#include "graphsettingsdialog.h"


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
    void statIsTurnedOn(); // stat flag is turned on
    void statIsTurnedOff(); // stat flag is turned off
    void disconnectClick(); // user clicked to disconnect
    void connectClick(); // user clicked to connect
    void disconnectPort();
private:
    // --- UI ---
    Ui::MainWindow *ui;
    ToolBar *m_toolBar; // toolbar class
    bool m_statFlag; // state of stat flag

    QTimer *m_timer; // timer
    qint64 m_timeCounter; // counter
    int m_baudRate; // baudrate of I2CM
    quint8 m_address; // address of I2C slave device
    ChartsManager *m_chartsManager; // XYZ chart class
    GraphWindow *m_graphWindow;
    I2CM m_i2cManager; // I2C device class
    GraphSettingsDialog *m_settingsDialog; // graph settings

private slots:
    void onShowGraphClicked();
    void onConnected();
    void onRefreshClicked();
    void onDisconnected();
    //void onTimer();
    void onConnectClicked();
    void onBaudrateBoxChanged(int value);
    void onAddressBoxChanged(int value);
    void onCmdSendClicked();
    void onDataSent(const QByteArray &data);
    void onDataRead(const QByteArray &data);
    void onConfigureGraphClicked();
    void onSettingsApplied(bool stat, quint8 addr, quint8 reg, quint8 axises);

    void onATButtonClicked();
    void onATScanButtonClicked();
    void onATHelpButtonClicked();
    void onATInfoButtonClicked();
    void onATI2COpenButtonClicked();
    void onATI2CPullUpButtonClicked();
    void onATI2CWriteButtonClicked();
    void onATI2CSAddrButtonClicked();
    void onATI2CReadButtonClicked();
    void onATI2CWRButtonClicked();
    void onATI2CCFGButtonClicked();
    //void onStatBoxChanged();
};
#endif // MAINWINDOW_H
