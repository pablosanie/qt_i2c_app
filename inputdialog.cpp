#include "inputdialog.h"

InputDialog::InputDialog(QWidget *parent)
    : QDialog(parent)
    , m_label(new QLabel("Input the value:", this))
    , m_spinBox(new QSpinBox(this))
    , m_okButton(new QPushButton("Ok", this))
    , m_cancelButton(new QPushButton("Cancel", this))
    , m_result(0)
{
    setWindowTitle("Input the value");

    // Spinbox's settings
    m_spinBox->setRange(0, 4000000);
    m_spinBox->setValue(100000);

    // Creating layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_label);
    mainLayout->addWidget(m_spinBox);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_okButton);
    buttonLayout->addWidget(m_cancelButton);
    mainLayout->addLayout(buttonLayout);
    connect(m_okButton, &QPushButton::clicked, this, &InputDialog::onOkClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &InputDialog::onCancelClicked);
}
void InputDialog::setLabelText(const QString &text)
{
    m_label->setText(text);
}

void InputDialog::setValue(int value)
{
    m_spinBox->setValue(value);
}

int InputDialog::getValue() const
{
    return m_result;
}

void InputDialog::onOkClicked()
{
    m_result = m_spinBox->value();
    accept();
}

void InputDialog::onCancelClicked()
{
    reject(); // Close dialog with QDialog::Rejected
}