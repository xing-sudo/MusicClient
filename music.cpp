#include "music.h"
#include "ui_music.h"

Music::Music(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Music)
    ,_currentplay(-1)
{
    ui->setupUi(this);
    initUi();
    initPlayer();
    connectSignalAndSlots();
    initSQLite();
    initMusicList();
    //clearDB();
}

Music::~Music()
{
    delete ui;
}

void Music::initUi()
{
    icon=new QSystemTrayIcon(this);
    icon->setIcon(QIcon(":/images/tubiao.png"));
    QMenu* menu=new QMenu(this);
    menu->addAction("还原",this,&QWidget::showNormal);
    menu->addSeparator();
    menu->addAction("退出",this,&Music::quitclient);
    icon->setContextMenu(menu);
    icon->show();
    //设置无边框
    setWindowFlag(Qt::WindowType::FramelessWindowHint);
    // 设置窗口背景透明
     this->setAttribute(Qt::WA_TranslucentBackground);
    // 给窗口设置阴影效果
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect (this);
    shadowEffect->setOffset (0 ,0 );           // 设置阴影偏移
    shadowEffect->setColor ("#000000");      // 设置阴影颜色：黑色
    shadowEffect->setBlurRadius (10);        // 设置阴影的模糊半径
    this->setGraphicsEffect(shadowEffect);

    //设置Btform
    ui->Recommend->SetIconAndContent(":/images/rec.png","推荐",1);
    ui->Museum->SetIconAndContent(":/images/music.png","音乐馆",2);
    ui->Audio->SetIconAndContent(":/images/radio.png","电台",3);
    ui->LikeMusic->SetIconAndContent(":/images/like.png","我喜欢",4);
    ui->LocalMusic->SetIconAndContent(":/images/local.png","本地音乐",5);
    ui->RecentMusic->SetIconAndContent(":/images/rec.png","最近播放",6);
    //设置默认的Btform和默认界面
    ui->LocalMusic->ShowAnimation();
    ui->stackedWidget->setCurrentIndex(4);
    _currentpage=ui->LocalPage;
    //设置推荐页面轮播图的行数和json数组
    srand(time(NULL));
    ui->RecMusicBox->InitRecBoxItem(randomPicture(),1);
    ui->SupplyMusicBox->InitRecBoxItem(randomPicture(),2);
    //
    _volumntool=new VolumnTool(this);
    //
    ui->LikePage->SetCommonPageUi("我喜欢",":/images/ilikebg.png");
    ui->LocalPage->SetCommonPageUi("本地音乐",":/images/localbg.png");
    ui->RecentPage->SetCommonPageUi("最近播放",":/images/recentbg.png");

    //
    ui->Start->setIcon(QIcon(":/images/play_2.png"));
    ui->Mode->setIcon(QIcon(":/images/shuffle_2.png"));
    //

    _lrcpage=new Lyrics(this);
    _lrcpage->hide();
    _lrcanimation=new QPropertyAnimation(_lrcpage,"geometry",this);
    _lrcanimation->setDuration(250);
    _lrcanimation->setStartValue(QRect(10,10+_lrcpage->height(),_lrcpage->width(),_lrcpage->height()));
    _lrcanimation->setEndValue(QRect(10,10,_lrcpage->width(),_lrcpage->height()));
}

QJsonArray Music::randomPicture()
{
    QVector<QString> images;
    images<<"001.png"<<"003.png"<<"004.png"<<"005.png"<<"006.png"
           <<"007.png"<<"008.png"<<"009.png"<<"010.png"<<"011.png"
           <<"012.png"<<"013.png"<<"014.png"<<"015.png"<<"016.png"
           <<"017.png"<<"018.png"<<"019.png"<<"020.png"<<"021.png"
           <<"022.png"<<"023.png"<<"024.png" <<"025.png"<<"026.png"
           <<"027.png"<<"028.png"<<"029.png"<<"030.png" <<"031.png"
           <<"032.png"<<"033.png"<<"034.png"<<"035.png"<<"036.png"
           <<"037.png"<<"038.png"<<"039.png"<<"040.png";
    std::shuffle(images.begin(), images.end(), std::mt19937{std::random_device{}()});
    QJsonArray array;
    for(int i=0;i<images.size();i++)
    {
        QJsonObject obj;
        obj.insert("path",":/images/rec/"+images[i]);
        QString text=QString("推荐-%1").arg(i,3,10,QChar('0'));
        obj.insert("text",text);
        array.append(obj);
    }
    return array;
}

