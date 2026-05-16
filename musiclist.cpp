#include "musiclist.h"

MusicList::MusicList()
{

}

void MusicList::AddMusicByUrl(const QList<QUrl> &urls)
{
    for(auto e:urls)
    {
        QMimeDatabase database;
        QMimeType mime=database.mimeTypeForFile(e.toLocalFile());
        if(mime.name().startsWith("audio/")==false)
        {
            continue;
        }
        /*bool exist=false;
        for(auto song:_musiclist)
        {
            if(song.GetMusicUlr()==e)
            {
                exist=true;
                break;
            }
        }
        if(exist)
        {
            qDebug()<<"already exist";
            continue;
        }*/
        QString url=e.toLocalFile();
        if(_musicpath.contains(url))
            continue;
        _musicpath.insert(url);
        Song tmp(e);
        _musiclist.push_back(tmp);
    }
}

void MusicList::WriteToDB()
{
    for(auto music:_musiclist)
    {
        music.insertMuiscToDB();
    }
}

void MusicList::ReadFromDB()
{
    QString sql("select musicid,musicname,singer,album,duration,musicurl,islike,ishistory from musicInfo");
    QSqlQuery query;
    if(query.exec(sql)==false)
    {
        qDebug()<<"数据库查询失败"<<query.lastError().text();
            return;
    }
    while (query.next()) {
        Song music;
        music.SetMusicId(query.value(0).toString());
        music.SetMusicName(query.value(1).toString());
        music.SetSinger(query.value(2).toString());
        music.SetAblum(query.value(3).toString());
        music.SetDuration(query.value(4).toLongLong());
        music.SetMusicUrl(query.value(5).toString());
        music.IsLike(query.value(6).toBool());
        music.IsHistory(query.value(7).toBool());
        _musicpath.insert(query.value(5).toString());
        _musiclist.push_back(music);
    }
}



iterator MusicList::FindMusicByUuid(const QString &id)
{
    for(iterator i=begin();i!=end();i++)
    {
        if(i->GetMusicId()==id)
        {
            return i;
        }
    }
    return end();
}

iterator MusicList::begin()
{
    return _musiclist.begin();
}

iterator MusicList::end()
{
    return _musiclist.end();
}
