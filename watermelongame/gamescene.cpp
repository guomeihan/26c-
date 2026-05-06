#include "GameScene.h"

GameScene::GameScene(QObject *parent) : QGraphicsScene(parent)
{
    setSceneRect(0,0,400,600);

    // 定时器：更新物理 + 检测碰撞合成
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &QGraphicsScene::advance);
    connect(timer, &QTimer::timeout, this, &GameScene::checkCollisions);
    timer->start(16);
}

void GameScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    // 点击生成葡萄
    Fruit *f = new Fruit(GRAPE, event->scenePos().x(), event->scenePos().y());
    addItem(f);
}

void GameScene::checkCollisions()
{
    QList<Fruit*> fruits;
    for (auto item : items()) {
        Fruit *f = qgraphicsitem_cast<Fruit*>(item);
        if (f) fruits << f;
    }

    for (int i = 0; i < fruits.size(); i++) {
        Fruit *a = fruits[i];
        for (int j = i + 1; j < fruits.size(); j++) {
            Fruit *b = fruits[j];

            // 1. 碰撞检测（用圆和圆的距离判断，解决穿模）
            QPointF delta = a->pos() - b->pos();
            qreal distance = sqrt(delta.x()*delta.x() + delta.y()*delta.y());
            qreal minDist = a->getRadius() + b->getRadius();

            if (distance < minDist) {
                // 2. 碰撞时的物理分离，解决穿模
                qreal overlap = minDist - distance;
                QPointF dir = delta / distance;
                a->setPos(a->pos() + dir * overlap / 2);
                b->setPos(b->pos() - dir * overlap / 2);

                // 3. 传递速度，解决合成后悬浮
                qreal temp = a->vy;
                a->vy = b->vy * 0.5;
                b->vy = temp * 0.5;

                // 4. 相同水果合成，合成位置在两个水果中间，速度取两者平均
                if (a->getType() == b->getType() && a->getType() != WATERMELON) {
                    FruitType newType = static_cast<FruitType>(a->getType() + 1);
                    QPointF newPos = (a->pos() + b->pos()) / 2;
                    qreal newVy = (a->vy + b->vy) / 2;

                    removeItem(a); delete a;
                    removeItem(b); delete b;

                    Fruit *newFruit = new Fruit(newType, newPos.x(), newPos.y());
                    newFruit->vy = newVy; // 合成后的水果继承速度，不会悬浮
                    addItem(newFruit);
                    return;
                }
            }
        }
    }
}
