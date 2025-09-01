#include "index.h"
#include "msghandler.h"

#include <QMessageBox>

Msghandler::Msghandler()
{

}

void Msghandler::handleMkdir()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));

    if(ret){
        QMessageBox::information(this,"提示","创建成功");
        Index::getInstance().getFile()->flushFile();
    }else QMessageBox::warning(this,"提示","创建失败");
}

void Msghandler::handleFlushfile()
{
    int iCount=pdu->uiMsgLen/sizeof (FileInfo);
    QList<FileInfo*>pFileList;
    for(int i=0;i<iCount;i++){
        FileInfo* pFileInfo=new FileInfo;
        memcpy(pFileInfo,pdu->caMsg+i*sizeof (FileInfo),sizeof (FileInfo));
        pFileList.append(pFileInfo);
    }
    Index::getInstance().getFile()->upDateFileList(pFileList);
}

void Msghandler::handleMovefile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }else QMessageBox::warning(this,"提示","移动文件失败");
}

void Msghandler::handleRmdir()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }else QMessageBox::warning(this,"提示","删除文件夹失败");
}

void Msghandler::handleRmfile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }else QMessageBox::warning(this,"提示","删除文件失败");
}

void Msghandler::handleUploadfile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->uploadFile();
    }else QMessageBox::warning(this,"提示","上传文件失败");
}

void Msghandler::handleUploadfileDT()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        QMessageBox::information(this,"提示","上传文件成功");
        Index::getInstance().getFile()->flushFile();
    }else QMessageBox::warning(this,"提示","上传文件失败");
}

void Msghandler::handleSharefilerequest()
{
    char caName[32]={'\0'};
    memcpy(&caName,pdu->caData,32);
    QString strSharePath=QString(pdu->caMsg);//分享的文件路径
    int index=strSharePath.lastIndexOf('/');
    QString strFileName=strSharePath.right(strSharePath.size()-index-1);//分享文件名
    int ret=QMessageBox::question(this,"消息",QString("是否接收%1发来的文件%2？").arg(caName).arg(strFileName));

    if(ret!=QMessageBox::Yes){
        return;
    }
    PDU* respdu=mkPDU(pdu->uiMsgLen);
    memcpy(respdu->caMsg,pdu->caMsg,pdu->uiMsgLen);
    memcpy(respdu->caData,Client::getInstance().loginName.toStdString().c_str(),32);
    respdu->uiType=ENUM_MSF_TYPE_SHARE_FILE_AGREE_REQUEST;
    Client::getInstance().sendMsg(respdu);
}

void Msghandler::handleSharefilerespond()
{
    QMessageBox::information(Index::getInstance().getFile(),"分享文件","等待对方接收");
}

void Msghandler::handleSharefileagree()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));

    if(ret){
        QMessageBox::information(this,"提示","文件已送达");
        Index::getInstance().getFile()->flushFile();
    }else QMessageBox::warning(this,"提示","文件发送失败");
}

void Msghandler::handleRegistrespond()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));

    if(ret){
        QMessageBox::information(this,"提示","注册成功");
    }else QMessageBox::warning(this,"提示","注册失败");
}

void Msghandler::handleLoginrespond(QString &str)
{
    int ret;
    memcpy(&ret,pdu->caData,sizeof(int));
    if(ret==3){
        Index::getInstance().show();
        char caName[32]={'\0'};
        memcpy(caName,pdu->caData+sizeof(int),32);
        str=QString(caName);
        Index::getInstance().setWindowTitle(QString("首页-%1").arg(str));
        Client::getInstance().hide();

    }else if(ret==2) QMessageBox::warning(this,"提示","登录失败，用户名或密码错误");
}


