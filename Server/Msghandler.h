#ifndef HANDLER_H
#define HANDLER_H
#include "protocol.h"
#include <QFile>
#include <QString>



class Msghandler
{
public:
    Msghandler();
    ~Msghandler();
    //MyTcpSocket socket;
    PDU* pdu;
    QFile m_fUploadFile;
    qint64 m_fUploadFileSize;
    qint64 m_iReceiveSize;
    PDU* mh_handleRegist();
    PDU* mh_handleLogin(QString &str);
    PDU* mh_handleFinduser();
    PDU* mh_handleOnlineuser();
    PDU* handleAddfriend();
    PDU* handleAddfriendagree();
    PDU* handleFlushfriend();
    PDU* handleDelfriend();
    PDU* handleChat();
    PDU* handleMkdir();
    PDU* handleFlushfile();
    PDU* handleMovefile();
    PDU* handleRmdir();
    PDU* handleRmfile();
    PDU* handleUploadfile();
    PDU* handleUploadfiledt();
    PDU* handleSharefile(PDU* pdu);
    PDU* handleSharefileagree(PDU* pdu);
    bool copyDir(QString strSrcDir,QString strDestDir);
};

#endif // HANDLER_H
