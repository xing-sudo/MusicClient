#ifndef MUSICSLIDER_H
#define MUSICSLIDER_H

#include <QWidget>
#include<QMouseEvent>
namespace Ui {
class MusicSlider;
}

class MusicSlider : public QWidget
{
    Q_OBJECT

public:
    explicit MusicSlider(QWidget *parent = nullptr);
    ~MusicSlider();
    void mousePressEvent(QMouseEvent* event);
    void mouseMoveEvent(QMouseEvent* event);
    void mouseReleaseEvent(QMouseEvent* event);
    void Updateslider();
    void UpdateProgressBar(float pos);
signals:
    void setmusicsliderposition(float);
private:
    Ui::MusicSlider *ui;
    int _currentpos;
    int _maxwidth;
};

#endif // MUSICSLIDER_H
