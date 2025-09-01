#include "client.h"
#include "index.h"
#include "sharefile.h"
#include "ui_sharefile.h"

#include <QMessageBox>

ShareFile::ShareFile(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ShareFile)
{
    ui->setupUi(this);
}

ShareFile::~ShareFile()
{
    delete ui;
}

void ShareFile::updateFriend_LW()
{
    qDebug()<<"updateFriend_LW begin";
    ui->listWidget->clear();
    QListWidget* friendList=Index::getInstance().getFriend()->getFriend_LW();
    for(int i=0;i<friendList->count();i++){
        QListWidgetItem* pFriendItem=new QListWidgetItem(*friendList->item(i));
        ui->listWidget->addItem(pFriendItem);
    }
    qDebug()<<"updateFriend_LW";
}

void ShareFile::on_allSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++){
        ui->listWidget->item(i)->setSelected(true);
    }
}

void ShareFile::on_cancelSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++){
        ui->listWidget->item(i)->setSelected(false);
    }
}

void ShareFile::on_OK_PB_clicked()
{
    qDebug()<<"on_OK_PB_clicked:";
    QString strCurName=Client::getInstance().loginName;
    qDebug()<<"strCurName:"<<strCurName;
    QString strCurPath=Index::getInstance().getFile()->m_strCurPath;
    QString strShareFileName=Index::getInstance().getFile()->m_strShareFileName;
    QString strShareFilePath=strCurPath+'/'+strShareFileName;
    qDebug()<<"strShareFilePath:"<<strShareFilePath;
    QList<QListWidgetItem*>pItems=ui->listWidget->selectedItems();
    int friend_num=pItems.size();
    if(friend_num==0){
        QMessageBox::warning(this,"提示","请选择分享的好友");
        return;
    }
    qDebug()<<"friend_num:"<<friend_num;
    //选择的好友名和路径放入caMsg，当前用户名和选中的好友数量放入caData
    PDU* pdu=mkPDU(32*pItems.size()+strShareFilePath.toStdString().size()+1);
    pdu->uiType=ENUM_MSF_TYPE_SHARE_FILE_REQUEST;
    memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,&friend_num,sizeof (friend_num));
    for(int i=0;i<friend_num;i++){
        memcpy((char*)(pdu->caMsg)+i*32,pItems.at(i)->text().toStdString().c_str(),32);
    }
    memcpy((char*)(pdu->caMsg)+friend_num*32,strShareFilePath.toStdString().c_str(),strShareFilePath.toStdString().size());
    Client::getInstance().sendMsg(pdu);
    qDebug()<<"on_OK_PB_clicked,sendMsg";
}
