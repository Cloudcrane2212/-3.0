#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTimer>
#include <QList>
#include <QRect>
#include <QMouseEvent>


struct Obstacle
{
    int x;
    int y;
    bool scored;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);

private slots:
    void gameTick();
    void createObstacle();
    void checkCollision();

private:

    int px, py;
    bool keyUp, keyDown;
    int gameState;
    int score;


    QList<Obstacle> obsList;
    QTimer *gameTimer;
    QTimer *spawnTimer;
    QRect btnStart;
    QRect btnRestart;


    void initGameData();
};

#endif