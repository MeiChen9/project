/********************************************************************************
** Form generated from reading UI file 'sharefile.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SHAREFILE_H
#define UI_SHAREFILE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ShareFile
{
public:
    QHBoxLayout *horizontalLayout;
    QListWidget *listWidget;
    QVBoxLayout *verticalLayout;
    QPushButton *allSelect_PB;
    QPushButton *cancelSelect_PB;
    QSpacerItem *verticalSpacer;
    QPushButton *OK_PB;

    void setupUi(QWidget *ShareFile)
    {
        if (ShareFile->objectName().isEmpty())
            ShareFile->setObjectName(QString::fromUtf8("ShareFile"));
        ShareFile->resize(648, 568);
        QIcon icon;
        icon.addFile(QString::fromUtf8("../pics/\345\210\206\344\272\253.png"), QSize(), QIcon::Normal, QIcon::Off);
        ShareFile->setWindowIcon(icon);
        horizontalLayout = new QHBoxLayout(ShareFile);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        listWidget = new QListWidget(ShareFile);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));
        QFont font;
        font.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font.setPointSize(18);
        listWidget->setFont(font);
        listWidget->setSelectionMode(QAbstractItemView::MultiSelection);

        horizontalLayout->addWidget(listWidget);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        allSelect_PB = new QPushButton(ShareFile);
        allSelect_PB->setObjectName(QString::fromUtf8("allSelect_PB"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font1.setPointSize(14);
        allSelect_PB->setFont(font1);

        verticalLayout->addWidget(allSelect_PB);

        cancelSelect_PB = new QPushButton(ShareFile);
        cancelSelect_PB->setObjectName(QString::fromUtf8("cancelSelect_PB"));
        cancelSelect_PB->setFont(font1);

        verticalLayout->addWidget(cancelSelect_PB);

        verticalSpacer = new QSpacerItem(78, 188, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        OK_PB = new QPushButton(ShareFile);
        OK_PB->setObjectName(QString::fromUtf8("OK_PB"));
        OK_PB->setFont(font1);

        verticalLayout->addWidget(OK_PB);


        horizontalLayout->addLayout(verticalLayout);


        retranslateUi(ShareFile);

        QMetaObject::connectSlotsByName(ShareFile);
    } // setupUi

    void retranslateUi(QWidget *ShareFile)
    {
        ShareFile->setWindowTitle(QCoreApplication::translate("ShareFile", "\345\210\206\344\272\253\346\226\207\344\273\266", nullptr));
        allSelect_PB->setText(QCoreApplication::translate("ShareFile", "\345\205\250\351\200\211", nullptr));
        cancelSelect_PB->setText(QCoreApplication::translate("ShareFile", "\345\217\226\346\266\210\351\200\211\344\270\255", nullptr));
        OK_PB->setText(QCoreApplication::translate("ShareFile", "\347\241\256\350\256\244", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ShareFile: public Ui_ShareFile {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SHAREFILE_H
