#include "friend.h"
#include "protocol.h"
#include "ui_friend.h"
#include "client.h"
#include <QInputDialog>
#include <qmessagebox.h>
#include "protocol.h"
Friend::Friend(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Friend)
{
    ui->setupUi(this);
    m_OnlineUser=new OnlineUser;
    m_pchat=new Chat;
    flushFriend();
}

Friend::~Friend()
{
    delete ui;
    delete m_OnlineUser;
    delete m_pchat;
}

OnlineUser *Friend::getOnlineUser()
{
    return m_OnlineUser;
}

void Friend::flushFriend()
{
    PDU* pdu=mkPDU();
    pdu->uiType=ENUM_MSF_TYPE_FLUSH_FRIEND_REQUEST;
    memcpy(pdu->caData,Client::getInstance().loginName.toStdString().c_str(),32);
    Client::getInstance().sendMsg(pdu);
}

void Friend::upDateFriend(QStringList flushFriend)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(flushFriend);
}

QListWidget *Friend::getFriend_LW()
{
    return ui->listWidget;
}

void Friend::on_findUser_PB_clicked()
{
    bool isOk;  // 用于判断用户是否点击"确定"
    QString str_userName = QInputDialog::getText(
        this,
        "查找用户",
        "请输入用户名",
        QLineEdit::Normal,//默认的输入模式，表示输入内容正常显示（明文显示）
        "",  // 默认输入为空
        &isOk  // 传出用户操作：true=确定，false=取消
    );

    // 1. 如果用户点击"取消"，直接返回，不执行后续操作
    if (!isOk) {
        return;
    }

    // 2. 检查用户名长度（非空且≤32）
    if (str_userName.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名不能为空");
        return;
    }
    if(str_userName.toStdString().size()>32)
    {
        QMessageBox::warning(this,"提示","用户名长度非法");
    }
    PDU *pdu=mkPDU(str_userName.toStdString().size());
    memcpy(pdu->caData,str_userName.toStdString().c_str(),str_userName.toStdString().size());
    pdu->uiType=ENUM_MSF_TYPE_FIND_REQUEST;
    Client::getInstance().socket.write((char*)pdu,pdu->uiDPULen);
}

void Friend::on_onlineUser_PB_clicked()
{
    if(m_OnlineUser->isHidden())
    {
        m_OnlineUser->show();
    }
    PDU* pdu=mkPDU();
    pdu->uiType=ENUM_MSF_TYPE_ONLINE_USER_REQUEST;
    Client::getInstance().socket.write((char*)pdu,pdu->uiDPULen);
}

void Friend::on_flushFreind_PB_clicked()
{
    flushFriend();
}

void Friend::on_delFriend_PB_clicked()
{
    QListWidgetItem* Item=ui->listWidget->currentItem();
    if(!Item)return;
    QString tarName=Item->text();
    int ret=QMessageBox::warning(this,"提示",QString("是否删除好友%1").arg(tarName));
    if(ret!=QMessageBox::Ok)return;
    QString curName=Client::getInstance().loginName;
    PDU* pdu=mkPDU();
    memcpy(pdu->caData,curName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,tarName.toStdString().c_str(),32);
    pdu->uiType=ENUM_MSF_TYPE_DEL_FRIEND_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void Friend::on_chat_PB_clicked()
{
    QListWidgetItem* Item=ui->listWidget->currentItem();
    if(!Item)return;
    if(m_pchat->isHidden())
    {
        m_pchat->show();
        m_pchat->setWindowTitle(m_pchat->strChatName);
    }
    m_pchat->strChatName=Item->text();
}
