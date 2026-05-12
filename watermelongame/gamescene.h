#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QTimer>//定时器
#include <QGraphicsTextItem>//物理碰撞模型
#include <QGraphicsRectItem>//重新开始
#include <QGraphicsEllipseItem>
#include "fruit.h"
#include <QSettings>//最高分

class GameScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit GameScene(QObject *parent = nullptr);
      ~GameScene(); // 析构函数，清理文字

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;

private slots:
    void checkCollisions(); // 声明这个函数，解决成员错误
     void checkGameOver(); // 检查游戏是否结束

private:
    bool m_isGameOver;          // 游戏是否结束的标记
    QGraphicsTextItem *m_gameOverText; // 游戏结束文字
    // 分数
    int m_score;
    QGraphicsTextItem *m_scoreText;

    int m_highScore;                     // 当前最高分
    QGraphicsTextItem *m_highScoreText;  // 最高分显示文字
    QSettings *m_settings;               // 用于持久化存储

    // 加分函数
    void addScore(int s);

    // 重新开始按钮
    QGraphicsRectItem *m_restartBtn;
    QGraphicsTextItem *m_restartText;
    void restartGame();

    //预览功能
    FruitType m_nextFruitType;           // 下一个水果类型
    QGraphicsPixmapItem *m_previewItem;  // 预览图片
    QGraphicsTextItem *m_previewLabel;   // "下一个："文字

    //加载/保存最高分
    void loadHighScore();
    void saveHighScore();
    //更新最高分显示
    void updateHighScoreDisplay();

};

#endif // GAMESCENE_H
