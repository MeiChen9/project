#ifndef PROTOCOL_H
#define PROTOCOL_H
typedef   unsigned int uint;// 类型别名：将unsigned int简化为uint，方便使用

enum ENUM_MSF_TYPE//消息类型枚举值
{
    ENUM_MSF_TYPE_MIN=0,
    ENUM_MSF_TYPE_REGIST_REQUEST,// 注册请求消息类型
    ENUM_MSF_TYPE_REGIST_RESPOND,// 注册响应消息类型
    ENUM_MSF_TYPE_LOGIN_REQUEST,// 登录请求消息类型
    ENUM_MSF_TYPE_LOGIN_RESPOND,// 登录响应消息类型
    ENUM_MSF_TYPE_FIND_REQUEST,// 查找用户请求消息类型
    ENUM_MSF_TYPE_FIND_RESPOND,// 查找用户响应消息类型
    ENUM_MSF_TYPE_ONLINE_USER_REQUEST,// 在线用户查找请求消息类型
    ENUM_MSF_TYPE_ONLINE_USER_RESPOND,// 在线用户查找响应消息类型
    ENUM_MSF_TYPE_ADD_FRIEND_REQUEST,// 添加好友请求消息类型
    ENUM_MSF_TYPE_ADD_FRIEND_RESPOND,// 添加好友响应消息类型
    ENUM_MSF_TYPE_ADD_FRIEND_AGREE_REQUEST,// 同意添加好友请求消息类型
    ENUM_MSF_TYPE_ADD_FRIEND_AGREE_RESPOND,// 同意添加好友响应消息类型
    ENUM_MSF_TYPE_FLUSH_FRIEND_REQUEST,// 刷新好友请求消息类型
    ENUM_MSF_TYPE_FLUSH_FRIEND_RESPOND,// 刷新好友响应消息类型
    ENUM_MSF_TYPE_DEL_FRIEND_REQUEST,// 删除好友请求消息类型
    ENUM_MSF_TYPE_DEL_FRIEND_RESPOND,// 删除好友响应消息类型
    ENUM_MSF_TYPE_CHAT_REQUEST,// 聊天请求消息类型
    ENUM_MSF_TYPE_CHAT_RESPOND,// 聊天响应消息类型
    ENUM_MSF_TYPE_MKDIR_REQUEST,// 创建文件夹请求消息类型
    ENUM_MSF_TYPE_MKDIR_RESPOND,// 创建文件夹响应消息类型
    ENUM_MSF_TYPE_FLUSH_FILE_REQUEST,// 刷新文件请求消息类型
    ENUM_MSF_TYPE_FLUSH_FILE_RESPOND,// 刷新文件响应消息类型
    ENUM_MSF_TYPE_MOVE_FILE_REQUEST,// 移动文件请求消息类型
    ENUM_MSF_TYPE_MOVE_FILE_RESPOND,// 移动文件响应消息类型
    ENUM_MSF_TYPE_RMDIR_REQUEST,// 删除文件夹请求消息类型
    ENUM_MSF_TYPE_RMDIR_RESPOND,// 删除文件夹响应消息类型
    ENUM_MSF_TYPE_REMOVE_FILE_REQUEST,// 删除文件请求消息类型
    ENUM_MSF_TYPE_REMOVE_FILE_RESPOND,// 删除文件响应消息类型
    ENUM_MSF_TYPE_UPLOAD_FILE_REQUEST,// 上传文件请求消息类型
    ENUM_MSF_TYPE_UPLOAD_FILE_RESPOND,// 上传文件响应消息类型
    ENUM_MSF_TYPE_UPLOAD_FILE_DATA_REQUEST,// 上传文件数据请求消息类型
    ENUM_MSF_TYPE_UPLOAD_FILE_DATA_RESPOND,// 上传文件数据响应消息类型
    ENUM_MSF_TYPE_SHARE_FILE_REQUEST,// 分享文件请求消息类型
    ENUM_MSF_TYPE_SHARE_FILE_RESPOND,// 分享文件响应消息类型
    ENUM_MSF_TYPE_SHARE_FILE_AGREE_REQUEST,// 同意分享文件请求消息类型
    ENUM_MSF_TYPE_SHARE_FILE_AGREE_RESPOND,// 同意分享文件响应消息类型
    ENUM_MSF_TYPE_MAX=0x00fffffff,
};
struct PDU//协议数据单元（Protocol Data Unit）结构体，定义通信数据的格式
{
    uint uiDPULen;//协议总长度
    uint uiMsgLen;//实际消息长度
    uint uiType;//消息类型
    char caData[64];//参数
    char caMsg[];//柔性数组（不占用结构体固定大小），实际消息
};
struct FileInfo{
    char caName[32];
    int iType;
};
PDU* mkPDU(uint uiMsgLen=0);
#endif // PROTOCOL_H
