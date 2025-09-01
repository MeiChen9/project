#include "Msghandler.h"
#include "mytcpserver.h"
#include "mytcpsocket.h"
#include "operatedb.h"
#include "server.h"

#include <QDir>

Msghandler::Msghandler()
{

}

Msghandler::~Msghandler()
{

}

PDU *Msghandler::mh_handleRegist()
{
    if (pdu == nullptr) {
           qDebug() << "Msghandler::pdu is nullptr!";  // 若打印此信息，说明未初始化
           return nullptr;
       }
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    bool flags=OperateDB::getInstance().handeRegist(caName,caPwd);
    if(flags==1){
        QDir dir;
        dir.mkdir(QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(caName));

    }
    PDU *respdu=mkPDU(1);
    memcpy(respdu->caData,&flags,1);
    respdu->uiType=ENUM_MSF_TYPE_REGIST_RESPOND;
    return respdu;
}

PDU *Msghandler::mh_handleLogin(QString &str)
{
    if (pdu == nullptr) {
           qDebug() << "Msghandler::pdu is nullptr!";  // 若打印此信息，说明未初始化
           return nullptr;
       }
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    int flags=OperateDB::getInstance().handeLogin(caName,caPwd);
    if (flags == 3) {  // 登录成功
        str = caName;
        qDebug() << "Server loginName: " << str;  // 正确输出用户名

    }
    PDU *respdu = mkPDU(sizeof(int)+32);  // 预留足够空间
    memcpy(respdu->caData, &flags, sizeof(int));  // 存flags
    memcpy(respdu->caData+sizeof(int), caName, 32);  // 存caName
    respdu->uiType=ENUM_MSF_TYPE_LOGIN_RESPOND;
    return respdu;
}

PDU *Msghandler::mh_handleFinduser()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    int flags=OperateDB::getInstance().handeFind(caName);
    PDU *respdu=mkPDU(sizeof(int)+32);
    memcpy(respdu->caData,&flags,sizeof(int));
    memcpy(respdu->caData+sizeof(int),caName,32);
    respdu->uiType=ENUM_MSF_TYPE_FIND_RESPOND;
    return respdu;
}

PDU *Msghandler::mh_handleOnlineuser()
{
    QStringList res=OperateDB::getInstance().handeOnlineUser();
    PDU *respdu=mkPDU(res.size()*32);
    for(int i=0;i<res.size();i++)
    {
        memcpy(respdu->caMsg+i*32,res[i].toStdString().c_str(),32);
    }
    respdu->uiType=ENUM_MSF_TYPE_ONLINE_USER_RESPOND;
    return respdu;
}

PDU *Msghandler::handleAddfriend()
{
    char caCurName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    int flags=OperateDB::getInstance().addFriend(caCurName,caTarName);
    if(flags==1)MyTcpServer::getInstance().resend(caTarName,pdu);
    PDU *respdu=mkPDU(sizeof(int));
    memcpy(respdu->caData,&flags,sizeof(int));
    respdu->uiType=ENUM_MSF_TYPE_ADD_FRIEND_RESPOND;
    return respdu;
}

PDU *Msghandler::handleAddfriendagree()
{
    int res;
    memcpy(&res,pdu->caMsg,sizeof (int));
    PDU *respdu=mkPDU(sizeof(int));
    if(res==0){
        memcpy(respdu->caData,&res,sizeof(int));
        respdu->uiType=ENUM_MSF_TYPE_ADD_FRIEND_AGREE_RESPOND;
        return respdu;
    }
    char caCurName[32]={'\0'};
    memcpy(caCurName,pdu->caMsg+sizeof(int),32);
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caMsg+sizeof(int)+32,32);
    respdu->uiType=ENUM_MSF_TYPE_ADD_FRIEND_AGREE_RESPOND;
    bool flags=OperateDB::getInstance().addFriendAgree(caCurName,caTarName);
    if(flags==1)
    {
        res=1;

    }else res=0;
    memcpy(respdu->caData,&res,sizeof (int));
    MyTcpServer::getInstance().resend(caCurName,respdu);
    return respdu;
}

PDU *Msghandler::handleFlushfriend()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    QStringList res=OperateDB::getInstance().handeFlushFriend(caName);
    PDU *respdu=mkPDU(res.size()*32);
    for(int i=0;i<res.size();i++)
    {
        memcpy(respdu->caMsg+i*32,res[i].toStdString().c_str(),32);
    }
    respdu->uiType=ENUM_MSF_TYPE_FLUSH_FRIEND_RESPOND;
    return respdu;
}

