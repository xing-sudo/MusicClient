#ifndef VOLUMNTOOL_H
#define VOLUMNTOOL_H

#include <QWidget>
#include<QPainter>

namespace Ui {
class VolumnTool;
}

class VolumnTool : public QWidget
{
    Q_OBJECT

public:
    explicit VolumnTool(QWidget *parent = nullptr);
    ~VolumnTool();
    void paintEvent(QPaintEvent*event);
    void OnSilenceClick();
    bool eventFilter(QObject* object,QEvent* event);
    void SetVolume();
signals:
    void setsilence(bool enable);
    void setvolumeratio(float ratio);
private:
    Ui::VolumnTool *ui;
    bool _ismuted;
    float _volumerantio;
};

#endif // VOLUMNTOOL_H
