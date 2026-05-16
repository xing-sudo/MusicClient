#ifndef LISTITEM_H
#define LISTITEM_H

#include <QWidget>

namespace Ui {
class ListItem;
}

class ListItem : public QWidget
{
    Q_OBJECT

public:
    explicit ListItem(QWidget *parent = nullptr);
    ~ListItem();
    void SetMusicName(const QString& name);
    void SetSinger(const QString& singer);
    void SetAlbum(const QString& album);
    void SetLikeIcon(bool flag);
    void SetHeightLight(bool islight);
signals:
    void setlike(bool);
protected:
    void enterEvent(QEvent* event) ;
    void leaveEvent(QEvent* event) ;

private slots:
    void on_Likebtn_clicked();

private:
    Ui::ListItem *ui;
    bool _like;
};

#endif // LISTITEM_H
