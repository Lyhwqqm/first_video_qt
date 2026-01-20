#include "maindialog.h"
#include "./ui_maindialog.h"

MainDialog::MainDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MainDialog)
{
    ui->setupUi(this);
    //初始化媒体播放器
    player= new QMediaPlayer(this);
    //管理音量
    audioOutput = new QAudioOutput(this);
    //绑定
    player->setAudioOutput(audioOutput);

    // 设置默认音量（Qt6 中音量范围是 0.0 ~ 1.0，这里 0.5 对应 50%）
    audioOutput->setVolume(0.0);


    // 初始化视频渲染组件
    videoitem = new QGraphicsVideoItem;
    scene = new QGraphicsScene(this);
    scene->addItem(videoitem);
    ui->graphicsVideo->setScene(scene);
    player->setVideoOutput(videoitem);

    // ✅ 修复问题1：配置QGraphicsView，禁用滚动条、自适应场景
    // ui->graphicsVideo->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // 关闭水平滚动条
    // ui->graphicsVideo->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);   // 关闭垂直滚动条
    // ui->graphicsVideo->setAlignment(Qt::AlignCenter);                       // 场景居中
    // ui->graphicsVideo->setResizeAnchor(QGraphicsView::AnchorViewCenter);    // 缩放锚点居中


    // player->setVideoSink(videoitem->videoSink());
    //初始化成员列表
    playlistModel = new QStandardItemModel(this);
    ui->listView->setModel(playlistModel);//

    //绑定信号槽
    connect(player, &QMediaPlayer::positionChanged, this, &MainDialog::OnPositionChanged);
    connect(player, &QMediaPlayer::durationChanged, this, &MainDialog::OnDurationChanged);
    connect(player, &QMediaPlayer::mediaStatusChanged, this, &MainDialog::OnStateChanged);
    // 5. Qt6关键改动：监听QVideoSink的视频帧变化（替代旧版videoFrameChanged）
   // connect(player->videoSink(), &QVideoSink::videoFrameChanged, this, &MainDialog::OnVideoFrameChanged);


    // 设置音量滑块初始值
    ui->horizontalSlider_voice->setValue(0);
    // 禁用进度条初始交互
    ui->horizontalSlider_videochange->setEnabled(false);


    // ✅ 修复问题3：首次自适应前清空视频项变换（避免默认偏移）
    // videoitem->setTransform(QTransform()); // 重置所有变换（缩放、旋转、位移）
    // videoitem->setPos(0, 0);               // 重置初始位置
}


// 新增：处理QVideoSink的帧变化信号，获取视频原始分辨率
// void MainDialog::OnVideoFrameChanged(const QVideoFrame &frame)
// {
//     // if (frame.isValid()) {
//     //     // ✅ 强制转换为整型尺寸，避免浮点偏差
//     //     videoNativeSize = frame.size();
//     //     // 延迟10ms调用（避免帧未完全加载导致的尺寸错误）
//     //     QTimer::singleShot(10, this, &MainDialog::adjustvideosize);
//     // }
// }
MainDialog::~MainDialog()
{
    delete ui;
    // 释放资源
    delete videoitem;
    delete scene;
    delete playlistModel;
    delete audioOutput;
}

void MainDialog::on_pushButton_open_clicked()
{
    QString strCurrentfilepath = QDir::homePath();
    QString strDlogTiltle = "请选择MP4视频文件";
    QString strFileter = "MP4 File(*.mp4);;All File(*.*)";//视频文件过滤器MP4
    QString Filename ={};

    QString strAllFiles = QFileDialog::getOpenFileName(this,strDlogTiltle,strCurrentfilepath,strFileter);

    //QMessageBox::information(this,"提示",strAllFiles,QMessageBox::Yes);

    if(strAllFiles.isEmpty()){
        QMessageBox::critical(this,"提示","打开MP4失败，请重新选择",QMessageBox::Yes);
        return;
    }
    // 更新当前播放文件
    currentVideoPath = strAllFiles;
    //更新视频名称
    QFileInfo FileInfo(strAllFiles);
    Filename = FileInfo.fileName();
    ui->label_videofrom->setText("视频名称："+Filename);

    //添加到视频列表
    QStandardItem *item = new QStandardItem(Filename);
    //item->setData(strAllFiles);
    playlistModel->appendRow(item);


    // 加载视频前先重置视频项
    videoitem->setTransform(QTransform());
    videoitem->setPos(0, 0);
    player->setSource(QUrl::fromLocalFile(strAllFiles));
    ui->horizontalSlider_videochange->setEnabled(true);
}

void MainDialog::on_pushButton_player_clicked(){
    if (currentVideoPath.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择要播放的视频文件！", QMessageBox::Ok);
        return;
    }
    player->play();

}
// 暂停按钮槽函数
void MainDialog::on_pushButton_pause_clicked(){

    if (player->playbackState() == QMediaPlayer::PlayingState) {
        player->pause();
    }
}
// 停止按钮槽函数
void MainDialog::on_pushButton_stop_clicked(){
    player->stop();
    // 重置进度条
    ui->horizontalSlider_videochange->setValue(0);
}
// 音量调节槽函数
void MainDialog::on_horizontalSlider_voice_valueChanged(int value){

    audioOutput->setVolume(static_cast<qreal>(value) / 100);
}
// 播放进度调节槽函数
void MainDialog::on_horizontalSlider_videochange_sliderMoved(int position){

    player->setPosition(position);
}


