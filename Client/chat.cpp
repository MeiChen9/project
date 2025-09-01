#include "chat.h"
#include "client.h"
#include "protocol.h"
#include "ui_chat.h"

Chat::Chat(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Chat)
{
    ui->setupUi(this);
}

Chat::~Chat()
{
    delete ui;
}

void Chat::addShow(QString strName)
{
    ui->show_TE->append(strName);
}

void Chat::on_send_PB_clicked()
{
    QString strMsg=ui->msg_LE->text();
    if(strMsg.isEmpty())return;
    ui->msg_LE->clear();
    PDU* pdu=mkPDU(strMsg.toStdString().size());
    pdu->uiType=ENUM_MSF_TYPE_CHAT_REQUEST;
    memcpy(pdu->caData,Client::getInstance().loginName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strChatName.toStdString().c_str(),32);
    memcpy(pdu->caMsg,strMsg.toStdString().c_str(),strMsg.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}
