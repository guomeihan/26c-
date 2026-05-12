#include "StartScene.h"

StartScene::StartScene(QObject *parent) : QGraphicsScene(parent)
{
    setSceneRect(0, 0, 700, 950);
    setBackgroundBrush(QPixmap(":/picture/startscene.jpg").scaled(700, 950, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));


    // 开始按钮
    m_startBtn = new QGraphicsRectItem(250,450 , 200, 60);
    m_startBtn->setBrush(QColor(157, 62, 170));
    m_startBtn->setPen(QPen(Qt::white, 3));
    addItem(m_startBtn);

    // 按钮文字
    m_startText = new QGraphicsTextItem("开始游戏");
    m_startText->setFont(QFont("微软雅黑", 20, QFont::Bold));
    m_startText->setDefaultTextColor(Qt::white);
    m_startText->setPos(
        250 + 100 - m_startText->boundingRect().width()/2,
        450 + 30 - m_startText->boundingRect().height()/2
    );
    addItem(m_startText);
}

void StartScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QPointF p = event->scenePos();

    // 判断是否点到开始按钮
    if (p.x() >= 250 && p.x() <= 450 && p.y() >= 450 && p.y() <= 510) {
        emit startGameClicked();
    }
}
