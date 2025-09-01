#include "clienttask.h"
#include "mytcpserver.h"
#include "mytcpsocket.h"

MyTcpServer &MyTcpServer::getInstance()
{
    static MyTcpServer instance;
    return instance;
}

void MyTcpServer::incomingConnection(qintptr handle)
{
    qDebug()<<"新客户端连接";
    MyTcpSocket* pSocket=new MyTcpSocket;
    pSocket->setSocketDescriptor(handle);
    m_tcpSocketList.append(pSocket);
    ClientTask* task=new ClientTask(pSocket);
    threadPool.start(task);
}

void MyTcpServer::deleteSocket(MyTcpSocket* mysocket)
{
    m_tcpSocketList.removeOne(mysocket);
    mysocket->deleteLater();
    mysocket=NULL;
}

void MyTcpServer::resend(QString strName, PDU *pdu)
{
    if(strName.isEmpty()||pdu==NULL)return;
    for(int i=0;i<m_tcpSocketList.size();i++)
        if(strName==m_tcpSocketList[i]->loginName)
        {
            m_tcpSocketList[i]->write((char*)pdu,pdu->uiDPULen);
            qDebug()<<"resend readMsg pdu->caMsg: "<<pdu->caMsg
                    <<" pdu->uiDPULen:"<<pdu->uiDPULen
                    <<" pdu->uiMsgLen:"<<pdu->uiMsgLen
                    <<" pdu->uiType:"<<pdu->uiType
                    <<" pdu->caData:"<<pdu->caData
                    <<" pdu->caData+32:"<<pdu->caData+32;
            break;
        }
}

MyTcpServer::MyTcpServer()
{
    threadPool.setMaxThreadCount(8);
}