void Music::connectSignalAndSlots()
{
    connect(ui->Museum,&BtForm::click,this,&Music::onBtFormClick);
    connect(ui->Recommend,&BtForm::click,this,&Music::onBtFormClick);
    connect(ui->Audio,&BtForm::click,this,&Music::onBtFormClick);
    connect(ui->LocalMusic,&BtForm::click,this,&Music::onBtFormClick);
    connect(ui->LikeMusic,&BtForm::click,this,&Music::onBtFormClick);
    connect(ui->RecentMusic,&BtForm::click,this,&Music::onBtFormClick);

    connect(ui->LikePage,&CommonPage::UpdataLike,this,&Music::onUpdataMusic);
    connect(ui->LocalPage,&CommonPage::UpdataLike,this,&Music::onUpdataMusic);
    connect(ui->RecentPage,&CommonPage::UpdataLike,this,&Music::onUpdataMusic);

    connect(ui->Start,&QPushButton::clicked,this, &Music::onPlayCliked);
    connect(_player,&QMediaPlayer::playbackStateChanged,this,&Music::onPlayStateChanged);
    connect(_player,&QMediaPlayer::mediaStatusChanged,this,&Music::onMusicEnd);
    connect(ui->Next,&QPushButton::clicked,this,&Music::onNextClicked);
    connect(ui->Last,&QPushButton::clicked,this,&Music::onLastClicked);
    connect(ui->Mode,&QPushButton::clicked,this,&Music::SetPlayMode);
    connect(ui->LikePage,&CommonPage::playall,this,&Music::onPlayAll);
    connect(ui->LocalPage,&CommonPage::playall,this,&Music::onPlayAll);
    connect(ui->RecentPage,&CommonPage::playall,this,&Music::onPlayAll);
    connect(ui->LikePage,&CommonPage::playbyindex,this,&Music::PlayMusicByIndex);
    connect(ui->LocalPage,&CommonPage::playbyindex,this,&Music::PlayMusicByIndex);
    connect(ui->RecentPage,&CommonPage::playbyindex,this,&Music::PlayMusicByIndex);
    connect(this,&Music::indexchanged,this,&Music::onCurrentMusicChanged);
    connect(this,&Music::indexchanged,this,&Music::UpdateHeightLight);
    connect(_volumntool,&VolumnTool::setsilence,this,&Music::SetMusicSilence);
    connect(_volumntool,&VolumnTool::setvolumeratio,this,&Music::SetVolumeRation);
    connect(_player,&QMediaPlayer::durationChanged,this,&Music::onDurationchange);
    connect(_player,&QMediaPlayer::positionChanged,this,&Music::onPositionChange);
    connect(ui->ProcesBar,&MusicSlider::setmusicsliderposition,this,&Music::onMusicSliderChanged);
    connect(_player,&QMediaPlayer::metaDataChanged,this,&Music::onMusicMetachanged);

    connect(ui->Lyrics,&QPushButton::clicked,this,&Music::onLrcClick);
}

void Music::quitclient()
{
    _musiclist.WriteToDB();
    _sqlite.close();
    icon->hide();
    qApp->quit();
}

void Music::onUpdataMusic(bool like, QString id)
{
    auto e=_musiclist.FindMusicByUuid(id);
    if(e!=_musiclist.end())
    {
    e->IsLike(like);
    }
    ui->LikePage->ReFresh(_musiclist);
    ui->LocalPage->ReFresh(_musiclist);
    ui->RecentPage->ReFresh(_musiclist);
}

