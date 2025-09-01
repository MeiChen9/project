#ifndef SERVER_H
#define SERVER_H

#include <QWidget>

#include <QtNetwork/QTcpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class Server; }
QT_END_NAMESPACE

class Server : public QWidget
{
    Q_OBJECT

public:

    ~Server();
    void loadConfig();
    QString m_strIP;
    quint16 m_usPort;
    QTcpSocket socket;
    QString m_strRootPath;//用户文件路径
    static Server& getInstance();

private:
    Server(QWidget *parent = nullptr);
    Server(const Server& instance)=delete;
    Server& operator=(const Server&)=delete;
    Ui::Server *ui;
};
#endif // SERVER_H