PDU *Msghandler::handleDelfriend()
{
    char caCurName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    PDU *respdu=mkPDU();
    respdu->uiType=ENUM_MSF_TYPE_DEL_FRIEND_RESPOND;
    bool flags=OperateDB::getInstance().delFriend(caCurName,caTarName);
    memcpy(respdu->caData,&flags,sizeof (flags));
    return respdu;
}

PDU *Msghandler::handleChat()
{
    if (!pdu) {  // 检查pdu有效性
           qDebug() << "PDU is null!";
           return NULL;
       }
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    MyTcpServer::getInstance().resend(caTarName,pdu);
    return NULL;
}

PDU *Msghandler::handleMkdir()
{
    QString strPath=(QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData));
    QDir dir;
    bool ret;
    if(dir.exists(strPath)){
        qDebug()<<"文件夹已存在";
        ret=false;
    }
    ret=dir.mkdir(strPath);
    qDebug()<<"Mkdir"<<strPath;
    PDU *respdu=mkPDU();
    respdu->uiType=ENUM_MSF_TYPE_MKDIR_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (ret));
    return respdu;
}

PDU *Msghandler::handleFlushfile()
{
    QDir dir(pdu->caMsg);
    QFileInfoList fileInfoList = dir.entryInfoList();//获取该目录下所有条目（文件和文件夹）的信息列表
    int iFileCount=fileInfoList.size();
    PDU *respdu=mkPDU((iFileCount-2)*sizeof (FileInfo));
    respdu->uiType=ENUM_MSF_TYPE_FLUSH_FILE_RESPOND;
    for(int i=0,j=0;i<iFileCount;i++){
        if(fileInfoList[i].fileName()=="."||fileInfoList[i].fileName()=="..")continue;
        FileInfo* pFileInfo=(FileInfo*)respdu->caMsg+j++;//指针偏移指针大小

        //计算当前 FileInfo 在 PDU 数据区中的位置
        //通过指针偏移来定位每个 FileInfo 结构体的存储位置
        //respdu->caMsg是 PDU 的数据区起始地址
        memcpy(pFileInfo->caName,fileInfoList[i].fileName().toStdString().c_str(),32);
        if(fileInfoList[i].isDir()){
            pFileInfo->iType=0;
        }else{
            pFileInfo->iType=1;
        }
    }
    return respdu;
}

PDU *Msghandler::handleMovefile()
{
    PDU *respdu=mkPDU();
    int srcLen;
    memcpy(&srcLen,pdu->caData,sizeof (int));
    char* srcPath=new char[srcLen+1];
    memset(srcPath, 0, srcLen + 1);
    memcpy(srcPath,pdu->caMsg,srcLen);
    int mvLen;
    memcpy(&mvLen,pdu->caData+sizeof (int),sizeof (int));
    char* mvPath=new char[mvLen+1];
    memset(mvPath, 0, mvLen + 1);
    memcpy(mvPath,pdu->caMsg+srcLen,mvLen);
    bool ret=QFile::rename(srcPath,mvPath);
    memcpy(respdu->caData,&ret,sizeof(ret));
    respdu->uiType=ENUM_MSF_TYPE_MOVE_FILE_RESPOND;
    return respdu;
}

PDU *Msghandler::handleRmdir()
{
    QDir dir(pdu->caMsg);
    if (!dir.exists()) {
            qDebug() << "目录不存在:" << pdu->caMsg;
        }
    bool ret=dir.removeRecursively();
    PDU *respdu=mkPDU();
    memcpy(respdu->caData,&ret,sizeof(ret));
    respdu->uiType=ENUM_MSF_TYPE_RMDIR_RESPOND;
    return respdu;
}

PDU *Msghandler::handleRmfile()
{
    QFile file(pdu->caMsg);
    if (!file.exists()) {
            qDebug() << "文件不存在:" << pdu->caMsg;
        }
    bool ret=file.remove(pdu->caMsg);
    PDU *respdu=mkPDU();
    memcpy(respdu->caData,&ret,sizeof(ret));
    respdu->uiType=ENUM_MSF_TYPE_REMOVE_FILE_RESPOND;
    return respdu;
}

PDU *Msghandler::handleUploadfile()
{
    m_iReceiveSize=0;
    char caFileName[32]={'\0'};
    memcpy(caFileName,pdu->caData,32);
    memcpy(&m_fUploadFileSize,pdu->caData+32,sizeof (qint64));
    QString strPath=QString("%1/%2").arg(pdu->caMsg).arg(caFileName);
    m_fUploadFile.setFileName(strPath);
    bool ret=m_fUploadFile.open(QIODevice::WriteOnly);
    PDU* respdu=mkPDU();
    memcpy(respdu->caData,&ret,sizeof (ret));
    respdu->uiType=ENUM_MSF_TYPE_UPLOAD_FILE_RESPOND;
    return respdu;
}