void Music::initPlayer()
{
    _player=new QMediaPlayer(this);
    _output=new QAudioOutput(this);
    _player->setAudioOutput(_output);
    _output->setVolume(0.2);
    _mode=CIRCULATE;
}

void Music::SetPlayMode()
{
    switch(_mode)
    {
    case CIRCULATE:
        ui->Mode->setIcon(QIcon(":/images/shuffle_2.png"));
        ui->Mode->setToolTip("随机播放");
        _mode=SHUFFLE;
        break;
    case SHUFFLE:
        ui->Mode->setIcon(QIcon(":/images/single_play.png"));
        ui->Mode->setToolTip("单曲循环");
        _mode=ONLYCIRCULATE;
        break;
    case ONLYCIRCULATE:
        ui->Mode->setIcon(QIcon(":/images/order_play.png"));
        ui->Mode->setToolTip("列表循环");
        _mode=CIRCULATE;
        break;
    }
}


void Music::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons()==Qt::LeftButton&&isdrag)
    {
        move(event->globalPosition().toPoint()-dragPos);
            return;
    }
    QWidget::mouseMoveEvent(event);
}

void Music::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton)
    {
        isdrag=true;
        dragPos=event->globalPosition().toPoint()-frameGeometry().topLeft();
        return;
    }
    QWidget::mousePressEvent(event);
}

void Music::onBtFormClick(int id)
{
    QList<BtForm*> childrens=this->findChildren<BtForm*>();
    for(auto child:childrens)
    {
        if(id !=child->getId())
        {
            child->CleanBackground();
            child->StopAnimation();
            child->HideAll();
        }
    }
    ui->stackedWidget->setCurrentIndex(id-1);

    isdrag=false;
}

void Music::on_Quit_clicked()
{
    hide();
}

void Music::on_Volumn_clicked()
{
    QPoint point=ui->Volumn->mapToGlobal(QPoint(0,0));
    QPoint lefttop=point-QPoint(_volumntool->width()/2,_volumntool->height());
    lefttop.setX(lefttop.x()+15);
    lefttop.setY(lefttop.y()+30);
    _volumntool->move(lefttop);
    _volumntool->show();
}


void Music::on_AddLocal_clicked()
{
    qDebug()<<"clicked add";
    QFileDialog dialog(this);
    dialog.setWindowTitle("添加本地音乐");
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setFileMode(QFileDialog::ExistingFiles);
    QStringList mimelist;
    mimelist<<"application/octet-stream";
    dialog.setMimeTypeFilters(mimelist);
    QDir dir (QDir::currentPath());
    dir.cdUp();
    dir.cdUp();
    dir.cdUp();
    QString path=dir.path()+"/music/";
    dialog.setDirectory(path);
    if(dialog.exec()==QFileDialog::Accepted)
    {
        qDebug()<<"accept";
        ui->stackedWidget->setCurrentIndex(4);
        QList<QUrl> url=dialog.selectedUrls();
        if(url.isEmpty()==false)
        {
            qDebug()<<"true";
        }
        _musiclist.AddMusicByUrl(url);
        ui->LocalPage->ReFresh(_musiclist);
    }
}

void Music::onPlayCliked()
{
    qDebug()<<"play clicked";
    if(_player->playbackState()==QMediaPlayer::PlayingState)
    {
        _player->pause();
    }else if(_player->playbackState()==QMediaPlayer::PausedState)
    {
        _player->play();
    }else if(_player->playbackState()==QMediaPlayer::StoppedState)
    {
        _player->play();
    }
}

void Music::onPlayStateChanged()
{
    qDebug()<<"play change";
    if(_player->playbackState()==QMediaPlayer::PlayingState)
    {
        ui->Start->setIcon(QIcon(":/images/play_on.png"));
    }else
    {
        ui->Start->setIcon(QIcon(":/images/play3.png"));
    }
}

