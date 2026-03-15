/********************************************************************************
** Form generated from reading UI file 'FiveImageDisplay.ui'
**
** Created by: Qt User Interface Compiler version 6.6.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FIVEIMAGEDISPLAY_H
#define UI_FIVEIMAGEDISPLAY_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FiveImageDisplay
{
public:
    QVBoxLayout *verticalLayout_6;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout;
    QLabel *label0;
    QWidget *widget0;
    QVBoxLayout *verticalLayout_2;
    QLabel *label45;
    QWidget *widget45;
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout_3;
    QLabel *label135;
    QWidget *widget135;
    QVBoxLayout *verticalLayout_4;
    QLabel *label90;
    QWidget *widget90;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label2X2;
    QWidget *widget2X2;
    QHBoxLayout *horizontalLayout_4;

    void setupUi(QWidget *FiveImageDisplay)
    {
        if (FiveImageDisplay->objectName().isEmpty())
            FiveImageDisplay->setObjectName("FiveImageDisplay");
        FiveImageDisplay->resize(978, 875);
        FiveImageDisplay->setStyleSheet(QString::fromUtf8("background-color: rgb(33, 37, 43);"));
        verticalLayout_6 = new QVBoxLayout(FiveImageDisplay);
        verticalLayout_6->setObjectName("verticalLayout_6");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(6, 0, 6, 0);
        label0 = new QLabel(FiveImageDisplay);
        label0->setObjectName("label0");
        label0->setMaximumSize(QSize(300, 25));

        verticalLayout->addWidget(label0);

        widget0 = new QWidget(FiveImageDisplay);
        widget0->setObjectName("widget0");
        widget0->setMouseTracking(true);
        widget0->setStyleSheet(QString::fromUtf8("background-color: rgb(24, 23, 23);"));

        verticalLayout->addWidget(widget0);


        horizontalLayout->addLayout(verticalLayout);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(6, 0, 6, 0);
        label45 = new QLabel(FiveImageDisplay);
        label45->setObjectName("label45");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label45->sizePolicy().hasHeightForWidth());
        label45->setSizePolicy(sizePolicy);
        label45->setMaximumSize(QSize(300, 25));

        verticalLayout_2->addWidget(label45);

        widget45 = new QWidget(FiveImageDisplay);
        widget45->setObjectName("widget45");
        widget45->setMouseTracking(true);
        widget45->setStyleSheet(QString::fromUtf8("background-color: rgb(24, 23, 23);"));

        verticalLayout_2->addWidget(widget45);


        horizontalLayout->addLayout(verticalLayout_2);


        verticalLayout_6->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(6, 0, 6, 0);
        label135 = new QLabel(FiveImageDisplay);
        label135->setObjectName("label135");
        label135->setMaximumSize(QSize(300, 25));

        verticalLayout_3->addWidget(label135);

        widget135 = new QWidget(FiveImageDisplay);
        widget135->setObjectName("widget135");
        widget135->setMouseTracking(true);
        widget135->setStyleSheet(QString::fromUtf8("background-color: rgb(24, 23, 23);"));

        verticalLayout_3->addWidget(widget135);


        horizontalLayout_2->addLayout(verticalLayout_3);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(6, 0, 6, 0);
        label90 = new QLabel(FiveImageDisplay);
        label90->setObjectName("label90");
        label90->setMaximumSize(QSize(300, 25));

        verticalLayout_4->addWidget(label90);

        widget90 = new QWidget(FiveImageDisplay);
        widget90->setObjectName("widget90");
        sizePolicy.setHeightForWidth(widget90->sizePolicy().hasHeightForWidth());
        widget90->setSizePolicy(sizePolicy);
        widget90->setMouseTracking(true);
        widget90->setStyleSheet(QString::fromUtf8("background-color: rgb(24, 23, 23);"));

        verticalLayout_4->addWidget(widget90);


        horizontalLayout_2->addLayout(verticalLayout_4);


        verticalLayout_6->addLayout(horizontalLayout_2);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label2X2 = new QLabel(FiveImageDisplay);
        label2X2->setObjectName("label2X2");
        label2X2->setMaximumSize(QSize(300, 25));
        label2X2->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(label2X2);


        verticalLayout_5->addLayout(horizontalLayout_3);

        widget2X2 = new QWidget(FiveImageDisplay);
        widget2X2->setObjectName("widget2X2");
        sizePolicy.setHeightForWidth(widget2X2->sizePolicy().hasHeightForWidth());
        widget2X2->setSizePolicy(sizePolicy);
        widget2X2->setMouseTracking(true);
        widget2X2->setStyleSheet(QString::fromUtf8("background-color: rgb(24, 23, 23);"));

        verticalLayout_5->addWidget(widget2X2);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        horizontalLayout_4->setContentsMargins(0, -1, -1, -1);

        verticalLayout_5->addLayout(horizontalLayout_4);

        verticalLayout_5->setStretch(1, 3);

        verticalLayout_6->addLayout(verticalLayout_5);

        verticalLayout_6->setStretch(0, 1);
        verticalLayout_6->setStretch(1, 1);
        verticalLayout_6->setStretch(2, 1);

        retranslateUi(FiveImageDisplay);

        QMetaObject::connectSlotsByName(FiveImageDisplay);
    } // setupUi

    void retranslateUi(QWidget *FiveImageDisplay)
    {
        FiveImageDisplay->setWindowTitle(QCoreApplication::translate("FiveImageDisplay", "\345\233\233\350\247\222\345\272\246\345\233\276", nullptr));
        label0->setText(QCoreApplication::translate("FiveImageDisplay", "<html><head/><body><p><span style=\" font-size:16pt; font-weight:600; color:#ffffff;\">Image_0_Degree</span></p></body></html>", nullptr));
        label45->setText(QCoreApplication::translate("FiveImageDisplay", "<html><head/><body><p><span style=\" font-size:16pt; font-weight:600; color:#ffffff;\">Image_45_Degree</span></p></body></html>", nullptr));
        label135->setText(QCoreApplication::translate("FiveImageDisplay", "<html><head/><body><p><span style=\" font-size:16pt; font-weight:600; color:#ffffff;\">Image_135_Degree</span></p></body></html>", nullptr));
        label90->setText(QCoreApplication::translate("FiveImageDisplay", "<html><head/><body><p><span style=\" font-size:16pt; font-weight:600; color:#ffffff;\">Image_90_Degree</span></p></body></html>", nullptr));
        label2X2->setText(QCoreApplication::translate("FiveImageDisplay", "<html><head/><body><p><span style=\" font-size:16pt; font-weight:600;\">Image_2X2_Degree</span></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FiveImageDisplay: public Ui_FiveImageDisplay {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FIVEIMAGEDISPLAY_H
