#ifndef RECBOXITEM_H
#define RECBOXITEM_H

#include <QWidget>
#include<QPropertyAnimation>
#include<QDebug>

namespace Ui {
class RecBoxItem;
}

class RecBoxItem : public QWidget
{
    Q_OBJECT

public:
    explicit RecBoxItem(QWidget *parent = nullptr);
    ~RecBoxItem();
    bool eventFilter(QObject*watched,QEvent*event);
    void SetImage(const QString& path);
    void SetText(const QString &content);
private:
    Ui::RecBoxItem *ui;
};

#endif // RECBOXITEM_H
