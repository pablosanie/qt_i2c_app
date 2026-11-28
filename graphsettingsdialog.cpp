#include "graphsettingsdialog.h"

GraphSettingsDialog::GraphSettingsDialog(QWidget *parent)
    : QDialog(parent)
    , m_label(new QLabel("Settings: ", this))
    , m_addrBox(new QSpinBox(this))
    , m_regBox(new QSpinBox(this))
    , m_quantityOfAxisesBox(new QSpinBox(this))
    , m_statBox(new QCheckBox("Send statistics",this))
    , m_accelerometerButton(new QPushButton("MMA7660FC Defaults", this))
    , m_okButton(new QPushButton("Ok", this))
    , m_cancelButton(new QPushButton("Cancel", this))
{
    setWindowTitle("Graph Settings");
    setModal(false);

    m_addrBox->setDisplayIntegerBase(16);
    m_addrBox->setPrefix("0x");
    m_addrBox->setMinimum(0);
    m_addrBox->setMaximum(0x7F);
    m_addrBox->setValue(0x4C);
    m_quantityOfAxisesBox->setMinimum(1);
    m_quantityOfAxisesBox->setMaximum(3);
    m_quantityOfAxisesBox->setValue(3);

    m_regBox->setDisplayIntegerBase(16);
    m_regBox->setPrefix("0x");
    // Layouts
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_label);

    // Address
    QHBoxLayout *addrLayout = new QHBoxLayout();
    addrLayout->addWidget(new QLabel("Register address:", this));
    addrLayout->addWidget(m_addrBox);
    mainLayout->addLayout(addrLayout);

    // Register
    QHBoxLayout *regLayout = new QHBoxLayout();
    regLayout->addWidget(new QLabel("Register address:", this));
    regLayout->addWidget(m_regBox);
    mainLayout->addLayout(regLayout);

    // Quantity of axises
    QHBoxLayout *axisesLayout = new QHBoxLayout();
    axisesLayout->addWidget(new QLabel("Number of axises:", this));
    axisesLayout->addWidget(m_quantityOfAxisesBox);
    mainLayout->addLayout(axisesLayout);

    // Statistics checkbox
    mainLayout->addWidget(m_statBox);

    // Accelerometer button
    mainLayout->addWidget(m_accelerometerButton);

    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_okButton);
    buttonLayout->addWidget(m_cancelButton);
    mainLayout->addLayout(buttonLayout);
    connect(m_okButton, &QPushButton::clicked, this, &GraphSettingsDialog::onOkClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &GraphSettingsDialog::onCancelClicked);
    connect(m_accelerometerButton, &QPushButton::clicked, this, &GraphSettingsDialog::setDefaultSettings);
}

void GraphSettingsDialog::onOkClicked()
{
    emit settingsStatus(m_statBox->isChecked(), m_addrBox->value(), m_regBox->value(), m_quantityOfAxisesBox->value());
    accept();
}

void GraphSettingsDialog::onCancelClicked()
{
    reject(); // Close dialog with QDialog::Rejected
}

void GraphSettingsDialog::setDefaultSettings()
{
    // typical settings for MMA7660FC
    m_addrBox->setValue(0x4C);
    m_regBox->setValue(0x00);  // x
    m_quantityOfAxisesBox->setValue(3);
    m_statBox->setChecked(true);

    qDebug() << "Default MMA7660FC settings applied";
}