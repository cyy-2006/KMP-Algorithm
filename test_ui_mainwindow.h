/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef TEST_UI_MAINWINDOW_H
#define TEST_UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *inputLayout;
    QLabel *textLabel;
    QLineEdit *textInput;
    QLabel *patternLabel;
    QLineEdit *patternInput;
    QPushButton *buildNextButton;
    QPushButton *startButton;
    QPushButton *nextStepButton;
    QPushButton *resetButton;
    QHBoxLayout *mainLayout;
    QGroupBox *visualizationGroup;
    QVBoxLayout *visualizationLayout;
    QLabel *textDisplayLabel;
    QTextEdit *textDisplay;
    QLabel *patternDisplayLabel;
    QTextEdit *patternDisplay;
    QLabel *statusLabel;
    QGroupBox *nextArrayGroup;
    QVBoxLayout *nextArrayLayout;
    QTableWidget *nextArrayTable;
    QGroupBox *codeGroup;
    QVBoxLayout *codeLayout;
    QTextEdit *codeDisplay;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1200, 800);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        inputLayout = new QHBoxLayout();
        inputLayout->setObjectName("inputLayout");
        textLabel = new QLabel(centralwidget);
        textLabel->setObjectName("textLabel");

        inputLayout->addWidget(textLabel);

        textInput = new QLineEdit(centralwidget);
        textInput->setObjectName("textInput");

        inputLayout->addWidget(textInput);

        patternLabel = new QLabel(centralwidget);
        patternLabel->setObjectName("patternLabel");

        inputLayout->addWidget(patternLabel);

        patternInput = new QLineEdit(centralwidget);
        patternInput->setObjectName("patternInput");

        inputLayout->addWidget(patternInput);

        buildNextButton = new QPushButton(centralwidget);
        buildNextButton->setObjectName("buildNextButton");

        inputLayout->addWidget(buildNextButton);

        startButton = new QPushButton(centralwidget);
        startButton->setObjectName("startButton");

        inputLayout->addWidget(startButton);

        nextStepButton = new QPushButton(centralwidget);
        nextStepButton->setObjectName("nextStepButton");
        nextStepButton->setEnabled(false);

        inputLayout->addWidget(nextStepButton);

        resetButton = new QPushButton(centralwidget);
        resetButton->setObjectName("resetButton");

        inputLayout->addWidget(resetButton);


        verticalLayout->addLayout(inputLayout);

        mainLayout = new QHBoxLayout();
        mainLayout->setObjectName("mainLayout");
        visualizationGroup = new QGroupBox(centralwidget);
        visualizationGroup->setObjectName("visualizationGroup");
        visualizationLayout = new QVBoxLayout(visualizationGroup);
        visualizationLayout->setObjectName("visualizationLayout");
        textDisplayLabel = new QLabel(visualizationGroup);
        textDisplayLabel->setObjectName("textDisplayLabel");

        visualizationLayout->addWidget(textDisplayLabel);

        textDisplay = new QTextEdit(visualizationGroup);
        textDisplay->setObjectName("textDisplay");
        textDisplay->setReadOnly(true);
        textDisplay->setMaximumHeight(100);

        visualizationLayout->addWidget(textDisplay);

        patternDisplayLabel = new QLabel(visualizationGroup);
        patternDisplayLabel->setObjectName("patternDisplayLabel");

        visualizationLayout->addWidget(patternDisplayLabel);

        patternDisplay = new QTextEdit(visualizationGroup);
        patternDisplay->setObjectName("patternDisplay");
        patternDisplay->setReadOnly(true);
        patternDisplay->setMaximumHeight(100);

        visualizationLayout->addWidget(patternDisplay);

        statusLabel = new QLabel(visualizationGroup);
        statusLabel->setObjectName("statusLabel");

        visualizationLayout->addWidget(statusLabel);


        mainLayout->addWidget(visualizationGroup);

        nextArrayGroup = new QGroupBox(centralwidget);
        nextArrayGroup->setObjectName("nextArrayGroup");
        nextArrayLayout = new QVBoxLayout(nextArrayGroup);
        nextArrayLayout->setObjectName("nextArrayLayout");
        nextArrayTable = new QTableWidget(nextArrayGroup);
        if (nextArrayTable->columnCount() < 2)
            nextArrayTable->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        nextArrayTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        nextArrayTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        nextArrayTable->setObjectName("nextArrayTable");
        nextArrayTable->setMaximumSize(QSize(300, 16777215));

        nextArrayLayout->addWidget(nextArrayTable);


        mainLayout->addWidget(nextArrayGroup);


        verticalLayout->addLayout(mainLayout);

        codeGroup = new QGroupBox(centralwidget);
        codeGroup->setObjectName("codeGroup");
        codeLayout = new QVBoxLayout(codeGroup);
        codeLayout->setObjectName("codeLayout");
        codeDisplay = new QTextEdit(codeGroup);
        codeDisplay->setObjectName("codeDisplay");
        codeDisplay->setReadOnly(true);
        QFont font;
        font.setFamilies({QString::fromUtf8("Consolas")});
        font.setPointSize(10);
        codeDisplay->setFont(font);

        codeLayout->addWidget(codeDisplay);


        verticalLayout->addWidget(codeGroup);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1200, 18));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "KMP\347\256\227\346\263\225\345\217\257\350\247\206\345\214\226", nullptr));
        textLabel->setText(QCoreApplication::translate("MainWindow", "\346\226\207\346\234\254\344\270\262:", nullptr));
        textInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\257\267\350\276\223\345\205\245\346\226\207\346\234\254\344\270\262", nullptr));
        patternLabel->setText(QCoreApplication::translate("MainWindow", "\346\250\241\345\274\217\344\270\262:", nullptr));
        patternInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\257\267\350\276\223\345\205\245\346\250\241\345\274\217\344\270\262", nullptr));
        buildNextButton->setText(QCoreApplication::translate("MainWindow", "\346\236\204\345\273\272NEXT\346\225\260\347\273\204", nullptr));
        startButton->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213", nullptr));
        nextStepButton->setText(QCoreApplication::translate("MainWindow", "\344\270\213\344\270\200\346\255\245", nullptr));
        resetButton->setText(QCoreApplication::translate("MainWindow", "\351\207\215\347\275\256", nullptr));
        visualizationGroup->setTitle(QCoreApplication::translate("MainWindow", "\345\217\257\350\247\206\345\214\226\345\214\272\345\237\237", nullptr));
        textDisplayLabel->setText(QCoreApplication::translate("MainWindow", "\346\226\207\346\234\254\344\270\262:", nullptr));
        patternDisplayLabel->setText(QCoreApplication::translate("MainWindow", "\346\250\241\345\274\217\344\270\262:", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "\347\212\266\346\200\201: \347\255\211\345\276\205\345\274\200\345\247\213", nullptr));
        nextArrayGroup->setTitle(QCoreApplication::translate("MainWindow", "NEXT\346\225\260\347\273\204", nullptr));
        QTableWidgetItem *___qtablewidgetitem = nextArrayTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "\347\264\242\345\274\225", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = nextArrayTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "\345\200\274", nullptr));
        codeGroup->setTitle(QCoreApplication::translate("MainWindow", "KMP\347\256\227\346\263\225\344\273\243\347\240\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // TEST_UI_MAINWINDOW_H
