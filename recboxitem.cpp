#include "recboxitem.h"
#include "ui_recboxitem.h"

RecBoxItem::RecBoxItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RecBoxItem)
{
    ui->setupUi(this);
    ui->MusicImage->installEventFilter(this);
}

RecBoxItem::~RecBoxItem()
{
    delete ui;
}

bool RecBoxItem::eventFilter(QObject *watched, QEvent *event)
{
    if(watched==ui->MusicImage)
    {
        int imagewidth=ui->MusicImage->width();
        int imageheight=ui->MusicImage->height();
        if(event->type()==QEvent::Enter)
        {
            QPropertyAnimation *animation=new QPropertyAnimation(ui->MusicImage,"geometry");
            animation->setDuration(100);
            animation->setKeyValueAt(0,QRect(9,9,imagewidth,imageheight));
            animation->setKeyValueAt(1,QRect(9,0,imagewidth,imageheight));
            animation->start();
            connect(animation,&QPropertyAnimation::finished,this,[=](){
                delete animation;
                qDebug()<<"delete success";
            });
            return true;
        }else if(event->type()==QEvent::Leave)
        {
            QPropertyAnimation *animation=new QPropertyAnimation(ui->MusicImage,"geometry");
            animation->setDuration(100);
            animation->setKeyValueAt(0,QRect(9,0,imagewidth,imageheight));
            animation->setKeyValueAt(1,QRect(9,9,imagewidth,imageheight));
            animation->start();
            connect(animation,&QPropertyAnimation::finished,this,[=](){
                delete animation;
                qDebug()<<"delete success";
            });
            return true;
        }
    }
    return QObject::eventFilter(watched,event);
}

void RecBoxItem::SetImage(const QString &path)
{
    QString imagestyle="border-image:url("+path+");";
    ui->RecImages->setStyleSheet(imagestyle);
}

void RecBoxItem::SetText(const QString &content)
{
    ui->RecText->setText(content);
}
