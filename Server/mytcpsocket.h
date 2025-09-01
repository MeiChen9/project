#ifndef MYTCPSOCKET_H
#define MYTCPSOCKET_H


#include "protocol.h"

#include <QObject>
#include <QTcpSocket>
class Msghandler;
class MyTcpSocket : public QTcpSocket
{
    Q_OBJECT
public:
    MyTcpSocket();
    ~MyTcpSocket();

    PDU* readMsg();
    PDU* handeMsg(PDU* pdu);
    void recvMsg();
    void sendMsg(PDU* respdu);
    QString loginName;
    void clientOffline();
    Msghandler* mh;
    QByteArray buffer;
};

#endif // MYTCPSOCKET_H
