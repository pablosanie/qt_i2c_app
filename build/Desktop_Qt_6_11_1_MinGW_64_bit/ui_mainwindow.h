/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QSpinBox *baudrateBox;
    QHBoxLayout *horizontalLayout;
    QPushButton *refreshButton;
    QComboBox *portComboBox;
    QPushButton *connectButton;
    QHBoxLayout *horizontalLayout_2;
    QTextBrowser *receivedText;
    QVBoxLayout *verticalLayout;
    QPushButton *ATInfoButton;
    QPushButton *ATHelpButton;
    QPushButton *ATButton;
    QPushButton *ATScanButton;
    QPushButton *ATI2COpenButton;
    QPushButton *ATI2CPullUpButton;
    QPushButton *ATI2CSAddrButton;
    QPushButton *ATI2CWriteButton;
    QPushButton *ATI2CReadButton;
    QPushButton *ATI2CWRButton;
    QPushButton *ATI2CCfgButton;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_3;
    QLineEdit *commandObject;
    QPushButton *cmdSendButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 630);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        horizontalLayout_3->addWidget(label_2);

        baudrateBox = new QSpinBox(centralwidget);
        baudrateBox->setObjectName("baudrateBox");
        baudrateBox->setKeyboardTracking(true);
        baudrateBox->setMaximum(400000);
        baudrateBox->setValue(100000);

        horizontalLayout_3->addWidget(baudrateBox);


        verticalLayout_2->addLayout(horizontalLayout_3);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        refreshButton = new QPushButton(centralwidget);
        refreshButton->setObjectName("refreshButton");

        horizontalLayout->addWidget(refreshButton);

        portComboBox = new QComboBox(centralwidget);
        portComboBox->setObjectName("portComboBox");

        horizontalLayout->addWidget(portComboBox);

        connectButton = new QPushButton(centralwidget);
        connectButton->setObjectName("connectButton");

        horizontalLayout->addWidget(connectButton);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        receivedText = new QTextBrowser(centralwidget);
        receivedText->setObjectName("receivedText");
        QSizePolicy sizePolicy(QSizePolicy::Policy::MinimumExpanding, QSizePolicy::Policy::MinimumExpanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(receivedText->sizePolicy().hasHeightForWidth());
        receivedText->setSizePolicy(sizePolicy);

        horizontalLayout_2->addWidget(receivedText);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        ATInfoButton = new QPushButton(centralwidget);
        ATInfoButton->setObjectName("ATInfoButton");

        verticalLayout->addWidget(ATInfoButton);

        ATHelpButton = new QPushButton(centralwidget);
        ATHelpButton->setObjectName("ATHelpButton");

        verticalLayout->addWidget(ATHelpButton);

        ATButton = new QPushButton(centralwidget);
        ATButton->setObjectName("ATButton");

        verticalLayout->addWidget(ATButton);

        ATScanButton = new QPushButton(centralwidget);
        ATScanButton->setObjectName("ATScanButton");

        verticalLayout->addWidget(ATScanButton);

        ATI2COpenButton = new QPushButton(centralwidget);
        ATI2COpenButton->setObjectName("ATI2COpenButton");

        verticalLayout->addWidget(ATI2COpenButton);

        ATI2CPullUpButton = new QPushButton(centralwidget);
        ATI2CPullUpButton->setObjectName("ATI2CPullUpButton");

        verticalLayout->addWidget(ATI2CPullUpButton);

        ATI2CSAddrButton = new QPushButton(centralwidget);
        ATI2CSAddrButton->setObjectName("ATI2CSAddrButton");

        verticalLayout->addWidget(ATI2CSAddrButton);

        ATI2CWriteButton = new QPushButton(centralwidget);
        ATI2CWriteButton->setObjectName("ATI2CWriteButton");

        verticalLayout->addWidget(ATI2CWriteButton);

        ATI2CReadButton = new QPushButton(centralwidget);
        ATI2CReadButton->setObjectName("ATI2CReadButton");

        verticalLayout->addWidget(ATI2CReadButton);

        ATI2CWRButton = new QPushButton(centralwidget);
        ATI2CWRButton->setObjectName("ATI2CWRButton");

        verticalLayout->addWidget(ATI2CWRButton);

        ATI2CCfgButton = new QPushButton(centralwidget);
        ATI2CCfgButton->setObjectName("ATI2CCfgButton");

        verticalLayout->addWidget(ATI2CCfgButton);


        horizontalLayout_2->addLayout(verticalLayout);


        verticalLayout_2->addLayout(horizontalLayout_2);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");

        horizontalLayout_4->addWidget(label_3);

        commandObject = new QLineEdit(centralwidget);
        commandObject->setObjectName("commandObject");
        commandObject->setClearButtonEnabled(false);

        horizontalLayout_4->addWidget(commandObject);

        cmdSendButton = new QPushButton(centralwidget);
        cmdSendButton->setObjectName("cmdSendButton");

        horizontalLayout_4->addWidget(cmdSendButton);


        verticalLayout_2->addLayout(horizontalLayout_4);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Baudrate", nullptr));
        refreshButton->setText(QCoreApplication::translate("MainWindow", "Refresh", nullptr));
        connectButton->setText(QCoreApplication::translate("MainWindow", "Connect", nullptr));
        ATInfoButton->setText(QCoreApplication::translate("MainWindow", "AT+INFO", nullptr));
        ATHelpButton->setText(QCoreApplication::translate("MainWindow", "AT+HELP", nullptr));
        ATButton->setText(QCoreApplication::translate("MainWindow", "AT", nullptr));
        ATScanButton->setText(QCoreApplication::translate("MainWindow", "AT+SCAN", nullptr));
        ATI2COpenButton->setText(QCoreApplication::translate("MainWindow", "AT+I2COPEN", nullptr));
        ATI2CPullUpButton->setText(QCoreApplication::translate("MainWindow", "AT+I2CPULLUP", nullptr));
        ATI2CSAddrButton->setText(QCoreApplication::translate("MainWindow", "AT+I2CSADDR", nullptr));
        ATI2CWriteButton->setText(QCoreApplication::translate("MainWindow", "AT+I2CWRITE", nullptr));
        ATI2CReadButton->setText(QCoreApplication::translate("MainWindow", "AT+I2CREAD", nullptr));
        ATI2CWRButton->setText(QCoreApplication::translate("MainWindow", "AT+I2CWR", nullptr));
        ATI2CCfgButton->setText(QCoreApplication::translate("MainWindow", "AT+I2CCFG", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "CMD", nullptr));
        cmdSendButton->setText(QCoreApplication::translate("MainWindow", "Send", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
