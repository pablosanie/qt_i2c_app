#ifndef GRAPHWINDOW_H
#define GRAPHWINDOW_H

#include <QWidget>
#include <QtCharts>
#include "chartsmanager.h"
#include "i2cm.h"

QT_BEGIN_NAMESPACE
namespace Ui { class GraphWindow; }
QT_END_NAMESPACE

class GraphWindow : public QWidget
{
    Q_OBJECT
public:
    explicit GraphWindow(QWidget *parent = nullptr, I2CM *i2cm_manager = nullptr);
    ~GraphWindow();
    ChartsManager* chartsManager() { return m_chartsManager; }
    void setStatFlag(bool stat) { m_statFlag = stat; }
    void setAddress(quint8 addr) { m_address = addr; }
    void setRegister(quint8 reg) { m_reg = reg; }
    void setAxises(quint8 axises);
private:
    Ui::GraphWindow *ui;
    ChartsManager *m_chartsManager;
    QTimer *m_timer; // timer
    qint64 m_timeCounter; // counter
    uint8_t m_address;
    uint8_t m_reg;


    bool m_statFlag; // state of stat flag
    I2CM *m_i2cManager;
private slots:
    void onTimer();
    void onTurnOnButtonClicked();
public slots:
    void onDisconnectPort();
protected:
    void closeEvent(QCloseEvent *event) override;
    void showEvent(QShowEvent *event) override;
signals:
};

#endif // GRAPHWINDOW_H
