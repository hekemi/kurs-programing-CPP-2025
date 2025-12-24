/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionNEW;
    QWidget *centralwidget;
    QPushButton *pushButtonStart;
    QPushButton *pushButtonReStart;
    QPushButton *pushButtonSave;
    QPushButton *pushButtonLoad;
    QSpinBox *spinBox;
    QLabel *labelMinDist;
    QLineEdit *lineEdit_12;
    QSpinBox *spinBox_2;
    QLabel *labelDistConnect;
    QLineEdit *lineEdit_13;
    QSpinBox *spinBox_3;
    QSlider *horMinDIst;
    QSlider *horDistConnect;
    QGroupBox *infoGroupBox;
    QVBoxLayout *verticalLayoutInfo;
    QLabel *labelMassInfo;
    QLabel *labelImpulseInfo;
    QLabel *labelMomentInfo;
    QLabel *labelEnergyInfo;
    QLabel *labelTopStars;
    QTextEdit *textEditTopStars;
    QGroupBox *legendGroupBox;
    QVBoxLayout *verticalLayoutLegend;
    QLabel *labelLegend1;
    QLabel *labelLegend2;
    QLabel *labelLegend3;
    QLabel *labelLegend4;
    QLabel *labelLegend5;
    QLabel *labelLegend6;
    QLabel *labelLegend7;
    QGroupBox *leftPanelGroupBox;
    QVBoxLayout *verticalLayoutLeftPanel;
    QLabel *labelParam1;
    QLineEdit *lineEditStarCount;
    QLabel *labelParam2;
    QLineEdit *lineEditSunMass;
    QLabel *labelParam3;
    QLineEdit *lineEditSunCoords;
    QLabel *labelParam4;
    QLineEdit *lineEditTime;
    QLabel *labelParam5;
    QLineEdit *lineEditSteps;
    QLabel *labelParam6;
    QLineEdit *lineEditTotalMass;
    QLabel *labelParam7;
    QLineEdit *lineEditImpulse;
    QLabel *labelParam8;
    QLineEdit *lineEditMoment;
    QLabel *labelParam9;
    QLineEdit *lineEditPotEnergy;
    QLabel *labelParam10;
    QLineEdit *lineEditKinEnergy;
    QLabel *labelParam11;
    QLineEdit *lineEditTotalEnergy;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout_3;
    QHBoxLayout *horizontalLayout;
    QLabel *labelStarsCount;
    QSpinBox *spinStarsCount;
    QHBoxLayout *horizontalLayout_2;
    QLabel *labelBorder;
    QSpinBox *spinBorder;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1200, 700);
        actionNEW = new QAction(MainWindow);
        actionNEW->setObjectName(QString::fromUtf8("actionNEW"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        pushButtonStart = new QPushButton(centralwidget);
        pushButtonStart->setObjectName(QString::fromUtf8("pushButtonStart"));
        pushButtonStart->setGeometry(QRect(20, 10, 167, 22));
        pushButtonReStart = new QPushButton(centralwidget);
        pushButtonReStart->setObjectName(QString::fromUtf8("pushButtonReStart"));
        pushButtonReStart->setGeometry(QRect(20, 40, 167, 22));
        pushButtonSave = new QPushButton(centralwidget);
        pushButtonSave->setObjectName(QString::fromUtf8("pushButtonSave"));
        pushButtonSave->setGeometry(QRect(20, 70, 31, 22));
        pushButtonLoad = new QPushButton(centralwidget);
        pushButtonLoad->setObjectName(QString::fromUtf8("pushButtonLoad"));
        pushButtonLoad->setGeometry(QRect(60, 70, 31, 22));
        spinBox = new QSpinBox(centralwidget);
        spinBox->setObjectName(QString::fromUtf8("spinBox"));
        spinBox->setGeometry(QRect(10, 100, 131, 21));
        labelMinDist = new QLabel(centralwidget);
        labelMinDist->setObjectName(QString::fromUtf8("labelMinDist"));
        labelMinDist->setGeometry(QRect(670, 10, 111, 20));
        lineEdit_12 = new QLineEdit(centralwidget);
        lineEdit_12->setObjectName(QString::fromUtf8("lineEdit_12"));
        lineEdit_12->setGeometry(QRect(785, 10, 131, 22));
        spinBox_2 = new QSpinBox(centralwidget);
        spinBox_2->setObjectName(QString::fromUtf8("spinBox_2"));
        spinBox_2->setEnabled(true);
        spinBox_2->setGeometry(QRect(860, 10, 50, 22));
        spinBox_2->setFocusPolicy(Qt::NoFocus);
        spinBox_2->setContextMenuPolicy(Qt::NoContextMenu);
        spinBox_2->setFrame(true);
        spinBox_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        spinBox_2->setKeyboardTracking(false);
        spinBox_2->setMinimum(0);
        spinBox_2->setMaximum(12);
        labelDistConnect = new QLabel(centralwidget);
        labelDistConnect->setObjectName(QString::fromUtf8("labelDistConnect"));
        labelDistConnect->setGeometry(QRect(930, 10, 121, 16));
        lineEdit_13 = new QLineEdit(centralwidget);
        lineEdit_13->setObjectName(QString::fromUtf8("lineEdit_13"));
        lineEdit_13->setGeometry(QRect(1060, 10, 131, 22));
        spinBox_3 = new QSpinBox(centralwidget);
        spinBox_3->setObjectName(QString::fromUtf8("spinBox_3"));
        spinBox_3->setEnabled(true);
        spinBox_3->setGeometry(QRect(1135, 10, 50, 22));
        spinBox_3->setFocusPolicy(Qt::NoFocus);
        spinBox_3->setContextMenuPolicy(Qt::NoContextMenu);
        spinBox_3->setButtonSymbols(QAbstractSpinBox::NoButtons);
        spinBox_3->setKeyboardTracking(false);
        spinBox_3->setMinimum(0);
        spinBox_3->setMaximum(12);
        horMinDIst = new QSlider(centralwidget);
        horMinDIst->setObjectName(QString::fromUtf8("horMinDIst"));
        horMinDIst->setGeometry(QRect(785, 40, 125, 16));
        horMinDIst->setMinimum(0);
        horMinDIst->setMaximum(100);
        horMinDIst->setOrientation(Qt::Horizontal);
        horDistConnect = new QSlider(centralwidget);
        horDistConnect->setObjectName(QString::fromUtf8("horDistConnect"));
        horDistConnect->setGeometry(QRect(1060, 40, 125, 16));
        horDistConnect->setMinimum(0);
        horDistConnect->setMaximum(100);
        horDistConnect->setOrientation(Qt::Horizontal);
        infoGroupBox = new QGroupBox(centralwidget);
        infoGroupBox->setObjectName(QString::fromUtf8("infoGroupBox"));
        infoGroupBox->setGeometry(QRect(900, 70, 280, 200));
        verticalLayoutInfo = new QVBoxLayout(infoGroupBox);
        verticalLayoutInfo->setObjectName(QString::fromUtf8("verticalLayoutInfo"));
        labelMassInfo = new QLabel(infoGroupBox);
        labelMassInfo->setObjectName(QString::fromUtf8("labelMassInfo"));

        verticalLayoutInfo->addWidget(labelMassInfo);

        labelImpulseInfo = new QLabel(infoGroupBox);
        labelImpulseInfo->setObjectName(QString::fromUtf8("labelImpulseInfo"));

        verticalLayoutInfo->addWidget(labelImpulseInfo);

        labelMomentInfo = new QLabel(infoGroupBox);
        labelMomentInfo->setObjectName(QString::fromUtf8("labelMomentInfo"));

        verticalLayoutInfo->addWidget(labelMomentInfo);

        labelEnergyInfo = new QLabel(infoGroupBox);
        labelEnergyInfo->setObjectName(QString::fromUtf8("labelEnergyInfo"));

        verticalLayoutInfo->addWidget(labelEnergyInfo);

        labelTopStars = new QLabel(infoGroupBox);
        labelTopStars->setObjectName(QString::fromUtf8("labelTopStars"));

        verticalLayoutInfo->addWidget(labelTopStars);

        textEditTopStars = new QTextEdit(infoGroupBox);
        textEditTopStars->setObjectName(QString::fromUtf8("textEditTopStars"));
        textEditTopStars->setReadOnly(true);

        verticalLayoutInfo->addWidget(textEditTopStars);

        legendGroupBox = new QGroupBox(centralwidget);
        legendGroupBox->setObjectName(QString::fromUtf8("legendGroupBox"));
        legendGroupBox->setGeometry(QRect(900, 280, 280, 210));
        verticalLayoutLegend = new QVBoxLayout(legendGroupBox);
        verticalLayoutLegend->setObjectName(QString::fromUtf8("verticalLayoutLegend"));
        labelLegend1 = new QLabel(legendGroupBox);
        labelLegend1->setObjectName(QString::fromUtf8("labelLegend1"));

        verticalLayoutLegend->addWidget(labelLegend1);

        labelLegend2 = new QLabel(legendGroupBox);
        labelLegend2->setObjectName(QString::fromUtf8("labelLegend2"));

        verticalLayoutLegend->addWidget(labelLegend2);

        labelLegend3 = new QLabel(legendGroupBox);
        labelLegend3->setObjectName(QString::fromUtf8("labelLegend3"));

        verticalLayoutLegend->addWidget(labelLegend3);

        labelLegend4 = new QLabel(legendGroupBox);
        labelLegend4->setObjectName(QString::fromUtf8("labelLegend4"));

        verticalLayoutLegend->addWidget(labelLegend4);

        labelLegend5 = new QLabel(legendGroupBox);
        labelLegend5->setObjectName(QString::fromUtf8("labelLegend5"));

        verticalLayoutLegend->addWidget(labelLegend5);

        labelLegend6 = new QLabel(legendGroupBox);
        labelLegend6->setObjectName(QString::fromUtf8("labelLegend6"));

        verticalLayoutLegend->addWidget(labelLegend6);

        labelLegend7 = new QLabel(legendGroupBox);
        labelLegend7->setObjectName(QString::fromUtf8("labelLegend7"));

        verticalLayoutLegend->addWidget(labelLegend7);

        leftPanelGroupBox = new QGroupBox(centralwidget);
        leftPanelGroupBox->setObjectName(QString::fromUtf8("leftPanelGroupBox"));
        leftPanelGroupBox->setGeometry(QRect(10, 130, 280, 520));
        verticalLayoutLeftPanel = new QVBoxLayout(leftPanelGroupBox);
        verticalLayoutLeftPanel->setObjectName(QString::fromUtf8("verticalLayoutLeftPanel"));
        labelParam1 = new QLabel(leftPanelGroupBox);
        labelParam1->setObjectName(QString::fromUtf8("labelParam1"));

        verticalLayoutLeftPanel->addWidget(labelParam1);

        lineEditStarCount = new QLineEdit(leftPanelGroupBox);
        lineEditStarCount->setObjectName(QString::fromUtf8("lineEditStarCount"));

        verticalLayoutLeftPanel->addWidget(lineEditStarCount);

        labelParam2 = new QLabel(leftPanelGroupBox);
        labelParam2->setObjectName(QString::fromUtf8("labelParam2"));

        verticalLayoutLeftPanel->addWidget(labelParam2);

        lineEditSunMass = new QLineEdit(leftPanelGroupBox);
        lineEditSunMass->setObjectName(QString::fromUtf8("lineEditSunMass"));

        verticalLayoutLeftPanel->addWidget(lineEditSunMass);

        labelParam3 = new QLabel(leftPanelGroupBox);
        labelParam3->setObjectName(QString::fromUtf8("labelParam3"));

        verticalLayoutLeftPanel->addWidget(labelParam3);

        lineEditSunCoords = new QLineEdit(leftPanelGroupBox);
        lineEditSunCoords->setObjectName(QString::fromUtf8("lineEditSunCoords"));

        verticalLayoutLeftPanel->addWidget(lineEditSunCoords);

        labelParam4 = new QLabel(leftPanelGroupBox);
        labelParam4->setObjectName(QString::fromUtf8("labelParam4"));

        verticalLayoutLeftPanel->addWidget(labelParam4);

        lineEditTime = new QLineEdit(leftPanelGroupBox);
        lineEditTime->setObjectName(QString::fromUtf8("lineEditTime"));

        verticalLayoutLeftPanel->addWidget(lineEditTime);

        labelParam5 = new QLabel(leftPanelGroupBox);
        labelParam5->setObjectName(QString::fromUtf8("labelParam5"));

        verticalLayoutLeftPanel->addWidget(labelParam5);

        lineEditSteps = new QLineEdit(leftPanelGroupBox);
        lineEditSteps->setObjectName(QString::fromUtf8("lineEditSteps"));

        verticalLayoutLeftPanel->addWidget(lineEditSteps);

        labelParam6 = new QLabel(leftPanelGroupBox);
        labelParam6->setObjectName(QString::fromUtf8("labelParam6"));

        verticalLayoutLeftPanel->addWidget(labelParam6);

        lineEditTotalMass = new QLineEdit(leftPanelGroupBox);
        lineEditTotalMass->setObjectName(QString::fromUtf8("lineEditTotalMass"));

        verticalLayoutLeftPanel->addWidget(lineEditTotalMass);

        labelParam7 = new QLabel(leftPanelGroupBox);
        labelParam7->setObjectName(QString::fromUtf8("labelParam7"));

        verticalLayoutLeftPanel->addWidget(labelParam7);

        lineEditImpulse = new QLineEdit(leftPanelGroupBox);
        lineEditImpulse->setObjectName(QString::fromUtf8("lineEditImpulse"));

        verticalLayoutLeftPanel->addWidget(lineEditImpulse);

        labelParam8 = new QLabel(leftPanelGroupBox);
        labelParam8->setObjectName(QString::fromUtf8("labelParam8"));

        verticalLayoutLeftPanel->addWidget(labelParam8);

        lineEditMoment = new QLineEdit(leftPanelGroupBox);
        lineEditMoment->setObjectName(QString::fromUtf8("lineEditMoment"));

        verticalLayoutLeftPanel->addWidget(lineEditMoment);

        labelParam9 = new QLabel(leftPanelGroupBox);
        labelParam9->setObjectName(QString::fromUtf8("labelParam9"));

        verticalLayoutLeftPanel->addWidget(labelParam9);

        lineEditPotEnergy = new QLineEdit(leftPanelGroupBox);
        lineEditPotEnergy->setObjectName(QString::fromUtf8("lineEditPotEnergy"));

        verticalLayoutLeftPanel->addWidget(lineEditPotEnergy);

        labelParam10 = new QLabel(leftPanelGroupBox);
        labelParam10->setObjectName(QString::fromUtf8("labelParam10"));

        verticalLayoutLeftPanel->addWidget(labelParam10);

        lineEditKinEnergy = new QLineEdit(leftPanelGroupBox);
        lineEditKinEnergy->setObjectName(QString::fromUtf8("lineEditKinEnergy"));

        verticalLayoutLeftPanel->addWidget(lineEditKinEnergy);

        labelParam11 = new QLabel(leftPanelGroupBox);
        labelParam11->setObjectName(QString::fromUtf8("labelParam11"));

        verticalLayoutLeftPanel->addWidget(labelParam11);

        lineEditTotalEnergy = new QLineEdit(leftPanelGroupBox);
        lineEditTotalEnergy->setObjectName(QString::fromUtf8("lineEditTotalEnergy"));

        verticalLayoutLeftPanel->addWidget(lineEditTotalEnergy);

        layoutWidget = new QWidget(centralwidget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(268, 10, 391, 27));
        horizontalLayout_3 = new QHBoxLayout(layoutWidget);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        labelStarsCount = new QLabel(layoutWidget);
        labelStarsCount->setObjectName(QString::fromUtf8("labelStarsCount"));

        horizontalLayout->addWidget(labelStarsCount);

        spinStarsCount = new QSpinBox(layoutWidget);
        spinStarsCount->setObjectName(QString::fromUtf8("spinStarsCount"));
        spinStarsCount->setMinimum(0);
        spinStarsCount->setMaximum(50000);
        spinStarsCount->setSingleStep(1000);
        spinStarsCount->setStepType(QAbstractSpinBox::DefaultStepType);

        horizontalLayout->addWidget(spinStarsCount);


        horizontalLayout_3->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        labelBorder = new QLabel(layoutWidget);
        labelBorder->setObjectName(QString::fromUtf8("labelBorder"));

        horizontalLayout_2->addWidget(labelBorder);

        spinBorder = new QSpinBox(layoutWidget);
        spinBorder->setObjectName(QString::fromUtf8("spinBorder"));
        spinBorder->setMinimum(0);
        spinBorder->setMaximum(100);

        horizontalLayout_2->addWidget(spinBorder);


        horizontalLayout_3->addLayout(horizontalLayout_2);

        MainWindow->setCentralWidget(centralwidget);
        spinBox_3->raise();
        spinBox_2->raise();
        pushButtonStart->raise();
        pushButtonReStart->raise();
        pushButtonSave->raise();
        pushButtonLoad->raise();
        spinBox->raise();
        labelMinDist->raise();
        lineEdit_12->raise();
        labelDistConnect->raise();
        lineEdit_13->raise();
        horMinDIst->raise();
        horDistConnect->raise();
        infoGroupBox->raise();
        legendGroupBox->raise();
        leftPanelGroupBox->raise();
        layoutWidget->raise();
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1200, 19));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\223\320\265\320\275\320\265\321\200\320\260\321\202\320\276\321\200 \320\223\320\260\320\273\320\260\320\272\321\202\320\270\320\272", nullptr));
        actionNEW->setText(QCoreApplication::translate("MainWindow", "\320\235\320\236\320\222\320\253\320\231", nullptr));
