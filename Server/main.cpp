#include "mytcpserver.h"
#include "server.h"
#include "operatedb.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MyTcpServer::getInstance();
    Server::getInstance();
    OperateDB::getInstance().connect();
    return a.exec();
}
