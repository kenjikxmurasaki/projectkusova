/********************************************************************************
** Form generated from reading UI file 'window2history.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WINDOW2HISTORY_H
#define UI_WINDOW2HISTORY_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_window2History
{
public:
    QWidget *centralwidget;
    QPushButton *btnBack;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *window2History)
    {
        if (window2History->objectName().isEmpty())
            window2History->setObjectName("window2History");
        window2History->resize(800, 600);
        centralwidget = new QWidget(window2History);
        centralwidget->setObjectName("centralwidget");
        btnBack = new QPushButton(centralwidget);
        btnBack->setObjectName("btnBack");
        btnBack->setGeometry(QRect(60, 400, 90, 29));
        window2History->setCentralWidget(centralwidget);
        menubar = new QMenuBar(window2History);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        window2History->setMenuBar(menubar);
        statusbar = new QStatusBar(window2History);
        statusbar->setObjectName("statusbar");
        window2History->setStatusBar(statusbar);

        retranslateUi(window2History);

        QMetaObject::connectSlotsByName(window2History);
    } // setupUi

    void retranslateUi(QMainWindow *window2History)
    {
        window2History->setWindowTitle(QCoreApplication::translate("window2History", "MainWindow", nullptr));
        btnBack->setText(QCoreApplication::translate("window2History", "PushButton", nullptr));
    } // retranslateUi

};

namespace Ui {
    class window2History: public Ui_window2History {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WINDOW2HISTORY_H
