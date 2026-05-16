#include "commonpage.h"
#include"listitem.h"
#include "ui_commonpage.h"

CommonPage::CommonPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CommonPage)
{
    ui->setupUi(this);
    ui->MusicList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connect(ui->Playbtn,&QPushButton::clicked,this,[=](){
        emit playall(_type);
    });
    connect(ui->MusicList,&QListWidget::doubleClicked,this,[=](const QModelIndex& index){
        emit playbyindex(this,index.row());
    });
}

CommonPage::~CommonPage()
{
    delete ui;
}

void CommonPage::SetCommonPageUi(const QString &text, const QString &path)
{
    //设置标题
    ui->PageTitle->setText(text);
    //设置图片和图片自适应
    ui->Image->setPixmap(QPixmap(path));
    ui->Image->setScaledContents(true);
}

void CommonPage::SetMusicListTpye(PageType type)
{
    _type=type;
}

void CommonPage::AddMusicForUuid(MusicList &list)
{
    _musiclistofpage.clear();
    for(auto music:list)
    {
        switch (_type) {
        case LOCAL_PAGE:
            _musiclistofpage.push_back(music.GetMusicId());
            break;
        case LIKE_PAGE:
            if(music.Like()==true)
            {
            _musiclistofpage.push_back(music.GetMusicId());
            }
            break;
        case RECENT_PAGE:
            if(music.History()==true)
            {
            _musiclistofpage.push_back(music.GetMusicId());
            }
            break;
        default:
            break;
        }
    }
}

void CommonPage::ReFresh(MusicList &list)
{
    ui->MusicList->clear();
    AddMusicForUuid(list);
    for(auto musicid:_musiclistofpage)
    {

         auto e=list.FindMusicByUuid(musicid);
        if(e==list.end())
        {
             continue;
        }
        qDebug()<<"1";
        qDebug()<<e->Like();
        ListItem* item=new ListItem(this);
        item->SetMusicName(e->GetMusicName());
        item->SetAlbum(e->GetAblum());
        item->SetSinger(e->GetSinger());
        item->SetLikeIcon(e->Like());
        \
        QListWidgetItem* widgetitem=new QListWidgetItem(ui->MusicList);
        widgetitem->setSizeHint(QSize(item->width(),item->height()));
        ui->MusicList->setItemWidget(widgetitem,item);

        connect(item,&ListItem::setlike,this,[=](bool like){
            emit UpdataLike(like,e->GetMusicId());
        });
    }
    _item=nullptr;
    //updata();
    repaint();
}

void CommonPage::AddMusicToPlayer(MusicList &list, QList<QUrl> &playlist)
{
    for(auto music:list)
    {
        switch (_type) {
        case LOCAL_PAGE:
        {
            qDebug()<<"addlocal sucess";
            playlist.push_back(music.GetMusicUlr());
            break;
        }
        case LIKE_PAGE:
        {
            if(music.Like())
            {
                qDebug()<<"addlike sucess";
                playlist.push_back(music.GetMusicUlr());
            }
            break;
        }
        case RECENT_PAGE:
        {
            if(music.History())
            {
                qDebug()<<"addcurrent sucess";
                playlist.push_back(music.GetMusicUlr());
            }
            break;
        }
        default:
            qDebug()<<"playerlist error";
            break;
        }
    }
}

QString CommonPage::GetMusicByindex(int index)
{
    if(index>=_musiclistofpage.size())
    {
        qDebug()<<"无此歌曲";
            return" ";
    }
    return _musiclistofpage[index];
}

void CommonPage::SetLight(int index)
{
    ClearLight();
    QListWidgetItem* listitem=ui->MusicList->item(index);
    if(!listitem)
    {
        return;
    }
    ListItem* item=qobject_cast<ListItem*>(ui->MusicList->itemWidget(listitem));
    if(item)
    {
        item->SetHeightLight(true);
        _item=item;
    }
}

void CommonPage::ClearLight()
{
    if(_item)
    {
        _item->SetHeightLight(false);
        _item=nullptr;
    }
}

void CommonPage::SetImageLable(QPixmap pixmap)
{
    ui->Image->setPixmap(pixmap);
    ui->Image->setScaledContents(true);
}

