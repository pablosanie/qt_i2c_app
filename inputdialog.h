#ifndef INPUTDIALOG_H
#define INPUTDIALOG_H

#include <QObject>
#include <QWidget>
#include <QDialog>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpinBox>
class InputDialog : public QDialog
{
    Q_OBJECT
public:
    explicit InputDialog(QWidget *parent = nullptr);
    // --- Setters ---
    void setLabelText(const QString &text); //
    void setValue(int value); // set baudrate
    // --- Getters
    int getValue() const;
private slots:
    void onOkClicked();
    void onCancelClicked();
private:
    QLabel *m_label;
    QSpinBox *m_spinBox; // baudrate
    QPushButton *m_okButton; // ok
    QPushButton *m_cancelButton; // cancel
    int m_result;

};

#endif // INPUTDIALOG_H
