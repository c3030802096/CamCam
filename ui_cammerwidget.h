/********************************************************************************
** Form generated from reading UI file 'cammerwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.6.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CAMMERWIDGET_H
#define UI_CAMMERWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CammerWidget
{
public:

    void setupUi(QWidget *CammerWidget)
    {
        if (CammerWidget->objectName().isEmpty())
            CammerWidget->setObjectName("CammerWidget");
        CammerWidget->resize(400, 300);

        retranslateUi(CammerWidget);

        QMetaObject::connectSlotsByName(CammerWidget);
    } // setupUi

    void retranslateUi(QWidget *CammerWidget)
    {
        CammerWidget->setWindowTitle(QCoreApplication::translate("CammerWidget", "CammerWidget", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CammerWidget: public Ui_CammerWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CAMMERWIDGET_H
