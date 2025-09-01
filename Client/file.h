#ifndef FILE_H
#define FILE_H

#include "protocol.h"
#include "sharefile.h"

#include <QListWidget>
#include <QWidget>

namespace Ui {
class File;
}

class File : public QWidget
{
    Q_OBJECT

public:
    explicit File(QWidget *parent = nullptr);
    ~File();
    QString m_strUserPath;
    QString m_strCurPath;
    QString m_strMvName;
    QString m_strMvPath;
    QString clickedName;
    QString uploadFilePath;
    void flushFile();
    void uploadFile();
    void upDateFileList(QList<FileInfo*>pFileList);
    QList<FileInfo*>m_pFileList;
    ShareFile* m_pshareFile;
    QString m_strShareFileName;

public slots:
    void uploadError(QString strError);

private slots:
    void on_mkDir_PB_clicked();

    void on_flushFile_PB_clicked();

    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

    void on_return_PB_clicked();

    void on_mvFile_PB_clicked();

    void on_delDir_PB_clicked();
    // 列表项双击事件（声明）
    void onListWidgetItemDoubleClicked(QListWidgetItem *item);

    void on_delFile_PB_clicked();

    void on_uploadFile_PB_clicked();

    void on_shareFile_PB_clicked();

private:
    Ui::File *ui;
};

#endif // FILE_H