void Msghandler::handleFinduser()
{
    int ret;
    memcpy(&ret,pdu->caData,sizeof(int));
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData+sizeof(int),32);
    if(ret==3){
        QMessageBox::information(this,"提示",QString("%1不在线").arg(caName));
    }
    else if(ret==2) QMessageBox::warning(this,"提示",QString("查找 %1 失败").arg(caName));
    else if(ret==4) {
        int res=QMessageBox::information(this,"提示",QString("%1在线").arg(caName),"添加好友","取消");
        if(res==0){
            PDU* respdu=mkPDU();
            memcpy(respdu->caData,Client::getInstance().loginName.toStdString().c_str(),32);
            memcpy(respdu->caData+32,caName,32);
            respdu->uiType=ENUM_MSF_TYPE_ADD_FRIEND_REQUEST;
            Client::getInstance().sendMsg(respdu);
        }
    }
    else if(ret==1) QMessageBox::information(this,"提示",QString("用户 %1 不存在").arg(caName));
}

void Msghandler::handleOnlineuser()
{
    QStringList ret;
    char caName[32]={'\0'};
    int size=pdu->uiMsgLen/32;
    for(int i=0;i<size;i++)
    {
        memcpy(caName,pdu->caMsg+i*32,32);
        ret.append(caName);
    }
    Index::getInstance().getFriend()->getOnlineUser()->updateList(ret);
}

void Msghandler::handleAddfriend()
{
    int ret;
    memcpy(&ret,pdu->caData,sizeof(int));
    qDebug()<<"添加好友请求响应结果："<<ret;
    if(ret==1){
        QMessageBox::information(&Client::getInstance(),"提示","已发送添加好友请求");
    }
    else if(ret==-2) QMessageBox::warning(this,"提示","你们已是好友哦");
    else if(ret==2) QMessageBox::warning(this,"提示","请不要添加自己为好友哦");
    else if(ret==0) QMessageBox::warning(this,"提示","用户不在线");
}

void Msghandler::handleAddfriendrequest()
{
    char caName[32]={'\0'};
    memcpy(&caName,pdu->caData,32);
    int ret=QMessageBox::question(this,"消息",QString("是否同意添加%1为好友？").arg(caName));
    if(ret==QMessageBox::Yes){
        ret=1;
    }else ret=0;
    PDU* respdu=mkPDU(68);
    memcpy(respdu->caMsg,&ret,sizeof (int));
    memcpy(respdu->caMsg+sizeof(int),pdu->caData,64);
    respdu->uiType=ENUM_MSF_TYPE_ADD_FRIEND_AGREE_REQUEST;
    Client::getInstance().sendMsg(respdu);
}

void Msghandler::handleAddfriendAgree()
{
    int ret;
    memcpy(&ret,pdu->caData,sizeof(int));
    qDebug()<<"同意添加好友请求响应："<<ret;
    if(ret==1){
        QMessageBox::information(&Client::getInstance(),"提示","添加好友成功");
        Index::getInstance().getFriend()->flushFriend();
    }
    else  QMessageBox::warning(this,"提示","添加好友失败");
}

void Msghandler::handleFlushfriend()
{
    QStringList ret;
    char caName[32]={'\0'};
    int size=pdu->uiMsgLen/32;
    for(int i=0;i<size;i++)
    {
        memcpy(caName,pdu->caMsg+i*32,32);
        ret.append(caName);
    }
    Index::getInstance().getFriend()->upDateFriend(ret);
}

void Msghandler::handleDelfriend()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    qDebug()<<"删除好友请求响应："<<ret;
    if(ret==1){
        QMessageBox::information(&Client::getInstance(),"提示","删除好友成功");
        Index::getInstance().getFriend()->flushFriend();
    }
    else  QMessageBox::warning(this,"提示","删除好友失败");
}

void Msghandler::handleChat()
{
    Chat* c=Index::getInstance().getFriend()->m_pchat;
    if(c->isHidden())
    {
        c->show();
    }
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    c->strChatName=caName;
    c->setWindowTitle(caName);
    c->addShow(QString("%1: %2").arg(caName).arg(pdu->caMsg));
}

