#include "listitem.h"
#include "ui_listitem.h"

ListItem::ListItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ListItem)
    ,_like(false)
{
    ui->setupUi(this);
    //两次绑定click信号
}
ListItem::~ListItem()
{
    delete ui;
}

void ListItem::enterEvent(QEvent *event)
{
    (void)event;
    setStyleSheet("background-color:#EFEFEF");
}

void ListItem::leaveEvent(QEvent *event)
{
    (void)event;
    setStyleSheet("");
}

void ListItem::SetMusicName(const QString &name)
{
    ui->MusicName->setText(name);
}

void ListItem::SetSinger(const QString &singer)
{
    ui->SingerName->setText(singer);
}

void ListItem::SetAlbum(const QString &album)
{
    ui->AblumName->setText(album);
}

void ListItem::SetLikeIcon(bool flag)
{
    _like=flag;
    if(_like)
    {
        ui->Likebtn->setIcon(QIcon(":/images/like_2.png"));
    }else
    {
        ui->Likebtn->setIcon(QIcon(":/images/like_3.png"));
    }
}

void ListItem::SetHeightLight(bool islight)
{
    if(islight==true)
    {
        setStyleSheet("background-color:#D0E4FF; color:#000000;");
        QFont font=ui->MusicName->font();
        font.setBold(true);
        ui->MusicName->setFont(font);
        ui->SingerName->setFont(font);
        ui->AblumName->setFont(font);
    }else {
        setStyleSheet("");
        QFont font=ui->MusicName->font();
        font.setBold(false);
        ui->MusicName->setFont(font);
        ui->SingerName->setFont(font);
        ui->AblumName->setFont(font);
    }
}

void ListItem::on_Likebtn_clicked()
{
    _like=!_like;
    SetLikeIcon(_like);
    emit setlike(_like);
}

