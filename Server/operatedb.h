#ifndef OPERATEDB_H
#define OPERATEDB_H
#include <QDebug>
#include <QObject>
#include <QSqlDatabase>

class OperateDB : public QObject
{
    Q_OBJECT
public:

    QSqlDatabase m_db;
    ~OperateDB();
    void connect();
    static OperateDB& getInstance();
    bool handeRegist(const char *caName, const char *caPwd);
    int handeLogin(const char *caName, const char *caPwd);
    void handeOfffline(const char *caName);
    int handeFind(const char *caName);
    QStringList handeOnlineUser();
    int addFriend(QString curName,QString tarName);
    bool addFriendAgree(QString curName,QString tarName);
    QStringList handeFlushFriend(const char *caName);
    bool delFriend(QString curName,QString tarName);
signals:
private:
    explicit OperateDB(QObject *parent = nullptr);
    OperateDB(const OperateDB& instance)=delete;
    OperateDB& operator=(const OperateDB&)=delete;

};

#endif // OPERATEDB_H
