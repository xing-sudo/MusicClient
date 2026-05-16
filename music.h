#include <QWidget>
#include "volumntool.h"
#include "btform.h"
#include"musiclist.h"
#include"commonpage.h"
#include"lyrics.h"
#include <QPropertyAnimation>
#include<QRandomGenerator>
#include<QGraphicsDropShadowEffect>
#include<QFileDialog>
#include<QEvent>
#include<QMouseEvent>
#include<QMediaPlayer>
#include<QAudioOutput>
#include<QtSql/QSqlDatabase>
#include<QMessageBox>
#include<QtSql/QSqlError>
#include<QtSql/QSqlQuery>
#include<QSystemTrayIcon>
#include<QMenu>
#include<QSharedMemory>



enum PlayMode{
    CIRCULATE,
    ONLYCIRCULATE,
    SHUFFLE
};

QT_BEGIN_NAMESPACE
namespace Ui{
class Music;
}
QT_END_NAMESPACE

class Music : public QWidget
{
    Q_OBJECT

public:
    explicit Music(QWidget *parent = nullptr);
    ~Music() override;

    void initUi( );

    QJsonArray randomPicture();

    void connectSignalAndSlots();

    void updateBtformAnimal();

    void onQQMusicQuit();
    void quitclient();
    void onUpdataMusic(bool like,QString id);
    void initPlayer();
    void SetPlayMode();
signals:
    void indexchanged(int index);
protected:
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
private slots:
    void onBtFormClick(int id);
    void on_Volumn_clicked();
    void on_Quit_clicked();
    void on_AddLocal_clicked();
    void onPlayCliked();
    void onPlayStateChanged();
    void onLastClicked();
    void onNextClicked();
    void onPlayAll(PageType tp);
    void onCurrentMusicChanged(int index);
    void onMusicEnd(QMediaPlayer::MediaStatus stataus);
    void onDurationchange(qint64 duration);
    void onPositionChange(qint64 position);
    void onMusicSliderChanged(float value);
    void onMusicMetachanged();
    void onLrcClick();
    void PlayAllOfCommpage(CommonPage* commonpage,int index);
    void PlayMusicByIndex(CommonPage* page,int index);
    void UpdateHeightLight(int index);
    void SetMusicSilence(bool enable);
    void SetVolumeRation(float ration);

    void initSQLite();
    void initMusicList();
    void clearDB();

private:
    Ui::Music *ui;

    QPoint  dragPos;
    bool isdrag;

    VolumnTool* _volumntool;

    MusicList _musiclist;

    QMediaPlayer *_player;
    QList<QUrl> _playlist;
    QAudioOutput* _output;
    qint64 _totaltime;
    int _currentplay;
    PlayMode _mode;
    CommonPage*_currentpage;

    QPropertyAnimation* _lrcanimation;
    Lyrics* _lrcpage;

    QSqlDatabase _sqlite;

    QSystemTrayIcon *icon;
};