PDU *Msghandler::handleUploadfiledt()
{
    m_fUploadFile.write(pdu->caMsg,pdu->uiMsgLen);
    m_iReceiveSize+=pdu->uiMsgLen;
    if(m_iReceiveSize<m_fUploadFileSize){
        return NULL;//没接收完就继续接收，接收完再处理
    }
    m_fUploadFile.close();
    PDU* respdu=mkPDU();
    respdu->uiType=ENUM_MSF_TYPE_UPLOAD_FILE_DATA_RESPOND;
    bool ret=m_iReceiveSize==m_fUploadFileSize;
    memcpy(respdu->caData,&ret,sizeof (ret));
    return  respdu;
}

PDU *Msghandler::handleSharefile(PDU *pdu)
{
    qDebug()<<"Sharefile";
    char strCurName[32]={'\0'};
    int friend_num=0;
    memcpy(strCurName,pdu->caData,32);
    memcpy(&friend_num,pdu->caData+32,sizeof (int));
    int size=friend_num*32;
    PDU* respdu=mkPDU(pdu->uiMsgLen-size);
    respdu->uiType=pdu->uiType;
    //caData只放发来的用户名，caMsg放文件路径名
    memcpy(respdu->caData,strCurName,32);
    memcpy(respdu->caMsg,pdu->caMsg+size,pdu->uiMsgLen-size);
    qDebug()<<"respdu->caMsg"<<respdu->caMsg;
    qDebug()<<"friend_num"<<friend_num;
    char caRecvName[32]={'\0'};
    for(int i=0;i<friend_num;i++){
        memcpy(caRecvName,pdu->caMsg+i*32,32);
        qDebug()<<"caRecvName:"<<caRecvName;
        MyTcpServer::getInstance().resend(caRecvName,respdu);
    }
    free(respdu);
    respdu=NULL;
    PDU* respdu1=mkPDU(0);
    respdu1->uiType=ENUM_MSF_TYPE_SHARE_FILE_RESPOND;
    return respdu1;
}

PDU *Msghandler::handleSharefileagree(PDU *pdu)
{
    QString strRecvPath=QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(pdu->caData);
    QString strSharePath=QString(pdu->caMsg);//分享的文件路径
    int index=strSharePath.lastIndexOf('/');
    QString strFileName=strSharePath.right(strSharePath.size()-index-1);//分享文件名
    strRecvPath=strRecvPath+'/'+strFileName;
    QFileInfo fileInfo(strSharePath);
    qDebug()<<"strSharePath"<<strSharePath<<"strRecvPath"<<strRecvPath;
    bool ret=false;
    if(fileInfo.isFile()){
        ret=QFile::copy(strSharePath,strRecvPath);
        qDebug()<<"QFile::copy ret"<<ret;
    }else if(fileInfo.isDir()){
            ret=copyDir(strSharePath,strRecvPath);
            qDebug()<<"copyDir ret"<<ret;
        }
    qDebug()<<"无效文件路径"<<ret;
    PDU* respdu=mkPDU(0);
    memcpy(respdu->caData,&ret,sizeof (bool));
    respdu->uiType=ENUM_MSF_TYPE_SHARE_FILE_AGREE_RESPOND;
    return respdu;
}

bool Msghandler::copyDir(QString strSrcDir, QString strDestDir)
{
    QDir dir;
    dir.mkdir(strDestDir);
    dir.setPath(strSrcDir);
    QFileInfoList fileInfoList=dir.entryInfoList();
    bool ret=true;
    QString srcTmp;
    QString destTmp;
    for(int i=0;i<fileInfoList.size();i++){
        if(fileInfoList[i].isFile()){
            srcTmp=strSrcDir+'/'+fileInfoList[i].fileName();
            destTmp=strDestDir+'/'+fileInfoList[i].fileName();
            if(!QFile::copy(srcTmp,destTmp)){
                ret=false;
            }
        }else if (fileInfoList[i].isDir()) {
            if(fileInfoList[i].fileName()==QString(".")||fileInfoList[i].fileName()==QString(".."))
            {
                continue;
            }
            srcTmp=strSrcDir+'/'+fileInfoList[i].fileName();
            destTmp=strDestDir+'/'+fileInfoList[i].fileName();
            if(!copyDir(srcTmp,destTmp)){
                ret=false;
            }
         }
    }
    return ret;
}




