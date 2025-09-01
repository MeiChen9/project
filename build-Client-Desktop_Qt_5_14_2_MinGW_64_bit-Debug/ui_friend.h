/********************************************************************************
** Form generated from reading UI file 'friend.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRIEND_H
#define UI_FRIEND_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Friend
{
public:
    QGridLayout *gridLayout;
    QPushButton *delFriend_PB;
    QPushButton *chat_PB;
    QPushButton *flushFreind_PB;
    QSpacerItem *verticalSpacer;
    QPushButton *findUser_PB;
    QPushButton *onlineUser_PB;
    QListWidget *listWidget;

    void setupUi(QWidget *Friend)
    {
        if (Friend->objectName().isEmpty())
            Friend->setObjectName(QString::fromUtf8("Friend"));
        Friend->resize(785, 558);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(Friend->sizePolicy().hasHeightForWidth());
        Friend->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(Friend);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        delFriend_PB = new QPushButton(Friend);
        delFriend_PB->setObjectName(QString::fromUtf8("delFriend_PB"));
        QFont font;
        font.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font.setPointSize(14);
        delFriend_PB->setFont(font);
        delFriend_PB->setCursor(QCursor(Qt::PointingHandCursor));

        gridLayout->addWidget(delFriend_PB, 1, 1, 1, 1);

        chat_PB = new QPushButton(Friend);
        chat_PB->setObjectName(QString::fromUtf8("chat_PB"));
        chat_PB->setFont(font);
        chat_PB->setCursor(QCursor(Qt::PointingHandCursor));

        gridLayout->addWidget(chat_PB, 2, 1, 1, 1);

        flushFreind_PB = new QPushButton(Friend);
        flushFreind_PB->setObjectName(QString::fromUtf8("flushFreind_PB"));
        flushFreind_PB->setFont(font);
        flushFreind_PB->setCursor(QCursor(Qt::PointingHandCursor));

        gridLayout->addWidget(flushFreind_PB, 0, 1, 1, 1);

        verticalSpacer = new QSpacerItem(20, 347, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer, 3, 1, 1, 1);

        findUser_PB = new QPushButton(Friend);
        findUser_PB->setObjectName(QString::fromUtf8("findUser_PB"));
        findUser_PB->setFont(font);
        findUser_PB->setCursor(QCursor(Qt::PointingHandCursor));

        gridLayout->addWidget(findUser_PB, 5, 1, 1, 1);

        onlineUser_PB = new QPushButton(Friend);
        onlineUser_PB->setObjectName(QString::fromUtf8("onlineUser_PB"));
        onlineUser_PB->setFont(font);
        onlineUser_PB->setCursor(QCursor(Qt::PointingHandCursor));

        gridLayout->addWidget(onlineUser_PB, 6, 1, 1, 1);

        listWidget = new QListWidget(Friend);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font1.setPointSize(18);
        listWidget->setFont(font1);

        gridLayout->addWidget(listWidget, 0, 0, 7, 1);


        retranslateUi(Friend);

        QMetaObject::connectSlotsByName(Friend);
    } // setupUi

    void retranslateUi(QWidget *Friend)
    {
        Friend->setWindowTitle(QCoreApplication::translate("Friend", "Form", nullptr));
        delFriend_PB->setText(QCoreApplication::translate("Friend", "\345\210\240\351\231\244\345\245\275\345\217\213", nullptr));
        chat_PB->setText(QCoreApplication::translate("Friend", "\350\201\212\345\244\251", nullptr));
        flushFreind_PB->setText(QCoreApplication::translate("Friend", "\345\210\267\346\226\260\345\245\275\345\217\213", nullptr));
        findUser_PB->setText(QCoreApplication::translate("Friend", "\346\237\245\346\211\276\347\224\250\346\210\267", nullptr));
        onlineUser_PB->setText(QCoreApplication::translate("Friend", "\345\234\250\347\272\277\347\224\250\346\210\267", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Friend: public Ui_Friend {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRIEND_H
