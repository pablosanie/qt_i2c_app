/********************************************************************************
** Form generated from reading UI file 'graphwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GRAPHWINDOW_H
#define UI_GRAPHWINDOW_H

#include <QtCharts/QChartView>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_GraphWindow
{
public:
    QVBoxLayout *verticalLayout;
    QChartView *chart;
    QHBoxLayout *horizontalLayout_5;
    QLCDNumber *xlcdNumber;
    QLCDNumber *ylcdNumber;
    QLCDNumber *zlcdNumber;
    QPushButton *TurnOnButton;

    void setupUi(QWidget *GraphWindow)
    {
        if (GraphWindow->objectName().isEmpty())
            GraphWindow->setObjectName("GraphWindow");
        GraphWindow->resize(960, 567);
        verticalLayout = new QVBoxLayout(GraphWindow);
        verticalLayout->setObjectName("verticalLayout");
        chart = new QChartView(GraphWindow);
        chart->setObjectName("chart");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(chart->sizePolicy().hasHeightForWidth());
        chart->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(chart);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        xlcdNumber = new QLCDNumber(GraphWindow);
        xlcdNumber->setObjectName("xlcdNumber");

        horizontalLayout_5->addWidget(xlcdNumber);

        ylcdNumber = new QLCDNumber(GraphWindow);
        ylcdNumber->setObjectName("ylcdNumber");

        horizontalLayout_5->addWidget(ylcdNumber);

        zlcdNumber = new QLCDNumber(GraphWindow);
        zlcdNumber->setObjectName("zlcdNumber");

        horizontalLayout_5->addWidget(zlcdNumber);

        TurnOnButton = new QPushButton(GraphWindow);
        TurnOnButton->setObjectName("TurnOnButton");

        horizontalLayout_5->addWidget(TurnOnButton);


        verticalLayout->addLayout(horizontalLayout_5);


        retranslateUi(GraphWindow);

        QMetaObject::connectSlotsByName(GraphWindow);
    } // setupUi

    void retranslateUi(QWidget *GraphWindow)
    {
        GraphWindow->setWindowTitle(QCoreApplication::translate("GraphWindow", "Form", nullptr));
        TurnOnButton->setText(QCoreApplication::translate("GraphWindow", "Turn on MMA7660FC", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GraphWindow: public Ui_GraphWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GRAPHWINDOW_H
