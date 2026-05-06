#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent> // 解决鼠标事件错误
#include <QTimer>
#include "Fruit.h"

class GameScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit GameScene(QObject *parent = nullptr);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private slots:
    void checkCollisions(); // 声明这个函数，解决成员错误
};

#endif // GAMESCENE_H
