#include "operatedb.h"
#include <QSqlError>
#include <QSqlQuery>
OperateDB::OperateDB(QObject *parent) : QObject(parent)
{
    m_db=QSqlDatabase::addDatabase("QMYSQL");
}

OperateDB::~OperateDB()
{
    m_db.close();
}

void OperateDB::connect()
{
    m_db.setHostName("localhost");
    m_db.setPort(3306);//端口号
    m_db.setDatabaseName("mydb1011");//数据库名
    m_db.setUserName("root");
    m_db.setPassword("");
    if(m_db.open())
    {
        qDebug()<<"数据库连接成功";
    }else qDebug()<<"数据库连接失败"<<m_db.lastError().text();
}

OperateDB &OperateDB::getInstance()
{
    static OperateDB instance;
    return instance;
}

bool OperateDB::handeRegist(const char *caName, const char *caPwd)
{
    if(caName==NULL||caPwd==NULL)return false;
    QString sql=QString("select * from user_info where name='%1'").arg(caName);
    qDebug()<<"查询用户是否存在"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||q.next()){return false;}
    sql=QString("insert into user_info(name,pwd) values('%1','%2')").arg(caName).arg(caPwd);
    qDebug()<<"插入用户"<<sql;
    return  q.exec(sql);
}

int OperateDB::handeLogin(const char *caName, const char *caPwd)
{
    if(caName == NULL || caPwd == NULL || strlen(caName) == 0 || strlen(caPwd) == 0)return 1;
    QString sql=QString("select * from user_info where name='%1' and pwd='%2'").arg(caName).arg(caPwd);
    qDebug()<<"查询用户是否存在"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||!q.next()){return 2;}
    sql=QString("update user_info set online=1 where name='%1' and pwd='%2'").arg(caName).arg(caPwd);
    qDebug()<<"登录"<<sql;
    if(q.exec(sql))return  3;
    return  1;
}

void OperateDB::handeOfffline(const char *caName)
{
    if(caName == NULL|| strlen(caName) == 0)return;
    QString sql=QString("update user_info set online=0 where name='%1'").arg(caName);
    QSqlQuery q;
    if(q.exec(sql))qDebug()<<"退出登录成功";
    else{
        qDebug()<<"退出登录失败";
        return;
    }
}

int OperateDB::handeFind(const char *caName)
{
    QString sql=QString("select online from user_info where name='%1'").arg(caName);
    qDebug()<<"查询用户是否存在"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)){return 2;}//查找失败
    if(!q.next()){return 1;}//用户不存在
    qDebug()<<"查询用户是否在线"<<sql;
    if(q.value(0).toInt()==0)return 3;//用户不在线
    if(q.value(0).toInt()==1)return 4;//用户在线
    return -1;
}

QStringList OperateDB::handeOnlineUser()
{
    QStringList strOnlineUser;
    QString sql=QString("select name from user_info where online =1");
    QSqlQuery q;
    q.exec(sql);
    while(q.next())
    {
        strOnlineUser.append(q.value(0).toString());
    }
    return strOnlineUser;
}

int OperateDB::addFriend(QString curName, QString tarName)
{
    if(curName == NULL|| tarName == NULL)return -1;
    QString sql=QString("select * from friend where user_id in "
                        "(select id from user_info where name='%1' or name='%2')and "
                        "friend_id in (select id from user_info where name='%1' or name='%2')and "
                        "(user_id!=friend_id)").arg(curName).arg(tarName);
    qDebug()<<"查询是否已是好友"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||curName==tarName){
        return 2;
    }//添加自己为好友
    else if(q.next()){
        return -2;//已是好友
    }
    sql=QString("select online from user_info where name='%1'").arg(tarName);
    qDebug()<<"查询目标用户是否在线"<<sql;
    q.exec(sql);
    if(q.next()){
        return q.value(0).toInt();
    }

    return -1;
}

bool OperateDB::addFriendAgree(QString curName, QString tarName)
{
    QString sql=QString(R"(
                        insert into friend(user_id,friend_id)
                        select u1.id,u2.id from user_info u1,user_info u2
                        where u1.name='%1' and u2.name='%2'
                        )").arg(curName).arg(tarName);
    qDebug()<<"添加好友"<<sql;
    QSqlQuery q;
    return q.exec(sql);
}

QStringList OperateDB::handeFlushFriend(const char *caName)
{
    QStringList strFlushFriend;
    if(caName==NULL)return strFlushFriend;
    QString sql=QString(R"(
                        select name from user_info where (id in
                        (select user_id from friend join user_info on friend_id=user_info.id where name='%1')
                        or id in
                        (
                        select friend_id from friend join user_info on user_id=user_info.id where name='%1'))
                        and online=1;
                        )").arg(caName);
    QSqlQuery q;
    q.exec(sql);
    qDebug()<<"刷新好友"<<sql;
    while(q.next())
    {
        strFlushFriend.append(q.value(0).toString());
    }
    return strFlushFriend;
}

bool OperateDB::delFriend(QString curName, QString tarName)
{
    if(curName == NULL|| tarName == NULL)return 0;
    QString sql=QString("select * from friend where user_id in "
                        "(select id from user_info where name='%1' or name='%2')and "
                        "friend_id in (select id from user_info where name='%1' or name='%2')and "
                        "(user_id!=friend_id)").arg(curName).arg(tarName);
    qDebug()<<"查询是否已是好友"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||!q.next()){
        return 0;
    }//不是好友

    sql=QString(R"(
                delete from friend where user_id in
                (select id from user_info where name='%1' or name='%2')and
                friend_id in (select id from user_info where name='%1' or name='%2')and
                (user_id!=friend_id);
                )").arg(curName).arg(tarName);
    qDebug()<<"删除好友"<<sql;
    return q.exec(sql);
}
