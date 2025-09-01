#include "mytcpserver.h"
#include "mytcpsocket.h"
#include "operatedb.h"
#include "protocol.h"
#include "Msghandler.h"
MyTcpSocket::MyTcpSocket()
{

    mh=new Msghandler;
}

MyTcpSocket::~MyTcpSocket()
{
    delete mh;
}

PDU *MyTcpSocket::readMsg()
{
    qDebug()<<"readMsg接收信息总长度"<<this->bytesAvailable();
    uint uiPDULen=0;
    //将读取的内容存到(char*)&uiPDULen中，长度存到uiPDULen中
    //.read()函数参数1需是char*类型，参数2是变量的长度
    this->read((char*)&uiPDULen,sizeof(uint));
        //创建 PDU 对象，用于存储完整的协议数据
        // uiPDULen - sizeof(PDU)：计算实际消息体（caMsg）的长度
        // 因为 PDU 总长度 = 结构体固定部分大小（sizeof(PDU)） + 消息体长度（caMsg）
    PDU* pdu=mkPDU(uiPDULen-sizeof (PDU));
    this->read((char*)pdu+sizeof(uint),uiPDULen-sizeof(uint));
    pdu->uiDPULen=uiPDULen;
    qDebug()<<"Server readMsg pdu->caMsg: "<<pdu->caMsg
            <<" pdu->uiDPULen:"<<pdu->uiDPULen
            <<" pdu->uiMsgLen:"<<pdu->uiMsgLen
            <<" pdu->uiType:"<<pdu->uiType
            <<" pdu->caData:"<<pdu->caData
            <<" pdu->caData+32:"<<pdu->caData+32;
    return pdu;
}

PDU *MyTcpSocket::handeMsg(PDU *pdu)
{

    PDU* respdu=nullptr;
    mh->pdu=pdu;
    switch(pdu->uiType){
    case ENUM_MSF_TYPE_REGIST_REQUEST:{
        respdu=mh->mh_handleRegist();
        break;
    }
    case ENUM_MSF_TYPE_LOGIN_REQUEST:{
        respdu=mh->mh_handleLogin(loginName);
        break;
    }
    case ENUM_MSF_TYPE_FIND_REQUEST:{
        respdu=mh->mh_handleFinduser();
        break;
    }
    case ENUM_MSF_TYPE_ONLINE_USER_REQUEST:{
        respdu=mh->mh_handleOnlineuser();
        break;
    }
    case ENUM_MSF_TYPE_ADD_FRIEND_REQUEST:{
        respdu=mh->handleAddfriend();
        break;
    }
    case ENUM_MSF_TYPE_ADD_FRIEND_AGREE_REQUEST:{
        respdu=mh->handleAddfriendagree();
        break;
    }
    case ENUM_MSF_TYPE_FLUSH_FRIEND_REQUEST:{
        respdu=mh->handleFlushfriend();
        break;
    }
    case ENUM_MSF_TYPE_DEL_FRIEND_REQUEST:{
        respdu=mh->handleDelfriend();
        break;
    }
    case ENUM_MSF_TYPE_CHAT_REQUEST:{
        respdu=mh->handleChat();
        break;
    }
    case ENUM_MSF_TYPE_MKDIR_REQUEST:{
        respdu=mh->handleMkdir();
        break;
    }
    case ENUM_MSF_TYPE_FLUSH_FILE_REQUEST:{
        respdu=mh->handleFlushfile();
        break;
    }
    case ENUM_MSF_TYPE_MOVE_FILE_REQUEST:{
        respdu=mh->handleMovefile();
        break;
    }
    case ENUM_MSF_TYPE_RMDIR_REQUEST:{
        respdu=mh->handleRmdir();
        break;
    }
    case ENUM_MSF_TYPE_REMOVE_FILE_REQUEST:{
        respdu=mh->handleRmfile();
        break;
    }
    case ENUM_MSF_TYPE_UPLOAD_FILE_REQUEST:{
        respdu=mh->handleUploadfile();
        break;
    }
    case ENUM_MSF_TYPE_UPLOAD_FILE_DATA_REQUEST:{
        respdu=mh->handleUploadfiledt();
        break;
    }
    case ENUM_MSF_TYPE_SHARE_FILE_REQUEST:{
        respdu=mh->handleSharefile(pdu);
        break;
    }
    case ENUM_MSF_TYPE_SHARE_FILE_AGREE_REQUEST:{
        respdu=mh->handleSharefileagree(pdu);
        break;
    }
    default:
        break;
    }

    qDebug() << "发送: " ;
    return respdu;
}

void MyTcpSocket::recvMsg()
{
    QByteArray data=this->readAll();
    buffer.append(data);
    while (buffer.size()>=int(sizeof (PDU))) {
        PDU* pdu=(PDU*)buffer.data();
        qDebug() << "解析到的PDU长度：" << pdu->uiDPULen;
        if(buffer.size()<int(pdu->uiDPULen)){
            qDebug() << "数据不足，等待更多数据";
            break;
        }
        qDebug() << "处理PDU，类型：" << pdu->uiType;
        PDU* respdu = handeMsg(pdu);
        sendMsg(respdu);
        qDebug() << "buffer.remove";
        buffer.remove(0,pdu->uiDPULen);
    }
}

void MyTcpSocket::sendMsg(PDU *respdu)
{
    if(respdu==NULL){
        qDebug() << "respdu is null!";
        return;
    }
    this->write((char*)respdu,respdu->uiDPULen);
    qDebug()<<"Server sendMsg pdu->caMsg: "<<respdu->caMsg
            <<" pdu->uiDPULen:"<<respdu->uiDPULen
            <<" pdu->uiMsgLen:"<<respdu->uiMsgLen
            <<" pdu->uiType:"<<respdu->uiType
            <<" pdu->caData:"<<respdu->caData
            <<" pdu->caData+32:"<<respdu->caData+32;
    free(respdu);
    respdu=NULL;
    qDebug() << "free respdu";
}

void MyTcpSocket::clientOffline()
{
    OperateDB::getInstance().handeOfffline(loginName.toStdString().c_str());
    MyTcpServer::getInstance().deleteSocket(this);
}
