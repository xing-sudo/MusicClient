#ifndef MUSICLIST_H
#define MUSICLIST_H
#include"song.h"
#include<QVector>
#include<QUrl>
#include<QMimeDatabase>
#include<QSet>
using iterator=QVector<Song>::Iterator ;
class MusicList
{
public:
    MusicList();
    void AddMusicByUrl(const QList<QUrl>& urls);
    void WriteToDB();
    void ReadFromDB();
    iterator FindMusicByUuid(const QString &id);
    iterator begin();
    iterator end();
private:
    QVector<Song>_musiclist;
    QSet<QString>_musicpath;
};

#endif // MUSICLIST_H
