/********************************************************************************
** Form generated from reading UI file 'detectionwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.6.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DETECTIONWIDGET_H
#define UI_DETECTIONWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <opencvwidget.h>

QT_BEGIN_NAMESPACE

class Ui_DetectionWidget
{
public:
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout;
    OpenCVWidget *widget;
    QHBoxLayout *horizontalLayout;
    QPushButton *SaveBtn;
    QSpacerItem *horizontalSpacer;
    QVBoxLayout *verticalLayout_2;
    QLabel *label;
    QTextBrowser *textBrowser;

    void setupUi(QWidget *DetectionWidget)
    {
        if (DetectionWidget->objectName().isEmpty())
            DetectionWidget->setObjectName("DetectionWidget");
        DetectionWidget->resize(515, 362);
        horizontalLayout_2 = new QHBoxLayout(DetectionWidget);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        widget = new OpenCVWidget(DetectionWidget);
        widget->setObjectName("widget");

        verticalLayout->addWidget(widget);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        SaveBtn = new QPushButton(DetectionWidget);
        SaveBtn->setObjectName("SaveBtn");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(SaveBtn->sizePolicy().hasHeightForWidth());
        SaveBtn->setSizePolicy(sizePolicy);
        QFont font;
        font.setPointSize(14);
        SaveBtn->setFont(font);
        SaveBtn->setStyleSheet(QString::fromUtf8("background-color: rgb(72, 72, 72);"));

        horizontalLayout->addWidget(SaveBtn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout);

        verticalLayout->setStretch(0, 10);
        verticalLayout->setStretch(1, 1);

        horizontalLayout_2->addLayout(verticalLayout);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        label = new QLabel(DetectionWidget);
        label->setObjectName("label");
        label->setMaximumSize(QSize(10000, 10000));
        QFont font1;
        font1.setPointSize(18);
        font1.setBold(true);
        label->setFont(font1);
        label->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(label);

        textBrowser = new QTextBrowser(DetectionWidget);
        textBrowser->setObjectName("textBrowser");

        verticalLayout_2->addWidget(textBrowser);

        verticalLayout_2->setStretch(0, 1);
        verticalLayout_2->setStretch(1, 8);

        horizontalLayout_2->addLayout(verticalLayout_2);

        horizontalLayout_2->setStretch(0, 2);
        horizontalLayout_2->setStretch(1, 1);

        retranslateUi(DetectionWidget);

        QMetaObject::connectSlotsByName(DetectionWidget);
    } // setupUi

    void retranslateUi(QWidget *DetectionWidget)
    {
        DetectionWidget->setWindowTitle(QCoreApplication::translate("DetectionWidget", "Form", nullptr));
        SaveBtn->setText(QCoreApplication::translate("DetectionWidget", "\344\277\235\345\255\230", nullptr));
        label->setText(QCoreApplication::translate("DetectionWidget", "\350\255\246\345\221\212", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DetectionWidget: public Ui_DetectionWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DETECTIONWIDGET_H
