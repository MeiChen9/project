#include "client.h"
#include "uploader.h"

#include "index.h"
#include "ui_file.h"
#include "file.h"
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>

File::File(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::File)
{
    ui->setupUi(this);
    clickedName="当前目录下";
    connect(ui->listWidget, &QListWidget::itemDoubleClicked,
                this, &File::onListWidgetItemDoubleClicked);
    m_strUserPath=QString("%1/%2").arg(Client::getInstance().m_strRootPath).arg(Client::getInstance().loginName);
    m_strCurPath=m_strUserPath;
    qDebug()<<"m_strUserPath:"<<m_strUserPath;
    qDebug()<<"m_strCurPath:"<<m_strCurPath;
    flushFile();
    m_pshareFile=new ShareFile;
    m_pshareFile->hide();
}

File::~File()
{
    delete ui;
    delete m_pshareFile;
}

void File::flushFile()
{
    PDU* pdu=mkPDU(m_strCurPath.toStdString().size()+1);
    pdu->uiType=ENUM_MSF_TYPE_FLUSH_FILE_REQUEST;
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}



void File::upDateFileList(QList<FileInfo *> pFileList)
{
    foreach(FileInfo * pFileInfo,m_pFileList)delete pFileInfo;
    m_pFileList=pFileList;
    ui->listWidget->clear();
    foreach(FileInfo * pFileInfo,pFileList){//创建指针遍历列表
       QListWidgetItem* pItem =  new QListWidgetItem;
       if(pFileInfo->iType==0){
           pItem->setIcon(QIcon(QPixmap(":/dir.png")));
       }else if(pFileInfo->iType==1){
           pItem->setIcon(QIcon(QPixmap(":/file.png")));
       }
           pItem->setText(pFileInfo->caName);
       ui->listWidget->addItem(pItem);
    }
}

void File::uploadError(QString strError)
{
    QMessageBox::warning(this,"提示",strError);
}

void File::on_mkDir_PB_clicked()
{
    QString strNewDir = QInputDialog::getText(this,"提示","新建文件夹名");
    if(strNewDir.isEmpty())
    {
        return;
    }
    if(strNewDir.toStdString().size()==0||strNewDir.toStdString().size()>32)
    {
        QMessageBox::information(this,"提示","文件夹名长度非法");
        return;
    }

    PDU* pdu=mkPDU(m_strCurPath.toStdString().size()+1);
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    pdu->uiType=ENUM_MSF_TYPE_MKDIR_REQUEST;
    memcpy(pdu->caData,strNewDir.toStdString().c_str(),32);
    Client::getInstance().sendMsg(pdu);
}


void File::on_flushFile_PB_clicked()
{
   flushFile();
}

void File::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    foreach(FileInfo* pFileInfo,m_pFileList){
        if(item->text()==pFileInfo->caName&&pFileInfo->iType!=0)return;
    }
    m_strCurPath=m_strCurPath+"/"+item->text();
    flushFile();
}

void File::on_return_PB_clicked()
{
    if(m_strCurPath==m_strUserPath)return;
    int index=m_strCurPath.lastIndexOf('/');
    QString srcPath=m_strCurPath;
    m_strCurPath.remove(index,m_strCurPath.size()-index);
    if(m_strCurPath==srcPath)clickedName="原目录下";
    if(m_strCurPath==m_strUserPath)clickedName="根目录下";
    flushFile();
}

