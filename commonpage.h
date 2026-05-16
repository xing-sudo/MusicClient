#ifndef COMMONPAGE_H
#define COMMONPAGE_H

#include <QWidget>
#include<QVector>
#include<QPointer>
#include"musiclist.h"
#include"listitem.h"

enum PageType
{
    LIKE_PAGE,
    LOCAL_PAGE,
    RECENT_PAGE
};

namespace Ui {
class CommonPage;
}

class CommonPage : public QWidget
{
    Q_OBJECT

public:
    explicit CommonPage(QWidget *parent = nullptr);
    ~CommonPage();
    void SetCommonPageUi(const QString& text,const QString& path );
    //设置音乐列表类型
    void SetMusicListTpye(PageType type);
    //添加音乐通过uuid
    void AddMusicForUuid(MusicList& list);
    void ReFresh(MusicList& list);
    void AddMusicToPlayer(MusicList& list,QList<QUrl> &playlist);
    QString GetMusicByindex(int index);
    void SetLight(int index);
    void ClearLight();
    void SetImageLable(QPixmap pixmap);
signals:
    void playall(PageType type);
    void playbyindex(CommonPage* page,int item);
    void UpdataLike(bool like,QString musicid);
private:
    Ui::CommonPage *ui;
    //存储某个音乐的uuid
    QVector<QString> _musiclistofpage;
    //页面类型
    PageType _type;

    QPointer<ListItem> _item;
};

#endif // COMMONPAGE_H
