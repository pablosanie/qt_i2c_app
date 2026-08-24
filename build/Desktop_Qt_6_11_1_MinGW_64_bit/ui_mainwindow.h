/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCharts/QChartView>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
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
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QSpinBox *baudrateBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QSpinBox *addressBox;
    QHBoxLayout *horizontalLayout;
    QPushButton *refreshButton;
    QComboBox *portComboBox;
    QPushButton *connectButton;
    QTextBrowser *receivedText;
    QCheckBox *statBox;
    QHBoxLayout *horizontalLayout_5;
    QLCDNumber *xlcdNumber;
    QLCDNumber *ylcdNumber;
    QLCDNumber *zlcdNumber;
    QSpacerItem *verticalSpacer;
    QTextBrowser *sentText;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_3;
    QLineEdit *commandObject;
    QPushButton *cmdSendButton;
    QChartView *chart;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 630);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(5);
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

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label = new QLabel(centralwidget);
        label->setObjectName("label");

        horizontalLayout_2->addWidget(label);

        addressBox = new QSpinBox(centralwidget);
        addressBox->setObjectName("addressBox");
        addressBox->setMinimum(153);
        addressBox->setMaximum(255);

        horizontalLayout_2->addWidget(addressBox);


        verticalLayout_2->addLayout(horizontalLayout_2);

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

        receivedText = new QTextBrowser(centralwidget);
        receivedText->setObjectName("receivedText");
        QSizePolicy sizePolicy(QSizePolicy::Policy::MinimumExpanding, QSizePolicy::Policy::MinimumExpanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(receivedText->sizePolicy().hasHeightForWidth());
        receivedText->setSizePolicy(sizePolicy);

        verticalLayout_2->addWidget(receivedText);

        statBox = new QCheckBox(centralwidget);
        statBox->setObjectName("statBox");
        statBox->setChecked(true);

        verticalLayout_2->addWidget(statBox);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        xlcdNumber = new QLCDNumber(centralwidget);
        xlcdNumber->setObjectName("xlcdNumber");

        horizontalLayout_5->addWidget(xlcdNumber);

        ylcdNumber = new QLCDNumber(centralwidget);
        ylcdNumber->setObjectName("ylcdNumber");

        horizontalLayout_5->addWidget(ylcdNumber);

        zlcdNumber = new QLCDNumber(centralwidget);
        zlcdNumber->setObjectName("zlcdNumber");

        horizontalLayout_5->addWidget(zlcdNumber);


        verticalLayout_2->addLayout(horizontalLayout_5);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer);

        sentText = new QTextBrowser(centralwidget);
        sentText->setObjectName("sentText");
        sizePolicy.setHeightForWidth(sentText->sizePolicy().hasHeightForWidth());
        sentText->setSizePolicy(sizePolicy);

        verticalLayout_2->addWidget(sentText);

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


        gridLayout->addLayout(verticalLayout_2, 1, 0, 1, 1);

        chart = new QChartView(centralwidget);
        chart->setObjectName("chart");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(chart->sizePolicy().hasHeightForWidth());
        chart->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(chart, 0, 1, 2, 1);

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
        label->setText(QCoreApplication::translate("MainWindow", "Address", nullptr));
        refreshButton->setText(QCoreApplication::translate("MainWindow", "Refresh", nullptr));
        connectButton->setText(QCoreApplication::translate("MainWindow", "Connect", nullptr));
        statBox->setText(QCoreApplication::translate("MainWindow", "Get stats", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "CMD", nullptr));
        cmdSendButton->setText(QCoreApplication::translate("MainWindow", "Send", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
