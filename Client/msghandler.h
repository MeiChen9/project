#ifndef MSGHANDLER_H
#define MSGHANDLER_H

#include "protocol.h"
#include <QWidget>
#include "client.h"

class Msghandler: public QWidget
{
public:
    Msghandler();
    PDU* pdu;
    void handleRegistrespond();
    void handleLoginrespond(QString &str);
    void handleFinduser();
    void handleOnlineuser();
    void handleAddfriend();
    void handleAddfriendrequest();
    void handleAddfriendAgree();
    void handleFlushfriend();
    void handleDelfriend();
    void handleChat();
    void handleMkdir();
    void handleFlushfile();
    void handleMovefile();
    void handleRmdir();
    void handleRmfile();
    void handleUploadfile();
    void handleUploadfileDT();
    void handleSharefilerequest();
    void handleSharefilerespond();
    void handleSharefileagree();
};

#endif // MSGHANDLER_H
