#include "toolbar.h"
#include "mainwindow.h"
#include <QToolBar>
#include <QComboBox>
#include <QObject>
#include "inputdialog.h"

ToolBar::ToolBar(MainWindow *parent)
    : QObject(parent)
    , m_mainWindow(parent)
    , m_connectAction(nullptr)
    , m_scaleBox(nullptr)
    , m_baudRate(100000)
{}

QToolBar* ToolBar::createToolBar(){
    QToolBar *ptb = new QToolBar("Toolbar");
    m_connectAction = ptb->addAction("Connect", this, &ToolBar::onConnectActionTriggered);
    ptb->addSeparator();
    m_scaleBox = new QComboBox(ptb);
    m_scaleBox->addItem("Baudrate: 100000 byte/s");
    m_scaleBox->addItem("Baudrate: 200000 byte/s");
    m_scaleBox->addItem("Baudrate: 400000 byte/s");
    m_scaleBox->addItem("Baudrate: another");
    m_scaleBox->setCurrentIndex(0);
    ptb->addWidget(m_scaleBox);

    QWidget *spacer = new QWidget(ptb);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    ptb->addWidget(spacer);

    QLabel *graphLabel = new QLabel("MMA7660FC's graph: ", ptb);
    ptb->addWidget(graphLabel);

    m_configureAction = ptb->addAction("⚙ Settings", this, &ToolBar::onConfigureGraphTriggered);
    ptb->addSeparator();

    m_showGraphAction = ptb->addAction("Show", this, &ToolBar::onShowGraphTriggered);
    ptb->addSeparator();



    connect(m_scaleBox, &QComboBox::currentIndexChanged, this, [this](int index){
        switch(index){
        case 0: m_mainWindow->setBaudrate(100000); break;
        case 1:m_mainWindow->setBaudrate(200000); break;
        case 2: m_mainWindow->setBaudrate(400000);break;
        case 3:
            InputDialog dialog(m_mainWindow);
            dialog.setLabelText("Input the baudrate's value: ");
            dialog.setValue(m_baudRate);
            if (dialog.exec() == QDialog::Accepted) {
                int value = dialog.getValue();
                m_baudRate = value;
                m_mainWindow->setBaudrate(value);
                qDebug() << "Setted baudrate:" << value;
            }
        }
    });
    connect(m_mainWindow, &MainWindow::connectClick, this, &ToolBar::onConnected);
    connect(m_mainWindow, &MainWindow::disconnectClick, this, &ToolBar::onDisconnected);


    return ptb;
}
void ToolBar::onConnected(){
    m_scaleBox->setEnabled(false);
}
void ToolBar::onDisconnected(){
    m_scaleBox->setEnabled(true);
}

void ToolBar::updateBaudrateCombo(int value)
{
    if (!m_scaleBox) return;

    m_scaleBox->blockSignals(true);

    if (value == 100000) {
        m_scaleBox->setCurrentIndex(0);
    } else if (value == 200000) {
        m_scaleBox->setCurrentIndex(1);
    } else if (value == 400000) {
        m_scaleBox->setCurrentIndex(2);
    } else {
        m_scaleBox->setCurrentIndex(3);
    }

    m_scaleBox->blockSignals(false);
}

void ToolBar::setConnectActionText(const QString &text)
{
    if (m_connectAction) {
        m_connectAction->setText(text);
    }
}
void ToolBar::onConnectActionTriggered()
{
    emit connectRequest(); // send a signal
}
void ToolBar::onShowGraphTriggered()
{

    emit showGraphRequest(); // send a signal to show graph
}
void ToolBar::onConfigureGraphTriggered()
{
    emit configureGraphRequest();
}