#if QT_CONFIG(tooltip)
        actionNEW->setToolTip(QCoreApplication::translate("MainWindow", "<html><head/><body><p>\320\235\320\276\320\262\320\260\321\217 \320\263\320\260\320\273\320\260\320\272\321\202\320\270\320\272\320\260</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButtonStart->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\200\321\202", nullptr));
        pushButtonReStart->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\320\267\320\260\320\277\321\203\321\201\320\272", nullptr));
        pushButtonSave->setText(QCoreApplication::translate("MainWindow", "save", nullptr));
        pushButtonLoad->setText(QCoreApplication::translate("MainWindow", "load", nullptr));
        labelMinDist->setText(QCoreApplication::translate("MainWindow", "\320\234\320\270\320\275. \321\200\320\260\321\201\321\201\321\202\320\276\321\217\320\275\320\270\320\265:", nullptr));
        labelDistConnect->setText(QCoreApplication::translate("MainWindow", "\320\224\320\270\321\201\321\202. \321\201\320\276\320\265\320\264\320\270\320\275\320\265\320\275\320\270\321\217:", nullptr));
        infoGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\230\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217 \320\276 \321\201\320\270\321\201\321\202\320\265\320\274\320\265", nullptr));
        labelMassInfo->setText(QCoreApplication::translate("MainWindow", "\320\234\320\260\321\201\321\201\320\260 \321\201\320\270\321\201\321\202\320\265\320\274\321\213: 0", nullptr));
        labelImpulseInfo->setText(QCoreApplication::translate("MainWindow", "\320\230\320\274\320\277\321\203\320\273\321\214\321\201: 0", nullptr));
        labelMomentInfo->setText(QCoreApplication::translate("MainWindow", "\320\234\320\276\320\274\320\265\320\275\321\202 \320\270\320\274\320\277\321\203\320\273\321\214\321\201\320\260: 0", nullptr));
        labelEnergyInfo->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\211\320\260\321\217 \321\215\320\275\320\265\321\200\320\263\320\270\321\217: 0", nullptr));
        labelTopStars->setText(QCoreApplication::translate("MainWindow", "\320\242\320\276\320\277-3 \320\267\320\262\320\265\320\267\320\264\321\213:", nullptr));
        legendGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\233\320\265\320\263\320\265\320\275\320\264\320\260 (\321\206\320\262\320\265\321\202 \320\277\320\276 \320\274\320\260\321\201\321\201\320\265)", nullptr));
        labelLegend1->setText(QString());
        labelLegend2->setText(QString());
        labelLegend3->setText(QString());
        labelLegend4->setText(QString());
        labelLegend5->setText(QString());
        labelLegend6->setText(QString());
        labelLegend7->setText(QString());
        leftPanelGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213 \321\201\320\270\321\201\321\202\320\265\320\274\321\213", nullptr));
        labelParam1->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\273-\320\262\320\276 \320\267\320\262\320\265\320\267\320\264", nullptr));
        labelParam2->setText(QCoreApplication::translate("MainWindow", "\320\234\320\260\321\201\321\201\320\260 \320\241\320\276\320\273\320\275\321\206\320\260", nullptr));
        labelParam3->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\276\321\200\320\264\320\270\320\275\320\260\321\202\321\213 \320\241\320\276\320\273\320\275\321\206\320\260", nullptr));
        labelParam4->setText(QCoreApplication::translate("MainWindow", "\320\222\321\200\320\265\320\274\321\217", nullptr));
        labelParam5->setText(QCoreApplication::translate("MainWindow", "\320\250\320\260\320\263\320\270 \320\262\321\213\321\207\320\270\321\201\320\273\320\265\320\275\320\270\321\217", nullptr));
        labelParam6->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\211\320\260\321\217 \320\274\320\260\321\201\321\201\320\260", nullptr));
        labelParam7->setText(QCoreApplication::translate("MainWindow", "\320\230\320\274\320\277\321\203\320\273\321\214\321\201 (Px, Py, |P|)", nullptr));
        labelParam8->setText(QCoreApplication::translate("MainWindow", "\320\234\320\276\320\274\320\265\320\275\321\202 \320\270\320\274\320\277\321\203\320\273\321\214\321\201\320\260 (Lz)", nullptr));
        labelParam9->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\321\202\320\265\320\275\321\206\320\270\320\260\320\273\321\214\320\275\320\260\321\217 \321\215\320\275\320\265\321\200\320\263\320\270\321\217", nullptr));
        labelParam10->setText(QCoreApplication::translate("MainWindow", "\320\232\320\270\320\275\320\265\321\202\320\270\321\207\320\265\321\201\320\272\320\260\321\217 \321\215\320\275\320\265\321\200\320\263\320\270\321\217", nullptr));
        labelParam11->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\211\320\260\321\217 \321\215\320\275\320\265\321\200\320\263\320\270\321\217", nullptr));
        labelStarsCount->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\273-\320\262\320\276 \320\267\320\262\320\265\320\267\320\264:", nullptr));
        labelBorder->setText(QCoreApplication::translate("MainWindow", "\320\242\321\217\320\266\320\265\320\273\321\213\321\205 \320\267\320\262\320\265\320\267\320\264:", nullptr));
        spinBorder->setSuffix(QCoreApplication::translate("MainWindow", "%", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
