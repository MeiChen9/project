#include "protocol.h"
#include "stdlib.h"
#include "string.h"

PDU *mkPDU(uint uiMsgLen)
{
    uint uiPDULen=sizeof (PDU)+uiMsgLen;
    PDU* pdu=(PDU*)malloc(uiPDULen);
    if(pdu==nullptr)exit(1);
    memset(pdu,0,uiPDULen);
    pdu->uiDPULen=uiPDULen;
    pdu->uiMsgLen=uiMsgLen;
    return pdu;
}
