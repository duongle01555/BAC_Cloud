/********************************************************************************
** Form generated from reading UI file 'dialog.ui'
**
** Created: Thu Sep 19 11:50:41 2013
**      by: Qt User Interface Compiler version 4.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DIALOG_H
#define UI_DIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QDialog>
#include <QtGui/QGridLayout>
#include <QtGui/QHeaderView>
#include <QtGui/QLCDNumber>
#include <QtGui/QLabel>
#include <QtGui/QSpacerItem>
#include <QtGui/QStackedWidget>
#include <QtGui/QWidget>
#include "qcustomplot.h"
#include "qled.h"

QT_BEGIN_NAMESPACE

class Ui_Dialog
{
public:
    QGridLayout *gridLayout_3;
    QStackedWidget *stackedWidget;
    QWidget *stackedWidgetPage1;
    QGridLayout *gridLayout;
    QLabel *video_label;
    QWidget *stackedWidgetPage2;
    QGridLayout *gridLayout_7;
    QLabel *blow_label;
    QWidget *stackedWidgetPage3;
    QGridLayout *gridLayout_2;
    QCustomPlot *clear_chart;
    QLCDNumber *lcdNumber;
    QCustomPlot *bac_chart;
    QWidget *stackedWidgetPage4;
    QGridLayout *gridLayout_6;
    QGridLayout *gridLayout_5;
    QLed *bac_led;
    QSpacerItem *verticalSpacer_5;
    QSpacerItem *verticalSpacer_6;
    QSpacerItem *horizontalSpacer_3;
    QLabel *bac_msg;
    QLabel *bac_rdg;
    QSpacerItem *horizontalSpacer_4;
    QLabel *led_label;
    QLabel *label;
    QLabel *bac_image;

    void setupUi(QDialog *Dialog)
    {
        if (Dialog->objectName().isEmpty())
            Dialog->setObjectName(QString::fromUtf8("Dialog"));
        Dialog->resize(1898, 639);
        gridLayout_3 = new QGridLayout(Dialog);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        stackedWidget = new QStackedWidget(Dialog);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(1);
        sizePolicy.setVerticalStretch(3);
        sizePolicy.setHeightForWidth(stackedWidget->sizePolicy().hasHeightForWidth());
        stackedWidget->setSizePolicy(sizePolicy);
        stackedWidget->setStyleSheet(QString::fromUtf8(""));
        stackedWidgetPage1 = new QWidget();
        stackedWidgetPage1->setObjectName(QString::fromUtf8("stackedWidgetPage1"));
        gridLayout = new QGridLayout(stackedWidgetPage1);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        video_label = new QLabel(stackedWidgetPage1);
        video_label->setObjectName(QString::fromUtf8("video_label"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(video_label->sizePolicy().hasHeightForWidth());
        video_label->setSizePolicy(sizePolicy1);
        video_label->setStyleSheet(QString::fromUtf8("@import \"/root/QT/1st/richtext.css\";"));

        gridLayout->addWidget(video_label, 0, 0, 1, 1);

        stackedWidget->addWidget(stackedWidgetPage1);
        stackedWidgetPage2 = new QWidget();
        stackedWidgetPage2->setObjectName(QString::fromUtf8("stackedWidgetPage2"));
        gridLayout_7 = new QGridLayout(stackedWidgetPage2);
        gridLayout_7->setSpacing(6);
        gridLayout_7->setContentsMargins(11, 11, 11, 11);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        blow_label = new QLabel(stackedWidgetPage2);
        blow_label->setObjectName(QString::fromUtf8("blow_label"));

        gridLayout_7->addWidget(blow_label, 0, 0, 1, 1);

        stackedWidget->addWidget(stackedWidgetPage2);
        stackedWidgetPage3 = new QWidget();
        stackedWidgetPage3->setObjectName(QString::fromUtf8("stackedWidgetPage3"));
        gridLayout_2 = new QGridLayout(stackedWidgetPage3);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        clear_chart = new QCustomPlot(stackedWidgetPage3);
        clear_chart->setObjectName(QString::fromUtf8("clear_chart"));
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy2.setHorizontalStretch(2);
        sizePolicy2.setVerticalStretch(3);
        sizePolicy2.setHeightForWidth(clear_chart->sizePolicy().hasHeightForWidth());
        clear_chart->setSizePolicy(sizePolicy2);
        clear_chart->setStyleSheet(QString::fromUtf8(""));

        gridLayout_2->addWidget(clear_chart, 1, 1, 1, 1);

        lcdNumber = new QLCDNumber(stackedWidgetPage3);
        lcdNumber->setObjectName(QString::fromUtf8("lcdNumber"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(1);
        sizePolicy3.setHeightForWidth(lcdNumber->sizePolicy().hasHeightForWidth());
        lcdNumber->setSizePolicy(sizePolicy3);
        lcdNumber->setSizeIncrement(QSize(0, 0));
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        font.setWeight(75);
        lcdNumber->setFont(font);
        lcdNumber->setAutoFillBackground(false);
        lcdNumber->setStyleSheet(QString::fromUtf8(""));
        lcdNumber->setInputMethodHints(Qt::ImhNone);
        lcdNumber->setFrameShape(QFrame::Box);
        lcdNumber->setFrameShadow(QFrame::Sunken);
        lcdNumber->setLineWidth(0);
        lcdNumber->setMidLineWidth(0);
        lcdNumber->setSmallDecimalPoint(true);
        lcdNumber->setNumDigits(5);
        lcdNumber->setDigitCount(5);
        lcdNumber->setMode(QLCDNumber::Dec);
        lcdNumber->setSegmentStyle(QLCDNumber::Filled);
        lcdNumber->setProperty("value", QVariant(0));
        lcdNumber->setProperty("intValue", QVariant(0));

        gridLayout_2->addWidget(lcdNumber, 0, 0, 1, 2);

        bac_chart = new QCustomPlot(stackedWidgetPage3);
        bac_chart->setObjectName(QString::fromUtf8("bac_chart"));
        sizePolicy.setHeightForWidth(bac_chart->sizePolicy().hasHeightForWidth());
        bac_chart->setSizePolicy(sizePolicy);
        bac_chart->setStyleSheet(QString::fromUtf8(""));

        gridLayout_2->addWidget(bac_chart, 1, 0, 1, 1);

        stackedWidget->addWidget(stackedWidgetPage3);
        stackedWidgetPage4 = new QWidget();
        stackedWidgetPage4->setObjectName(QString::fromUtf8("stackedWidgetPage4"));
        gridLayout_6 = new QGridLayout(stackedWidgetPage4);
        gridLayout_6->setSpacing(6);
        gridLayout_6->setContentsMargins(11, 11, 11, 11);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        gridLayout_5 = new QGridLayout();
        gridLayout_5->setSpacing(6);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        bac_led = new QLed(stackedWidgetPage4);
        bac_led->setObjectName(QString::fromUtf8("bac_led"));
        QSizePolicy sizePolicy4(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(bac_led->sizePolicy().hasHeightForWidth());
        bac_led->setSizePolicy(sizePolicy4);
        bac_led->setValue(true);
        bac_led->setShape(QLed::Rounded);

        gridLayout_5->addWidget(bac_led, 1, 1, 3, 1);

        verticalSpacer_5 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout_5->addItem(verticalSpacer_5, 4, 0, 1, 1);

        verticalSpacer_6 = new QSpacerItem(20, 40, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_5->addItem(verticalSpacer_6, 7, 6, 2, 1);

        horizontalSpacer_3 = new QSpacerItem(20, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_3, 7, 0, 1, 1);

        bac_msg = new QLabel(stackedWidgetPage4);
        bac_msg->setObjectName(QString::fromUtf8("bac_msg"));
        QSizePolicy sizePolicy5(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy5.setHorizontalStretch(1);
        sizePolicy5.setVerticalStretch(1);
        sizePolicy5.setHeightForWidth(bac_msg->sizePolicy().hasHeightForWidth());
        bac_msg->setSizePolicy(sizePolicy5);
        QFont font1;
        font1.setPointSize(28);
        font1.setBold(true);
        font1.setWeight(75);
        bac_msg->setFont(font1);
        bac_msg->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);

        gridLayout_5->addWidget(bac_msg, 2, 3, 2, 4);

        bac_rdg = new QLabel(stackedWidgetPage4);
        bac_rdg->setObjectName(QString::fromUtf8("bac_rdg"));
        sizePolicy3.setHeightForWidth(bac_rdg->sizePolicy().hasHeightForWidth());
        bac_rdg->setSizePolicy(sizePolicy3);
        QFont font2;
        font2.setPointSize(48);
        font2.setBold(true);
        font2.setWeight(75);
        bac_rdg->setFont(font2);
        bac_rdg->setLayoutDirection(Qt::LeftToRight);
        bac_rdg->setScaledContents(true);
        bac_rdg->setAlignment(Qt::AlignBottom|Qt::AlignLeading|Qt::AlignLeft);
        bac_rdg->setWordWrap(false);

        gridLayout_5->addWidget(bac_rdg, 1, 3, 1, 1);

        horizontalSpacer_4 = new QSpacerItem(8, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_4, 1, 2, 1, 1);

        led_label = new QLabel(stackedWidgetPage4);
        led_label->setObjectName(QString::fromUtf8("led_label"));
        sizePolicy3.setHeightForWidth(led_label->sizePolicy().hasHeightForWidth());
        led_label->setSizePolicy(sizePolicy3);
        led_label->setFont(font2);
        led_label->setLayoutDirection(Qt::LeftToRight);
        led_label->setScaledContents(true);
        led_label->setAlignment(Qt::AlignBottom|Qt::AlignLeading|Qt::AlignLeft);
        led_label->setWordWrap(false);

        gridLayout_5->addWidget(led_label, 1, 4, 1, 2);

        label = new QLabel(stackedWidgetPage4);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font3;
        font3.setPointSize(18);
        font3.setBold(false);
        font3.setWeight(50);
        label->setFont(font3);
        label->setLineWidth(2);
        label->setTextFormat(Qt::AutoText);
        label->setWordWrap(true);

        gridLayout_5->addWidget(label, 9, 1, 1, 5);

        bac_image = new QLabel(stackedWidgetPage4);
        bac_image->setObjectName(QString::fromUtf8("bac_image"));
        QSizePolicy sizePolicy6(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy6.setHorizontalStretch(5);
        sizePolicy6.setVerticalStretch(2);
        sizePolicy6.setHeightForWidth(bac_image->sizePolicy().hasHeightForWidth());
        bac_image->setSizePolicy(sizePolicy6);
        bac_image->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/bac_low.png")));
        bac_image->setScaledContents(true);

        gridLayout_5->addWidget(bac_image, 4, 1, 5, 5);


        gridLayout_6->addLayout(gridLayout_5, 0, 1, 1, 1);

        stackedWidget->addWidget(stackedWidgetPage4);

        gridLayout_3->addWidget(stackedWidget, 0, 0, 1, 1);


        retranslateUi(Dialog);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Dialog);
    } // setupUi

    void retranslateUi(QDialog *Dialog)
    {
        Dialog->setWindowTitle(QApplication::translate("Dialog", "Dialog", 0, QApplication::UnicodeUTF8));
        video_label->setText(QApplication::translate("Dialog", "TextLabel", 0, QApplication::UnicodeUTF8));
        blow_label->setText(QApplication::translate("Dialog", "TextLabel", 0, QApplication::UnicodeUTF8));
#ifndef QT_NO_TOOLTIP
        bac_led->setToolTip(QApplication::translate("Dialog", "Binary Led", 0, QApplication::UnicodeUTF8));
#endif // QT_NO_TOOLTIP
#ifndef QT_NO_WHATSTHIS
        bac_led->setWhatsThis(QApplication::translate("Dialog", "Led widget", 0, QApplication::UnicodeUTF8));
#endif // QT_NO_WHATSTHIS
        bac_msg->setText(QApplication::translate("Dialog", "bac_msg", 0, QApplication::UnicodeUTF8));
        bac_rdg->setText(QApplication::translate("Dialog", "Bac", 0, QApplication::UnicodeUTF8));
        led_label->setText(QApplication::translate("Dialog", "Low", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("Dialog", "This analyser is regularly maintained and calibrated. The reading obtained by correct use is considered accurate. However, neither manufacturer, owner, distributor, licensee nor proprietor of these premises accepts liability or responsibility in respect thereof. If in doubt do not take a risk.", 0, QApplication::UnicodeUTF8));
        bac_image->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class Dialog: public Ui_Dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DIALOG_H
