#include "mainwindow.h"
#include <QPainter>
#include <QKeyEvent>
#include <cstdlib>
#include <ctime>
#include <QMouseEvent>
//主窗口构造函数
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setFixedSize(800, 600);
    srand((unsigned)time(NULL));
    btnStart = QRect(300, 260, 200, 60);
    btnRestart = QRect(300, 340, 200, 60);
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MainWindow::gameTick);
    gameTimer->start(15);
    spawnTimer = new QTimer(this);
    connect(spawnTimer, &QTimer::timeout, this, &MainWindow::createObstacle);
    spawnTimer->start(300);
    setFocusPolicy(Qt::StrongFocus);
    initGameData();
}
void MainWindow::initGameData()
{
    px = 120;
    py = 300;
    keyUp = false;
    keyDown = false;
    gameState = 0;
    score = 0;

    obsList.clear();
}

MainWindow::~MainWindow()
{

}

void MainWindow::createObstacle()
{
    if(gameState != 1)
        return;

    if(obsList.size() >= 25)
        return;

    Obstacle obs;
    obs.x = 800;
    obs.y = rand() % 520;
    obs.scored = false;

    obsList.append(obs);
}

// 碰撞
void MainWindow::checkCollision()
{
    if(gameState != 1)
        return;
    //飞机碰撞矩形
    QRect planeRect(px, py, 50, 40);
   //遍历炸弹
    for(auto &obs : obsList)
    {
        QRect obsRect(obs.x - 10, obs.y - 15, 60, 65);
        if(planeRect.intersects(obsRect))
        {
            // 撞到结束
            gameState = 2;
            return;
        }
    }
}

// 画形状
void MainWindow::paintEvent(QPaintEvent *e)
{
    Q_UNUSED(e);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    //开始界面
    if(gameState == 0)
    {
        p.fillRect(rect(), Qt::white);
        p.setFont(QFont("微软雅黑", 30));
        p.setPen(Qt::black);
        p.drawText(280, 200, "！躲避炸弹！");

        // 画开始按钮
        p.setBrush(Qt::green);
        p.drawRect(btnStart);
        p.setPen(Qt::white);
        p.drawText(btnStart, Qt::AlignCenter, "开始游戏");
        return;
    }

    //游戏界面
    if(gameState == 1)
    {
        p.fillRect(rect(), Qt::white);

        // 画飞机
        p.setBrush(Qt::cyan);
        p.setPen(Qt::black);
        QPolygon plane;

        plane << QPoint(px,     py + 20)   // 左尾中间
              << QPoint(px + 15, py)      // 左上机翼
              << QPoint(px + 50, py + 20) // 机头朝右最前端
              << QPoint(px + 15, py + 40) // 左下机翼
              << QPoint(px,     py + 20); // 闭合

        p.drawPolygon(plane);

        // 画炸弹
        for(auto &obs : obsList)
        {
            // 炸弹主体
            p.setBrush(Qt::darkGray);
            p.drawEllipse(obs.x - 10, obs.y - 15, 60, 65);

            // 炸弹引线
            p.setPen(Qt::red);
            p.drawLine(obs.x + 20, obs.y - 15, obs.x + 25, obs.y - 25);

            // 引线火花
            p.setBrush(Qt::yellow);
            p.drawEllipse(obs.x + 23, obs.y - 27, 5, 5);
        }

        // 显示分数
        p.setPen(Qt::black);
        p.setFont(QFont("微软雅黑", 18));
        p.drawText(20, 30, "分数：" + QString::number(score));
    }
    //结束界面
    if(gameState == 2)
    {
        p.fillRect(rect(), Qt::white);
        p.setFont(QFont("微软雅黑", 35));
        p.setPen(Qt::red);
        p.drawText(290, 220, "游戏结束");
        p.drawText(290, 270, "得分：" + QString::number(score));

        // 画重新开始按钮
        p.setBrush(Qt::blue);
        p.drawRect(btnRestart);
        p.setPen(Qt::white);
        p.drawText(btnRestart, Qt::AlignCenter, "重新开始");
    }
}
//点击按钮
void MainWindow::mousePressEvent(QMouseEvent *e)
{
    QPoint pos = e->pos();

    // 点击开始按钮
    if(gameState == 0 && btnStart.contains(pos))
    {
        gameState = 1;
    }

    // 点击重新开始按钮
    if(gameState == 2 && btnRestart.contains(pos))
    {
        initGameData();
        gameState = 1;
    }
}

// 键盘按下
void MainWindow::keyPressEvent(QKeyEvent *e)
{
    // 只有游戏中才能操控
    if(gameState != 1)
        return;

    if(e->key() == Qt::Key_Up)
        keyUp = true;
    if(e->key() == Qt::Key_Down)
        keyDown = true;
}

// 键盘松开
void MainWindow::keyReleaseEvent(QKeyEvent *e)
{
    if(e->key() == Qt::Key_Up)
        keyUp = false;
    if(e->key() == Qt::Key_Down)
        keyDown = false;
}

// 游戏每一帧逻辑
void MainWindow::gameTick()
{
    checkCollision();

    // 不在游戏中 只刷新画面
    if(gameState != 1)
    {
        update();
        return;
    }

    // 飞机流畅移动
    int speed = 3;
    if(keyUp)  py -= speed;
    if(keyDown) py += speed;

    // 边界限制
    if(py < 0) py = 0;
    if(py > 550) py = 550;

    // 障碍物左移 + 加分
    for(int i = 0; i < obsList.size(); i++)
    {
        obsList[i].x -= 6;

        if(!obsList[i].scored && obsList[i].x + 50 < px)
        {
            score++;
            obsList[i].scored = true;
        }
    }
    // 移除出屏幕的障碍物
    for(int i = obsList.size() - 1; i >= 0; i--)
    {
        if(obsList[i].x < -60)
        {
            obsList.removeAt(i);
        }
    }
    update();
}