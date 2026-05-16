#ifndef LYRICS_H
#define LYRICS_H

#include <QWidget>
#include<QPropertyAnimation>
#include<QVector>
#include<QFile>
namespace Ui {

struct LyricsLine
{
    qint64 _time;
    QString _text;
    LyricsLine(qint64 time,QString text)
        :_time(time),
        _text(text)
    {}
};
class Lyrics;
}

class Lyrics : public QWidget
{
    Q_OBJECT

public:
    explicit Lyrics(QWidget *parent = nullptr);
    ~Lyrics();
    bool ParseLrc(const QString& lrcpath);
    void SetMusicName(const QString& name);
    void SetSinger(const QString& singer);
    int GetLineLrcWordIndex(qint64 pos);
    QString GetLineLrcWord(qint64 index);
    void ShowLrc(int time);
private:
    Ui::Lyrics *ui;
    QPropertyAnimation* _animation;
    QVector<Ui::LyricsLine> _linelist;
};

#endif // LYRICS_H
