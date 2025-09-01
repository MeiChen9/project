#ifndef MYTCPSERVER_H
#define MYTCPSERVER_H

#include "mytcpsocket.h"

#include <QObject>
#include <QTcpServer>
#include <QThreadPool>

class MyTcpServer : public QTcpServer
{
public:
    static MyTcpServer &getInstance();
    void incomingConnection(qintptr handle) override;
    QList<MyTcpSocket*>m_tcpSocketList;
    void deleteSocket(MyTcpSocket* mysocket);
    void resend(QString strName,PDU* pdu);
    QThreadPool threadPool;
private:
    MyTcpServer();
    MyTcpServer(const MyTcpServer& instance)=delete;
    MyTcpServer& operator=(const MyTcpServer&)=delete;

};

#endif // MYTCPSERVER_H
