/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout_3;
    QVBoxLayout *verticalLayout_4;
    QVBoxLayout *verticalLayout_5;
    QPushButton *boton_read;
    QPushButton *boton_plot;
    QPushButton *boton_guardar;
    QVBoxLayout *verticalLayout_6;
    QVBoxLayout *verticalLayout_7;
    QLineEdit *lineEdit_2;
    QLineEdit *text_t_min;
    QLineEdit *lineEdit;
    QLineEdit *text_t_max;
    QPushButton *boton_area;
    QLineEdit *text_energy;
    QVBoxLayout *verticalLayout;
    QCustomPlot *plot_cordx;
    QCustomPlot *plot_cordy;
    QCustomPlot *plot_bateria;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setSpacing(0);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setSpacing(0);
        verticalLayout_5->setObjectName("verticalLayout_5");
        boton_read = new QPushButton(centralwidget);
        boton_read->setObjectName("boton_read");

        verticalLayout_5->addWidget(boton_read);

        boton_plot = new QPushButton(centralwidget);
        boton_plot->setObjectName("boton_plot");

        verticalLayout_5->addWidget(boton_plot);

        boton_guardar = new QPushButton(centralwidget);
        boton_guardar->setObjectName("boton_guardar");

        verticalLayout_5->addWidget(boton_guardar);

        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName("verticalLayout_6");
        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setObjectName("verticalLayout_7");

        verticalLayout_6->addLayout(verticalLayout_7);

        lineEdit_2 = new QLineEdit(centralwidget);
        lineEdit_2->setObjectName("lineEdit_2");
        lineEdit_2->setEnabled(false);

        verticalLayout_6->addWidget(lineEdit_2);

        text_t_min = new QLineEdit(centralwidget);
        text_t_min->setObjectName("text_t_min");

        verticalLayout_6->addWidget(text_t_min);

        lineEdit = new QLineEdit(centralwidget);
        lineEdit->setObjectName("lineEdit");
        lineEdit->setEnabled(false);

        verticalLayout_6->addWidget(lineEdit);

        text_t_max = new QLineEdit(centralwidget);
        text_t_max->setObjectName("text_t_max");

        verticalLayout_6->addWidget(text_t_max);

        boton_area = new QPushButton(centralwidget);
        boton_area->setObjectName("boton_area");

        verticalLayout_6->addWidget(boton_area);

        text_energy = new QLineEdit(centralwidget);
        text_energy->setObjectName("text_energy");
        text_energy->setEnabled(false);

        verticalLayout_6->addWidget(text_energy);


        verticalLayout_5->addLayout(verticalLayout_6);


        verticalLayout_4->addLayout(verticalLayout_5);


        verticalLayout_3->addLayout(verticalLayout_4);


        horizontalLayout->addLayout(verticalLayout_3);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        plot_cordx = new QCustomPlot(centralwidget);
        plot_cordx->setObjectName("plot_cordx");

        verticalLayout->addWidget(plot_cordx);

        plot_cordy = new QCustomPlot(centralwidget);
        plot_cordy->setObjectName("plot_cordy");

        verticalLayout->addWidget(plot_cordy);

        plot_bateria = new QCustomPlot(centralwidget);
        plot_bateria->setObjectName("plot_bateria");

        verticalLayout->addWidget(plot_bateria);


        horizontalLayout->addLayout(verticalLayout);

        horizontalLayout->setStretch(1, 1);

        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 21));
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
        boton_read->setText(QCoreApplication::translate("MainWindow", "Leer archivo", nullptr));
        boton_plot->setText(QCoreApplication::translate("MainWindow", "Graficar", nullptr));
#if QT_CONFIG(shortcut)
        boton_plot->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+G", nullptr));
#endif // QT_CONFIG(shortcut)
        boton_guardar->setText(QCoreApplication::translate("MainWindow", "Guardar en .txt", nullptr));
        lineEdit_2->setText(QCoreApplication::translate("MainWindow", "T_Min:", nullptr));
        lineEdit->setText(QCoreApplication::translate("MainWindow", "T_Max:", nullptr));
        boton_area->setText(QCoreApplication::translate("MainWindow", "COMPUTE (area)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
