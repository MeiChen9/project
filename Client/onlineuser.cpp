#include "client.h"
#include "onlineuser.h"
#include "ui_onlineuser.h"

OnlineUser::OnlineUser(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::OnlineUser)
{
    ui->setupUi(this);
}

OnlineUser::~OnlineUser()
{
    delete ui;
}

void OnlineUser::updateList(QStringList onlineUser)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(onlineUser);
}

void OnlineUser::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString curName=Client::getInstance().loginName;
    QString tarName=item->text();
    PDU* pdu=mkPDU();
    memcpy(pdu->caData,curName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,tarName.toStdString().c_str(),32);
    pdu->uiType=ENUM_MSF_TYPE_ADD_FRIEND_REQUEST;
    Client::getInstance().sendMsg(pdu);
}