void Music::onLastClicked()
{
    if(_playlist.isEmpty())
    {
        return;
    }
    int last=_currentplay-1;
    if(last<0)
    {
        last=_playlist.size()-1;
    }
    _currentplay=last;
    emit indexchanged(_currentplay);
    _player->setSource(_playlist.at(_currentplay));
    _player->play();
}

void Music::onNextClicked()
{
    if(_playlist.isEmpty())return;
    int next=_currentplay;
    switch (_mode) {
    case CIRCULATE:
        next=(next+1)%_playlist.size();
        break;
    case ONLYCIRCULATE:
        if(_currentplay<0||_currentplay>=_playlist.size())
        {
            _currentplay=0;
        }
        _player->setSource(_playlist.at(_currentplay));
        _player->play();
        return;
    case SHUFFLE:
        if(_playlist.size()==1)
        {
            next=0;
        }else{
        do{
        next=QRandomGenerator::global()->bounded(_playlist.size());
            }while (next==_currentplay);
        }
        break;
    default:
        qDebug()<<"error mode ";
        return;
    }

    _currentplay=next;
    emit indexchanged(_currentplay);
    _player->setSource(_playlist.at(_currentplay));
    _player->play();
}

void Music::onPlayAll(PageType tp)
{
    switch (tp) {
    case LIKE_PAGE:
        qDebug()<<"like playall click";
        PlayAllOfCommpage(ui->LikePage,0);
        break;
    case LOCAL_PAGE:
        qDebug()<<"local playall click";
        PlayAllOfCommpage(ui->LocalPage,0);
        break;
    case RECENT_PAGE:
        qDebug()<<"recent playall click";
        PlayAllOfCommpage(ui->RecentPage,0);
        break;
    default:
        qDebug()<<"onplayall error";
        break;
    }
}

void Music::onCurrentMusicChanged(int index)
{
    const QString& musicid=_currentpage->GetMusicByindex(index);
    auto it=_musiclist.FindMusicByUuid(musicid);
    if(it!=_musiclist.end())
    {
        it->IsHistory(true);
    }
    ui->RecentPage->ReFresh(_musiclist);
}



void Music::onMusicEnd(QMediaPlayer::MediaStatus status)
{
    if(status==QMediaPlayer::EndOfMedia)
    {
        onNextClicked();
    }
}

void Music::onDurationchange(qint64 duration)
{
    ui->TotalTime->setText(QString("%1:%2").arg(duration/1000/60,2,10,QChar('0')).arg(duration/1000%60,2,10,QChar('0')));
    _totaltime=duration;
}

void Music::onPositionChange(qint64 position)
{
    ui->CurrentTime->setText(QString("%1:%2").arg(position/1000/60,2,10,QChar('0')).arg(position/1000%60,2,10,QChar('0')));
    ui->ProcesBar->UpdateProgressBar((float)position/(float)_totaltime);
    if(!_playlist.isEmpty())
    {
        _lrcpage->ShowLrc(position);
    }
}

void Music::onMusicSliderChanged(float value)
{
    qint64 duration=(qint64)(_totaltime*value);
    ui->CurrentTime->setText(QString("%1:%2").arg(duration/1000/60,2,10,QChar('0')).arg(duration/1000%60,2,10,QChar('0')));
    _player->setPosition(duration);
}