void File::on_mvFile_PB_clicked()
{
    if(ui->mvFile_PB->text()=="移动文件"){//第一次点击移动文件时
        QListWidgetItem* pItem=ui->listWidget->currentItem();
        if(pItem==NULL)return;
        QMessageBox::information(this,"移动文件","请选择要移动到的目录");
        ui->mvFile_PB->setText("确认/取消");
        m_strMvName=pItem->text();
        m_strMvPath=m_strCurPath;
        return;
    }
    ui->mvFile_PB->setText("移动文件");//点击确认/取消时就改回去
    QListWidgetItem* pItem=ui->listWidget->currentItem();
    QString strTarPath,userPath;
    if(pItem==NULL){
        strTarPath=m_strCurPath;
        userPath=clickedName;
    }else{
            if(pItem->text()==m_strMvName){
                QMessageBox::warning(this,"提示","亲，不要自己移动到自己哦！");
                return;
            }
            strTarPath=m_strCurPath+"/"+pItem->text();
            userPath=pItem->text();
            foreach(FileInfo* pFileInfo,m_pFileList){
                if(pItem->text()==pFileInfo->caName&&pFileInfo->iType!=0){
                    strTarPath=m_strCurPath;
                    userPath=clickedName;
                    break;
                }
            }
        }
        qDebug()<<"strTarPath"<<strTarPath;
        int ret=QMessageBox::information(this,"移动文件",QString("是否移动到\n%1?").arg(userPath),"确认","取消");
        if(ret!=0)return;
        strTarPath=strTarPath+"/"+m_strMvName;
        QString strSrcPath=m_strMvPath+"/"+m_strMvName;
        int iSrcPathLen=strSrcPath.toStdString().size();
        int iTarPathLen=strTarPath.toStdString().size();
        qDebug()<<"iSrcPathLen:"<<iSrcPathLen<<"iTarPathLen:"<<iTarPathLen;
        PDU* pdu=mkPDU(iSrcPathLen+iTarPathLen);
        pdu->uiType=ENUM_MSF_TYPE_MOVE_FILE_REQUEST;
        memcpy(pdu->caData,&iSrcPathLen,sizeof(int));
        memcpy(pdu->caData+sizeof(int),&iTarPathLen,sizeof(int));
        memcpy(pdu->caMsg,strSrcPath.toStdString().c_str(),iSrcPathLen);
        memcpy(pdu->caMsg+iSrcPathLen,strTarPath.toStdString().c_str(),iTarPathLen);
        Client::getInstance().sendMsg(pdu);

}

void File::on_delDir_PB_clicked()
{
    QListWidgetItem* pItem=ui->listWidget->currentItem();
    int ret=QMessageBox::information(this,"删除文件夹",QString("是否删除文件夹\n%1?").arg(pItem->text()),"确认","取消");
    if(ret!=0)return;
    QString curDirPath=m_strCurPath+'/'+pItem->text();
    PDU* pdu=mkPDU(curDirPath.toStdString().size());
    memcpy(pdu->caMsg,curDirPath.toStdString().c_str(),curDirPath.toStdString().size());
    pdu->uiType=ENUM_MSF_TYPE_RMDIR_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void File::onListWidgetItemDoubleClicked(QListWidgetItem *item)
{
    if (!item) return;

        // 获取双击选项的名称
        clickedName = item->text();
        qDebug() << "双击进入的选项名称：" << clickedName;

}

void File::on_delFile_PB_clicked()
{
    QListWidgetItem* pItem=ui->listWidget->currentItem();
    int ret=QMessageBox::information(this,"删除文件夹",QString("是否删除文件夹\n%1?").arg(pItem->text()),"确认","取消");
    if(ret!=0)return;
    QString curDirPath=m_strCurPath+'/'+pItem->text();
    PDU* pdu=mkPDU(curDirPath.toStdString().size());
    memcpy(pdu->caMsg,curDirPath.toStdString().c_str(),curDirPath.toStdString().size());
    pdu->uiType=ENUM_MSF_TYPE_REMOVE_FILE_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void File::on_uploadFile_PB_clicked()
{
    uploadFilePath=QFileDialog::getOpenFileName();//返回路径
    qDebug()<<"uploadFilePath"<<uploadFilePath;
    if(uploadFilePath.toStdString().size()==0)return;
    int index=uploadFilePath.lastIndexOf("/");
    QString strFileName=uploadFilePath.right(uploadFilePath.size()-index-1);
    qDebug()<<"strFileName:"<<strFileName;
    QFile file(uploadFilePath);
    qint64 iFileSize=file.size();
    PDU* pdu=mkPDU(m_strCurPath.toStdString().size());
    pdu->uiType=ENUM_MSF_TYPE_UPLOAD_FILE_REQUEST;
    memcpy(pdu->caData,strFileName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,&iFileSize,sizeof (iFileSize));
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}

void File::uploadFile()
{
    Uploader* uploader=new Uploader(uploadFilePath);
    connect(uploader,&Uploader::errorMsgBox,this,&File::uploadError);
    connect(uploader,&Uploader::uploadPDU,&Client::getInstance(),&Client::sendMsg);
    uploader->start();
}

void File::on_shareFile_PB_clicked()
{
    QListWidgetItem* pItem=ui->listWidget->currentItem();
    if(pItem==NULL){
        QMessageBox::warning(this,"提示","亲，请选择想要分享的文件！");
        return;
    }
    m_strShareFileName=pItem->text();
    qDebug()<<"m_strShareFileName:"<<m_strShareFileName;
    if(m_pshareFile==NULL){
        qDebug()<<"m_pshareFile is null";
        return;
    }

    if(m_pshareFile->isHidden())m_pshareFile->show();
    qDebug()<<"m_pshareFile->show()";
    m_pshareFile->updateFriend_LW();
    qDebug()<<"m_pshareFile->updateFriend_LW()";
}
