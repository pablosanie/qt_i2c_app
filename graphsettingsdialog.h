#ifndef GRAPHSETTINGSDIALOG_H
#define GRAPHSETTINGSDIALOG_H

#include <QWidget>
#include <QDialog>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>

class GraphSettingsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit GraphSettingsDialog(QWidget *parent = nullptr);

private slots:
    void onOkClicked();
    void onCancelClicked();
    void setDefaultSettings();
private:
    QLabel *m_label;
    QSpinBox *m_addrBox; // address of slave
    QSpinBox *m_regBox; // first reg of slave
    QSpinBox *m_quantityOfAxisesBox; // quantity of axises (1-3)
    QCheckBox *m_statBox; // send or not stats
    QPushButton *m_accelerometerButton; // set to typical settings of MMA7660FC
    QPushButton *m_okButton; // ok
    QPushButton *m_cancelButton; // cancel
signals:
    void settingsStatus(bool stat, quint8 addr, quint8 reg, quint8 axises);
};

#endif // GRAPHSETTINGSDIALOG_H
