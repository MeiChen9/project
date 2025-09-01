#include "client.h"
#include "ui_client.h"
#include"protocol.h"
#include "index.h"
#include <QDebug>
#include <QFile>
#include <QHostAddress>
#include <QMessageBox>
#include "msghandler.h"
Client::Client(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Client)
{
    ui->setupUi(this);
    loadConfig();
    socket.connectToHost(QHostAddress(m_strIP),m_usPort);
    connect(&socket,&QTcpSocket::connected,this,&Client::showConnect);
    connect(&socket,&QTcpSocket::readyRead,this,&Client::recvMsg);
    mh=new Msghandler;
}

Client::~Client()
{
    delete ui;
    delete mh;
}

void Client::loadConfig()
{
    QFile file(":/client.config");//调用构造函数
    if(file.open(QIODevice::ReadOnly))
    {
        QString strData = file.readAll();
        qDebug()<<"strData:"<<strData;
        QStringList strList = strData.split("\r\n");
        m_strIP = strList[0];
        m_usPort = strList[1].toUShort();
        m_strRootPath=strList[2];
        qDebug()<<"loadConfig IP:"<<m_strIP<<"usPort:"<<m_usPort<<"m_strRootPath:"<<m_strRootPath;
        file.close();
    }else
    {
        qDebug()<<"loadConfig:打开配置文件失败";
    }
}

void Client::showConnect()
{
    qDebug()<<"连接服务器成功";
}

Client& Client::getInstance()
{
    static Client instance;
    return instance;
}

PDU *Client::readMsg()
{
    uint uiPDULen=0;
    socket.read((char*)&uiPDULen,sizeof(uint));
    PDU* pdu=mkPDU(uiPDULen-sizeof (PDU));
    socket.read((char*)pdu+sizeof(uint),uiPDULen-sizeof(uint));
    qDebug()<<"Client readMsg pdu->caMsg: "<<pdu->caMsg
            <<" pdu->uiDPULen:"<<pdu->uiDPULen
            <<" pdu->uiMsgLen:"<<pdu->uiMsgLen
            <<" pdu->uiType:"<<pdu->uiType
            <<" pdu->caData:"<<pdu->caData
            <<" pdu->caData+32:"<<pdu->caData+32;
    return pdu;
}

void Client::handeMsg(PDU *pdu)
{
    qDebug()<<"Client handeMsg";
    if(pdu==NULL)return;
    qApp->setStyleSheet("QMessageBox QLabel{font-size: 25px;}");
    mh->pdu=pdu;
    switch(pdu->uiType){
    case ENUM_MSF_TYPE_REGIST_RESPOND:{
        mh->handleRegistrespond();
        break;
    }
    case ENUM_MSF_TYPE_LOGIN_RESPOND:{
        mh->handleLoginrespond(loginName);
        qDebug()<<"Client loginName: "<<loginName;
        break;
    }
    case ENUM_MSF_TYPE_FIND_RESPOND:{
        mh->handleFinduser();
        break;
    }
    case ENUM_MSF_TYPE_ONLINE_USER_RESPOND:{
        mh->handleOnlineuser();
        break;
    }
    case ENUM_MSF_TYPE_ADD_FRIEND_RESPOND:{
        mh->handleAddfriend();
        break;
    }
    case ENUM_MSF_TYPE_ADD_FRIEND_REQUEST:{
        mh->handleAddfriendrequest();
        break;
    }
    case ENUM_MSF_TYPE_ADD_FRIEND_AGREE_RESPOND:{
        mh->handleAddfriendAgree();
        break;
    }
    case ENUM_MSF_TYPE_FLUSH_FRIEND_RESPOND:{
        mh->handleFlushfriend();
        break;
    }
    case ENUM_MSF_TYPE_DEL_FRIEND_RESPOND:{
        mh->handleDelfriend();
        break;
    }
    case ENUM_MSF_TYPE_CHAT_REQUEST:{
        mh->handleChat();
        break;
    }
    case ENUM_MSF_TYPE_MKDIR_RESPOND:{
        mh->handleMkdir();
        break;
    }
    case ENUM_MSF_TYPE_FLUSH_FILE_RESPOND:{
        mh->handleFlushfile();
        break;
    }
    case ENUM_MSF_TYPE_MOVE_FILE_RESPOND:{
        mh->handleMovefile();
        break;
    }
    case ENUM_MSF_TYPE_RMDIR_RESPOND:{
        mh->handleRmdir();
        break;
    }
    case ENUM_MSF_TYPE_REMOVE_FILE_RESPOND:{
        mh->handleRmfile();
        break;
    }
    case ENUM_MSF_TYPE_UPLOAD_FILE_RESPOND:{
        mh->handleUploadfile();
        break;
    }
    case ENUM_MSF_TYPE_UPLOAD_FILE_DATA_RESPOND:{
        mh->handleUploadfileDT();
        break;
    }
    case ENUM_MSF_TYPE_SHARE_FILE_REQUEST:{
        mh->handleSharefilerequest();
        break;
    }
    case ENUM_MSF_TYPE_SHARE_FILE_RESPOND:{
        mh->handleSharefilerespond();
        break;
    }
    case ENUM_MSF_TYPE_SHARE_FILE_AGREE_RESPOND:{
        mh->handleSharefileagree();
        break;
    }
    default:
        break;
    }
}

void Client::recvMsg()
{
    qDebug()<<"Client recvMsg";
    QByteArray data=socket.readAll();
        buffer.append(data);
        while (buffer.size()>=int(sizeof (PDU))) {
            PDU* pdu=(PDU*)buffer.data();
            if(buffer.size()<int(pdu->uiDPULen))break;
            handeMsg(pdu);
            buffer.remove(0,pdu->uiDPULen);
        }
}

void Client::sendMsg(PDU *pdu)
{
    socket.write((char*)pdu,pdu->uiDPULen);
    qDebug()<<"Client sendMsg pdu->caMsg: "<<pdu->caMsg
            <<" pdu->uiDPULen:"<<pdu->uiDPULen
            <<" pdu->uiMsgLen:"<<pdu->uiMsgLen
            <<" pdu->uiType:"<<pdu->uiType
            <<" pdu->caData:"<<pdu->caData
            <<" pdu->caData+32:"<<pdu->caData+32;
}

PDU *Client::writeInformation(ENUM_MSF_TYPE enumType)
{
    QString strName = ui->name_LE->text();
    QString strPwd = ui->pwd_LE->text();
    if(strName.isEmpty()||strPwd.isEmpty())
    {
        QMessageBox::information(this,"提示","用户名或密码为空");
        return nullptr;
    }
    if(strName.toStdString().size()>32||strPwd.toStdString().size()>32)
    {
        QMessageBox::information(this,"提示","用户名或密码长度非法");
        return nullptr;
    }
    PDU* pdu=mkPDU();
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strPwd.toStdString().c_str(),32);
    pdu->uiType=enumType;
    qDebug()<<enumType;
    sendMsg(pdu);
    return pdu;
}

void Client::on_regist_PB_clicked()
{
    PDU* pdu=writeInformation(ENUM_MSF_TYPE_REGIST_REQUEST);
    free(pdu);
    pdu=NULL;
}

void Client::on_login_PB_clicked()
{
    loginName=ui->name_LE->text();
    PDU* pdu=writeInformation(ENUM_MSF_TYPE_LOGIN_REQUEST);
    free(pdu);
    pdu=NULL;
}
