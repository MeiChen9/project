/********************************************************************************
** Form generated from reading UI file 'index.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_INDEX_H
#define UI_INDEX_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <file.h>
#include <friend.h>

QT_BEGIN_NAMESPACE

class Ui_Index
{
public:
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout;
    QPushButton *friend_PB;
    QPushButton *on_pushButton_2;
    QStackedWidget *stackedWidget;
    Friend *FriendPage;
    File *FilePage;

    void setupUi(QWidget *Index)
    {
        if (Index->objectName().isEmpty())
            Index->setObjectName(QString::fromUtf8("Index"));
        Index->resize(753, 612);
        QIcon icon;
        icon.addFile(QString::fromUtf8("../pics/\351\246\226\351\241\265.png"), QSize(), QIcon::Normal, QIcon::Off);
        Index->setWindowIcon(icon);
        horizontalLayout = new QHBoxLayout(Index);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        friend_PB = new QPushButton(Index);
        friend_PB->setObjectName(QString::fromUtf8("friend_PB"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(friend_PB->sizePolicy().hasHeightForWidth());
        friend_PB->setSizePolicy(sizePolicy);
        QFont font;
        font.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font.setPointSize(22);
        friend_PB->setFont(font);

        verticalLayout->addWidget(friend_PB);

        on_pushButton_2 = new QPushButton(Index);
        on_pushButton_2->setObjectName(QString::fromUtf8("on_pushButton_2"));
        sizePolicy.setHeightForWidth(on_pushButton_2->sizePolicy().hasHeightForWidth());
        on_pushButton_2->setSizePolicy(sizePolicy);
        on_pushButton_2->setFont(font);

        verticalLayout->addWidget(on_pushButton_2);


        horizontalLayout->addLayout(verticalLayout);

        stackedWidget = new QStackedWidget(Index);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        FriendPage = new Friend();
        FriendPage->setObjectName(QString::fromUtf8("FriendPage"));
        stackedWidget->addWidget(FriendPage);
        FilePage = new File();
        FilePage->setObjectName(QString::fromUtf8("FilePage"));
        stackedWidget->addWidget(FilePage);

        horizontalLayout->addWidget(stackedWidget);


        retranslateUi(Index);

        QMetaObject::connectSlotsByName(Index);
    } // setupUi

    void retranslateUi(QWidget *Index)
    {
        Index->setWindowTitle(QCoreApplication::translate("Index", "\351\246\226\351\241\265", nullptr));
        friend_PB->setText(QCoreApplication::translate("Index", "\345\245\275\n"
"\345\217\213", nullptr));
        on_pushButton_2->setText(QCoreApplication::translate("Index", "\346\226\207\n"
"\344\273\266", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Index: public Ui_Index {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_INDEX_H
