#ifndef BTFORM_H
#define BTFORM_H

#include <QWidget>
#include<QPropertyAnimation>
namespace Ui {
class BtForm;
}

class BtForm : public QWidget
{
    Q_OBJECT

public:
    explicit BtForm(QWidget *parent = nullptr);
    ~BtForm();
    void SetIconAndContent(QString Icon,QString content,int id);
    void CleanBackground();
    int getId();
    void ShowAnimation();
    void StopAnimation();
    void HideAll();
    void StartAnimation();
protected:signals:
   void click(int id);
protected :
    virtual void mousePressEvent(QMouseEvent* event);
private:
    Ui::BtForm *ui;
    int _id=0;
    QPropertyAnimation* _line1;
    QPropertyAnimation* _line2;
    QPropertyAnimation* _line3;
    QPropertyAnimation* _line4;
};

#endif // BTFORM_H
