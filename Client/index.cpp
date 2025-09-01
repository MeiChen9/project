#include "index.h"
#include "ui_index.h"

Index::Index(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Index)
{
    ui->setupUi(this);
}

Index::~Index()
{
    delete ui;
}

Index &Index::getInstance()
{
    static Index instance ;
    return instance;
}

Friend *Index::getFriend()
{
    return ui->FriendPage;
}

File *Index::getFile()
{
    return ui->FilePage;
}


void Index::on_friend_PB_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void Index::on_on_pushButton_2_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}
