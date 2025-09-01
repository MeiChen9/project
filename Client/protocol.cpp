#include "protocol.h"
#include "stdlib.h"
#include "string.h"

PDU *mkPDU(uint uiMsgLen)// 实现创建PDU的函数：根据消息长度动态分配一个PDU结构体
{
    uint uiPDULen=sizeof (PDU)+uiMsgLen;// 计算整个PDU的总长度：结构体固定部分大小 + 实际消息长度
    PDU* pdu=(PDU*)malloc(uiPDULen);
    if(pdu==nullptr)exit(1); // 内存分配失败处理：如果pdu为空，直接退出程序
    memset(pdu,0,uiPDULen); // 初始化内存：将分配的内存全部置为0（避免脏数据）
    pdu->uiDPULen=uiPDULen; // 设置PDU的总长度（结构体固定部分+消息长度）
    pdu->uiMsgLen=uiMsgLen; // 设置实际消息内容的长度
    return pdu;
}
