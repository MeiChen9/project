#ifndef CLIENT_H
#define CLIENT_H

#include "protocol.h"
#include "msghandler.h"
#include <QWidget>
#include <QTcpSocket>
QT_BEGIN_NAMESPACE
namespace Ui { class Client; }
QT_END_NAMESPACE
class Msghandler;
class Client : public QWidget
{
    Q_OBJECT
public:
    QString loginName;
    ~Client();
    QByteArray buffer;
    void loadConfig();
    void showConnect();
    QString m_strIP;
    quint16 m_usPort;
    QString m_strRootPath;
    QTcpSocket socket;
    static Client& getInstance();
    PDU* readMsg();
    void handeMsg(PDU* pdu);
    void recvMsg();
    void sendMsg(PDU* pdu);
    Msghandler* mh;
    PDU* writeInformation(ENUM_MSF_TYPE enumType);
private slots:
    //void on_pushButton_clicked();

    void on_regist_PB_clicked();

    void on_login_PB_clicked();

private:
    Ui::Client *ui;
    Client(QWidget *parent = nullptr);
    Client(const Client& instance)=delete;
    Client& operator=(const Client&)=delete;
};
#endif // CLIENT_H