void MainDialog::OnStateChanged(QMediaPlayer::MediaStatus state){

    // 视频播放完成后重置进度条
    if (state == QMediaPlayer::EndOfMedia) {
        ui->horizontalSlider_videochange->setValue(0);
        player->stop();
    }

}
void MainDialog::OnDurationChanged(qint64 duration){
    // 设置进度条最大值
    ui->horizontalSlider_videochange->setMaximum(duration);

}

// 关键绑定：将 QMediaPlayer 的 positionChanged 信号 连接到 自定义的 OnPositionChanged 槽函数
// 信号发送方：player（QMediaPlayer 对象）
// 信号名：positionChanged（播放器播放位置变化时触发）
// 槽函数接收方：this（当前 MainDialog 对象）
// 槽函数名：OnDurationChanged（自定义处理函数）
void MainDialog::OnPositionChanged(qint64 position)
{
    // 1. 直接更新进度条的数值（position是当前播放位置，单位：毫秒）
    ui->horizontalSlider_videochange->setValue(position);

    // 2. 计算并格式化当前播放时间
    //    思路：将毫秒数转换为 分:秒 格式，比如 125000毫秒 → 2分05秒
    //    QTime(0,0,0) 初始化一个0时0分0秒的时间对象
    //    addMSecs(position) 给时间对象加上当前播放的毫秒数
    //    toString("mm:ss") 格式化为 两位分钟:两位秒数 的字符串
    QString currentTimeStr = QTime(0, 0, 0).addMSecs(position).toString("mm:ss");

    // 3. 计算并格式化视频总时长
    //    player->duration() 获取视频总时长（单位：毫秒）
    //    注意：如果duration为0（比如视频还没加载完成），则显示00:00
    qint64 totalDuration = player->duration();
    QString totalTimeStr = QTime(0, 0, 0).addMSecs(totalDuration > 0 ? totalDuration : 0).toString("mm:ss");

    // 4. 更新UI标签显示，拼接成 "播放进度：02:05/10:30" 这样的格式
    //ui->label_videochange->setText(QString("播放进度：%1/%2").arg(currentTimeStr).arg(totalTimeStr));
    // 最终拼接（规范写法）
    ui->label_videochange->setText(
        QStringLiteral("播放进度：%1/%2")
            .arg(currentTimeStr, totalTimeStr)  // 多参数重载，替代连续两次arg()
        );
}
/**
 * @brief MainDialog::adjustVideoSize 让视频画面自适应QGraphicsView的大小
 * 核心逻辑：
 * 1. 获取graphicsVideo控件的可视区域大小
 * 2. 让视频项（videoItem）缩放到适配该区域，同时保持视频原宽高比
 * 3. 将视频居中显示在控件中
 */
// void MainDialog::adjustvideosize()
// {
//     // // 1. 获取控件可视区域尺寸（适配高分屏）
//     // QSize viewSize = ui->graphicsVideo->viewport()->size() / ui->graphicsVideo->devicePixelRatio();

//     // // 2. 视频未加载时，先将视频项缩放到控件大小（保底显示）
//     // if (videoNativeSize.isEmpty()) {
//     //     videoitem->setScale(1.0);
//     //     videoitem->setPos(0, 0);
//     //     ui->graphicsVideo->scene()->setSceneRect(0, 0, viewSize.width(), viewSize.height());
//     //     return;
//     // }

//     // // 3. 计算等比例缩放系数（修复问题4：适配高分屏）
//     // qreal scaleX = static_cast<qreal>(viewSize.width()) / videoNativeSize.width();
//     // qreal scaleY = static_cast<qreal>(viewSize.height()) / videoNativeSize.height();
//     // qreal scale = qMin(scaleX, scaleY); // 取较小值，保证画面完整

//     // // ✅ 修复问题2：先重置变换，再应用缩放+居中
//     // videoitem->setTransform(QTransform()); // 清空之前的缩放/位移
//     // videoitem->setScale(scale);            // 应用新的缩放比例

//     // // 计算居中位置（基于缩放后的尺寸）
//     // qreal scaledWidth = videoNativeSize.width() * scale;
//     // qreal scaledHeight = videoNativeSize.height() * scale;
//     // qreal posX = (viewSize.width() - scaledWidth) / 2;
//     // qreal posY = (viewSize.height() - scaledHeight) / 2;
//     // videoitem->setPos(posX, posY);

//     // // 更新场景大小为控件大小，确保视频居中显示
//     // ui->graphicsVideo->scene()->setSceneRect(0, 0, viewSize.width(), viewSize.height());
// }

/**
 * @brief MainDialog::resizeEvent 窗口/控件大小变化时触发
 * @param event 大小变化事件
 * 作用：窗口缩放时，自动调整视频画面大小
 */
// void MainDialog::resizeEvent(QResizeEvent *event)
// {
//     // QDialog::resizeEvent(event); // 调用父类的resizeEvent，保证原有逻辑正常
//     // adjustvideosize(); // 触发视频画面自适应
//     // ui->graphicsVideo->scene()->update();
// }
