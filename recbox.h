#ifndef RECBOX_H
#define RECBOX_H

#include <QWidget>
#include<QJsonArray>
#include<QJsonObject>

namespace Ui {
class RecBox;
}

class RecBox : public QWidget
{
    Q_OBJECT

public:
    explicit RecBox(QWidget *parent = nullptr);
    ~RecBox();
    void InitRecBoxItem(QJsonArray data,int row);
    void CreatItem();
private slots:
    void on_LaterBt_clicked();

    void on_NextBt_clicked();

private:
    Ui::RecBox *ui;
    int _row;
    int _col;
    int _currentindex;
    int _count;
    QJsonArray _images;
};

#endif // RECBOX_H
