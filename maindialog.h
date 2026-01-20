#ifndef MAINDIALOG_H
#define MAINDIALOG_H

#pragma execution_character_set("utf-8")
#include <QDialog>

#include<QMediaPlayer>
#include<QVideoWidget>
#include <QGraphicsVideoItem>
#include<QGraphicsScene>
#include<QMessageBox>
#include<QFileDialog>
#include<QStandardItem>
#include <QAudioOutput>
#include<QVideoSink>
#include <QResizeEvent>
#include<QVideoFrame>
#include<QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainDialog;
}
QT_END_NAMESPACE

class MainDialog : public QDialog
{
    Q_OBJECT

public:
    MainDialog(QWidget *parent = nullptr);
    ~MainDialog();

private slots:
    void on_pushButton_open_clicked();
    // 播放按钮槽函数
    void on_pushButton_player_clicked();
    // 暂停按钮槽函数
    void on_pushButton_pause_clicked();
    // 停止按钮槽函数
    void on_pushButton_stop_clicked();
    // 音量调节槽函数
    void on_horizontalSlider_voice_valueChanged(int value);
    // 播放进度调节槽函数
    void on_horizontalSlider_videochange_sliderMoved(int position);


private:
    Ui::MainDialog *ui;
    //添加相关的私有成员变量
    QMediaPlayer *player;//播放器核心对象
    QGraphicsVideoItem *videoitem;//视频渲染对象
    //图形场景
    QGraphicsScene *scene;
    //播放列表模型
    QStandardItemModel *playlistModel;

    // 当前播放文件路径
    QString currentVideoPath;

    QString durationtime,positiontime;

    // 新增：Qt6 音量控制核心对象
    QAudioOutput *audioOutput;

    // 新增：存储视频原始分辨率（从QVideoFrame中获取）
    //QSize videoNativeSize;

private slots:
    // 播放状态更新
    void OnStateChanged(QMediaPlayer::MediaStatus state);
    // 视频时长更新
    void OnDurationChanged(qint64 duration);
    // 播放进度更新
    void OnPositionChanged(qint64 position);

    // void OnVideoFrameChanged(const QVideoFrame &frame);

// private:

//     void adjustvideosize();

//     void resizeEvent(QResizeEvent *event) override;




};
#endif // MAINDIALOG_H
