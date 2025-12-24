/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.15
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGroupBox *groupBox;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLineEdit *eps1Edit;
    QLineEdit *eps2Edit;
    QLineEdit *x0Edit;
    QLineEdit *x1Edit;
    QLineEdit *fileNameEdit;
    QPushButton *startButton;
    QLabel *iterationsLabel;
    QComboBox *funcComboBox;
    QCustomPlot *widget;
    QLabel *IterationsEdit;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(20, 250, 251, 211));
        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(40, 45, 31, 31));
        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(40, 73, 57, 21));
        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(40, 93, 57, 21));
        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(40, 113, 57, 21));
        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(40, 140, 71, 16));
        eps1Edit = new QLineEdit(groupBox);
        eps1Edit->setObjectName(QString::fromUtf8("eps1Edit"));
        eps1Edit->setGeometry(QRect(110, 50, 113, 22));
        eps2Edit = new QLineEdit(groupBox);
        eps2Edit->setObjectName(QString::fromUtf8("eps2Edit"));
        eps2Edit->setGeometry(QRect(110, 70, 113, 22));
        x0Edit = new QLineEdit(groupBox);
        x0Edit->setObjectName(QString::fromUtf8("x0Edit"));
        x0Edit->setGeometry(QRect(110, 90, 113, 22));
        x1Edit = new QLineEdit(groupBox);
        x1Edit->setObjectName(QString::fromUtf8("x1Edit"));
        x1Edit->setGeometry(QRect(110, 110, 113, 22));
        fileNameEdit = new QLineEdit(groupBox);
        fileNameEdit->setObjectName(QString::fromUtf8("fileNameEdit"));
        fileNameEdit->setGeometry(QRect(110, 140, 113, 16));
        startButton = new QPushButton(groupBox);
        startButton->setObjectName(QString::fromUtf8("startButton"));
        startButton->setGeometry(QRect(40, 170, 80, 22));
        iterationsLabel = new QLabel(centralwidget);
        iterationsLabel->setObjectName(QString::fromUtf8("iterationsLabel"));
        iterationsLabel->setGeometry(QRect(140, 210, 57, 31));
        funcComboBox = new QComboBox(centralwidget);
        funcComboBox->addItem(QString());
        funcComboBox->addItem(QString());
        funcComboBox->setObjectName(QString::fromUtf8("funcComboBox"));
        funcComboBox->setGeometry(QRect(20, 190, 111, 22));
        widget = new QCustomPlot(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(340, 130, 381, 331));
        IterationsEdit = new QLabel(centralwidget);
        IterationsEdit->setObjectName(QString::fromUtf8("IterationsEdit"));
        IterationsEdit->setGeometry(QRect(20, 216, 111, 20));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 19));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "GroupBox", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "eps1", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "eps2", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "x0", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "x1", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\320\230\320\274\321\217 \321\204\320\260\320\271\320\273\320\260", nullptr));
        startButton->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\200\321\202", nullptr));
        iterationsLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        funcComboBox->setItemText(0, QCoreApplication::translate("MainWindow", "\320\244\321\203\320\275\320\272\321\206\320\270\321\217 \342\204\2261", nullptr));
        funcComboBox->setItemText(1, QCoreApplication::translate("MainWindow", "\320\244\321\203\320\275\320\272\321\206\320\270\321\217 \342\204\2262", nullptr));

        IterationsEdit->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\273-\320\262\320\276 \320\270\321\202\320\265\321\200\320\260\321\206\320\270\320\271:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
