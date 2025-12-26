/********************************************************************************
** Form generated from reading UI file 'window3ap.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WINDOW3AP_H
#define UI_WINDOW3AP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_window3AP
{
public:
    QWidget *centralwidget;
    QPushButton *btnBack;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *window3AP)
    {
        if (window3AP->objectName().isEmpty())
            window3AP->setObjectName("window3AP");
        window3AP->resize(800, 600);
        centralwidget = new QWidget(window3AP);
        centralwidget->setObjectName("centralwidget");
        btnBack = new QPushButton(centralwidget);
        btnBack->setObjectName("btnBack");
        btnBack->setGeometry(QRect(120, 320, 90, 29));
        window3AP->setCentralWidget(centralwidget);
        menubar = new QMenuBar(window3AP);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        window3AP->setMenuBar(menubar);
        statusbar = new QStatusBar(window3AP);
        statusbar->setObjectName("statusbar");
        window3AP->setStatusBar(statusbar);

        retranslateUi(window3AP);

        QMetaObject::connectSlotsByName(window3AP);
    } // setupUi

    void retranslateUi(QMainWindow *window3AP)
    {
        window3AP->setWindowTitle(QCoreApplication::translate("window3AP", "MainWindow", nullptr));
        btnBack->setText(QCoreApplication::translate("window3AP", "PushButton", nullptr));
    } // retranslateUi

};

namespace Ui {
    class window3AP: public Ui_window3AP {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WINDOW3AP_H
