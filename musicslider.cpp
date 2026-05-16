#include "musicslider.h"
#include "ui_musicslider.h"

MusicSlider::MusicSlider(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MusicSlider)
    ,_currentpos(0)
    ,_maxwidth(width())
{
    ui->setupUi(this);
    Updateslider();
}

MusicSlider::~MusicSlider()
{
    delete ui;
}

void MusicSlider::mousePressEvent(QMouseEvent *event)
{
    _currentpos=event->pos().x();
    Updateslider();
}

void MusicSlider::mouseMoveEvent(QMouseEvent *event)
{
    QRect rect=QRect(0,0,width(),height());
    QPoint pos=event->pos();
    if(rect.contains(pos)==false)
    {
        return;
    }
    if(event->buttons()==Qt::LeftButton)
    {
        _currentpos=event->pos().x();
        if(_currentpos<0)
        {
            _currentpos=0;
        }
        if(_currentpos>_maxwidth)
        {
            _currentpos=_maxwidth;
        }
        Updateslider();
    }
}

void MusicSlider::mouseReleaseEvent(QMouseEvent *event)
{
    _currentpos=event->pos().x();
    Updateslider();
    emit setmusicsliderposition((float)_currentpos/(float)_maxwidth);
}

void MusicSlider::Updateslider()
{
    //。。。。。。。。。qDebug()<<"_currentpos"<<_currentpos;
    _maxwidth=width();
    _currentpos=qBound(0,_currentpos,_maxwidth);
    ui->OutLine->setGeometry(ui->OutLine->x(),ui->OutLine->y(),_currentpos,ui->OutLine->height());
}

void MusicSlider::UpdateProgressBar(float pos)
{
    _currentpos=_maxwidth*pos;
    Updateslider();
}
