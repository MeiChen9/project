#ifndef INDEX_H
#define INDEX_H


#include "friend.h"
#include "file.h"
#include <QWidget>

namespace Ui {
class Index;
}

class Index : public QWidget
{
    Q_OBJECT

public:

    ~Index();
    static Index& getInstance();
    Friend* getFriend();
    File* getFile();

private slots:
    void on_friend_PB_clicked();

    void on_on_pushButton_2_clicked();

private:
    Ui::Index *ui;
    explicit Index(QWidget *parent = nullptr);
    Index(const Index& instance)=delete;
    Index& operator=(const Index&)=delete;
};

#endif // INDEX_H
