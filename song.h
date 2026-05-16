#ifndef SONG_H
#define SONG_H
#include<QUrl>
#include<QDebug>
#include<QWidget>
#include<QString>
#include<QUuid>
#include<QMediaPlayer>
#include<QMediaMetaData>
#include<QEventLoop>
#include<QTimer>
#include<QCoreApplication>
#include<QtSql/QSqlError>
#include<QtSql/QSqlQuery>
#include<QFileInfo>
class Song
{
public:
    Song();
    Song(const QUrl& url);
    void IsLike(bool flag);
    void IsHistory(bool flag);
    void SetMusicName(const QString &name);
    void SetSinger(const QString&singer);
    void SetAblum(const QString&ablum);
    void SetDuration(const qint64& sec);
    void SetMusicId(const QString &id);
    void SetMusicUrl(const QUrl& url);

    bool Like();
    bool History();
    QString GetMusicName();
    QString GetSinger();
    QString GetAblum();
    qint64 GetDuration();
    QString GetMusicId();
    QUrl GetMusicUlr();
    QString GetLrcFile();
    void insertMuiscToDB();
private:
    void ParseMediaData();
private:
    bool _like;
    bool _history;
    QString _musicname;
    QString _singer;
    QString _album;
    qint64 _duration;
    QString _musicid;
    QUrl _musicurl;
};

#endif // SONG_H