void Music::onMusicMetachanged()
{
    QString singer=_player->metaData().stringValue(QMediaMetaData::Author);
    QString musicname=_player->metaData().stringValue(QMediaMetaData::Title);
    if(musicname.isEmpty()||singer.isEmpty())
    {
        auto it=_musiclist.FindMusicByUuid(_currentpage->GetMusicByindex(_currentplay));
        if(it!=_musiclist.end())
        {
            musicname=it->GetMusicName();
            singer=it->GetSinger();
        }
    }
    ui->Musicphoto->clear();
    ui->MusicName->setText(musicname);
    ui->Singer->setText(singer);
    _lrcpage->SetMusicName(musicname);
    _lrcpage->SetSinger(singer);
    QVariant coverimage=_player->metaData().value(QMediaMetaData::ThumbnailImage);
    if(coverimage.isValid())
    {
        QImage image=coverimage.value<QImage>();
        ui->Musicphoto->setPixmap(QPixmap::fromImage(image));
        ui->Musicphoto->setScaledContents(true);
        _currentpage->SetImageLable(QPixmap::fromImage(image));
    }

    QString musicid=_currentpage->GetMusicByindex(_currentplay);
    auto it =_musiclist.FindMusicByUuid(musicid);
    if(it!=_musiclist.end())
    {
        _lrcpage->ParseLrc(it->GetLrcFile());
    }
}

void Music::onLrcClick()
{
    _lrcpage->show();
    _lrcanimation->start();
}

void Music::PlayAllOfCommpage(CommonPage *commonpage, int index)
{
    /*if(_playlist.isEmpty())
    {
        qDebug()<<"playlist empty";
        return;
    }*/
    _currentpage=commonpage;
    _playlist.clear();
    commonpage->AddMusicToPlayer(_musiclist,_playlist);
    _currentplay=index;
    emit indexchanged(_currentplay);
    _player->setSource(_playlist.at(_currentplay));
    _player->play();
}

void Music::PlayMusicByIndex(CommonPage *page, int index)
{
    PlayAllOfCommpage(page,index);
}

void Music::UpdateHeightLight(int index)
{
    if(_currentpage==nullptr)
    {
        return;
    }
    if(index>=0&&index<_playlist.size())
    {
        _currentpage->SetLight(index);
    }else
    {
        _currentpage->ClearLight();
    }
}

void Music::SetMusicSilence(bool enable)
{
    _output->setMuted(enable);
}

void Music::SetVolumeRation(float ration)
{
    _output->setVolume(ration);
    qreal volume=_output->volume();
    qDebug()<<"当前音量："<<volume;
}

void Music::initSQLite()
{
    _sqlite=QSqlDatabase::addDatabase("QSQLITE");
    _sqlite.setDatabaseName("QQMusic.db");
    if(_sqlite.open()==false)
    {
        QMessageBox::critical(this,"open database false",_sqlite.lastError().text());
        return;
    }
    qDebug()<<"create db and connect sucess";
    QString sql=("CREATE TABLE IF NOT EXISTS musicInfo(\
                    id INTEGER PRIMARY KEY AUTOINCREMENT,\
                   musicName varchar(50),\
                    musicid varchar(200),\
                    singer varchar(50),\
                    album varchar(50),\
                    duration integer,\
                    musicurl varchar(256),\
                    islike integer,\
                    ishistory integer )");
    QSqlQuery query;
    if(query.exec(sql)==false)
    {
        QMessageBox::critical(this,"create table false",_sqlite.lastError().text());
        return;
    }
    qDebug()<<"create table sucess";

}

void Music::initMusicList()
{
    _musiclist.ReadFromDB();
    ui->LikePage->SetMusicListTpye(PageType::LIKE_PAGE);
    ui->LikePage->ReFresh(_musiclist);

    ui->LocalPage->SetMusicListTpye(PageType::LOCAL_PAGE);
    ui->LocalPage->ReFresh(_musiclist);

    ui->RecentPage->SetMusicListTpye(PageType::RECENT_PAGE);
    ui->RecentPage->ReFresh(_musiclist);
}

void Music::clearDB()
{
    QSqlQuery query;
    if (!query.exec("DELETE FROM musicInfo")) {
        qDebug() << "Delete failed:" << query.lastError().text();
    } else {
        // 重置 AUTOINCREMENT 计数器（可选）
        query.exec("DELETE FROM sqlite_sequence WHERE name='musicInfo'");
        qDebug() << "All data cleared, table structure remains.";
    }
}

